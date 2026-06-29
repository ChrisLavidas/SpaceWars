#include "Bullet.h"
#include "gamestate.h"
#include "util.h"
#include <cmath>

Bullet::Bullet(bool is_player1)
    : GameObject("Bullet"), m_is_player1(is_player1)
{
}

void Bullet::init() {}

void Bullet::fire(float x, float y)
{
    m_x = x; m_y = y; m_alive = true;
}

bool Bullet::isOutOfBounds()
{
    if (m_x < -0.5f || m_x > m_state->getCanvasWidth() + 0.5f)
    { m_alive = false; return true; }
    return false;
}

void Bullet::update(float dt)
{
    if (!m_alive) return;
    float dir = m_is_player1 ? 1.0f : -1.0f;
    m_x += dir * m_speed * dt / 8.0f;
    isOutOfBounds();
}

void Bullet::draw()
{
    if (!m_alive) return;
    float glow = 0.7f + 0.3f * sinf(graphics::getGlobalTime() / 60.0f);
    float dir = m_is_player1 ? 1.0f : -1.0f;

    // Outer glow
    graphics::Brush glowBr;
    glowBr.outline_opacity = 0.0f;
    if (m_is_player1) { SETCOLOR(glowBr.fill_color, 0.0f, 0.8f, 1.0f); }
    else { SETCOLOR(glowBr.fill_color, 1.0f, 0.2f, 0.4f); }
    glowBr.fill_opacity = glow * 0.25f;
    graphics::drawRect(m_x, m_y, m_size * 2.0f, m_size * 0.5f, glowBr);

    // Core laser line
    graphics::Brush laserBr;
    if (m_is_player1) { SETCOLOR(laserBr.outline_color, 0.3f, 1.0f, 1.0f); }
    else { SETCOLOR(laserBr.outline_color, 1.0f, 0.5f, 0.7f); }
    laserBr.outline_opacity = 1.0f;
    laserBr.outline_width = 2.5f;
    graphics::drawLine(m_x - dir * m_size * 0.5f, m_y,
                       m_x + dir * m_size * 0.5f, m_y, laserBr);

    // Bright tip
    graphics::Brush tipBr;
    SETCOLOR(tipBr.fill_color, 1.0f, 1.0f, 1.0f);
    tipBr.fill_opacity = glow * 0.9f;
    tipBr.outline_opacity = 0.0f;
    graphics::drawDisk(m_x + dir * m_size * 0.3f, m_y, 0.05f, tipBr);
}
