#include "player.h"
#include "gamestate.h"
#include "Bullet.h"
#include "player2.h"
#include "Asteroid.h"
#include "utility.h"
#include <algorithm>

Player::Player(const std::string& name) : GameObject(name) {}
Player::~Player() { delete m_bullet; }

void Player::init()
{
    m_bullet = new Bullet(true);
    m_bullet->init();
    m_x = 1.5f;
    m_y = m_state->getCanvasHeight() / 2.0f;
    m_hp = 10.0f; m_active = true; m_shooting = false;
    m_brush.outline_opacity = 0.0f;
    m_brush.texture = m_state->getFullAssetPath("myspaceship.png");
}

void Player::update(float dt)
{
    if (!m_active) return;
    float delta = dt / 1000.0f;
    float step = 10.0f * delta / 6.0f;

    if (graphics::getKeyState(graphics::SCANCODE_W)) m_y -= step;
    if (graphics::getKeyState(graphics::SCANCODE_S)) m_y += step;
    if (graphics::getKeyState(graphics::SCANCODE_A)) m_x -= step;
    if (graphics::getKeyState(graphics::SCANCODE_D)) m_x += step;

    if (graphics::getKeyState(graphics::SCANCODE_R)) {
        if (!m_shooting && m_bullet && !m_bullet->isAlive()) {
            m_bullet->fire(m_x + 0.4f, m_y);
            m_shooting = true;
            graphics::playSound(m_state->getFullAssetPath("shoot-6-81136.mp3"), 0.5f, false);
        }
    } else { m_shooting = false; }

    if (m_bullet && m_bullet->isAlive()) {
        m_bullet->update(dt);
        // vs Player 2
        Player2* p2 = m_state->getPlayer2();
        if (p2 && p2->isActive() && checkCollision(
            m_bullet->getX(), m_bullet->getY(), m_bullet->getSize(), m_bullet->getSize(),
            p2->getX(), p2->getY(), 0.5f, 0.5f)) {
            p2->takeDamage(m_bullet->getDamage()); m_bullet->kill();
        }
        // vs Asteroids
        for (auto* a : m_state->getAsteroids()) {
            if (!a->isDead() && checkCollision(
                m_bullet->getX(), m_bullet->getY(), m_bullet->getSize(), m_bullet->getSize(),
                a->getX(), a->getY(), a->getRadius()*2, a->getRadius()*2)) {
                a->hit(m_bullet->getDamage()); m_bullet->kill(); break;
            }
        }
    }

    float cw = m_state->getCanvasWidth(), ch = m_state->getCanvasHeight();
    m_x = std::max(0.4f, std::min(cw-0.4f, m_x));
    m_y = std::max(0.6f, std::min(ch-0.4f, m_y));
}

void Player::draw()
{
    if (!m_active) return;
    graphics::drawRect(m_x, m_y, 0.7f, 0.7f, m_brush);
}

void Player::drawBullet()
{
    if (m_bullet && m_bullet->isAlive()) m_bullet->draw();
}

void Player::takeDamage(int d)
{
    m_hp -= d;
    if (m_hp <= 0) { m_hp = 0; m_active = false; }
}

void Player::reset()
{
    m_x = 1.5f; m_y = m_state->getCanvasHeight()/2.0f;
    m_hp = 10.0f; m_active = true; m_shooting = false;
    if (m_bullet) m_bullet->kill();
}
