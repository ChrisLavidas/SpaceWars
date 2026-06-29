#include "player2.h"
#include "gamestate.h"
#include "Bullet.h"
#include "player.h"
#include "Asteroid.h"
#include "utility.h"
#include <algorithm>

Player2::Player2(const std::string& name) : GameObject(name) {}
Player2::~Player2() { delete m_bullet; }

void Player2::init()
{
    m_bullet = new Bullet(false);
    m_bullet->init();
    m_x = m_state->getCanvasWidth() - 1.5f;
    m_y = m_state->getCanvasHeight() / 2.0f;
    m_hp = 10.0f; m_active = true; m_shooting = false;
    m_brush.outline_opacity = 0.0f;
    m_brush.texture = m_state->getFullAssetPath("enemyspaceship.png");
}

void Player2::update(float dt)
{
    if (!m_active) return;
    float delta = dt / 1000.0f;
    float step = 10.0f * delta / 6.0f;

    if (graphics::getKeyState(graphics::SCANCODE_UP))    m_y -= step;
    if (graphics::getKeyState(graphics::SCANCODE_DOWN))  m_y += step;
    if (graphics::getKeyState(graphics::SCANCODE_LEFT))  m_x -= step;
    if (graphics::getKeyState(graphics::SCANCODE_RIGHT)) m_x += step;

    if (graphics::getKeyState(graphics::SCANCODE_L)) {
        if (!m_shooting && m_bullet && !m_bullet->isAlive()) {
            m_bullet->fire(m_x - 0.4f, m_y);
            m_shooting = true;
            graphics::playSound(m_state->getFullAssetPath("shoot-6-81136.mp3"), 0.5f, false);
        }
    } else { m_shooting = false; }

    if (m_bullet && m_bullet->isAlive()) {
        m_bullet->update(dt);
        Player* p1 = m_state->getPlayer();
        if (p1 && p1->isActive() && checkCollision(
            m_bullet->getX(), m_bullet->getY(), m_bullet->getSize(), m_bullet->getSize(),
            p1->getX(), p1->getY(), 0.5f, 0.5f)) {
            p1->takeDamage(m_bullet->getDamage()); m_bullet->kill();
        }
        for (auto* a : m_state->getAsteroids()) {
            if (!a->isDead() && checkCollision(
                m_bullet->getX(), m_bullet->getY(), m_bullet->getSize(), m_bullet->getSize(),
                a->getX(), a->getY(), a->getRadius()*2, a->getRadius()*2)) {
                a->hit(m_bullet->getDamage()); m_bullet->kill(); break;
            }
        }
    }

    // Ship collision with P1
    Player* p1 = m_state->getPlayer();
    if (p1 && p1->isActive() && checkCollision(m_x, m_y, 0.5f, 0.5f, p1->getX(), p1->getY(), 0.5f, 0.5f))
        p1->takeDamage(1);

    float cw = m_state->getCanvasWidth(), ch = m_state->getCanvasHeight();
    m_x = std::max(0.4f, std::min(cw-0.4f, m_x));
    m_y = std::max(0.6f, std::min(ch-0.4f, m_y));
}

void Player2::draw()
{
    if (!m_active) return;
    graphics::drawRect(m_x, m_y, 0.7f, 0.7f, m_brush);
}

void Player2::drawBullet()
{
    if (m_bullet && m_bullet->isAlive()) m_bullet->draw();
}

void Player2::takeDamage(int d)
{
    m_hp -= d;
    if (m_hp <= 0) { m_hp = 0; m_active = false; }
}

void Player2::reset()
{
    m_x = m_state->getCanvasWidth()-1.5f; m_y = m_state->getCanvasHeight()/2.0f;
    m_hp = 10.0f; m_active = true; m_shooting = false;
    if (m_bullet) m_bullet->kill();
}
