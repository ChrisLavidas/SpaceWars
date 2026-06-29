#include "Asteroid.h"
#include "gamestate.h"
#include "util.h"
#include <cmath>
#include <cstdlib>

static float randf(float lo, float hi) {
    return lo + (float)rand() / RAND_MAX * (hi - lo);
}

Asteroid::Asteroid() : GameObject("Asteroid")
{
    // Spawn from left or right edge
    bool fromLeft = (rand() % 2 == 0);
    m_x = fromLeft ? -0.5f : m_state->getCanvasWidth() + 0.5f;
    m_y = randf(0.5f, m_state->getCanvasHeight() - 0.5f);
    m_vx = fromLeft ? randf(0.3f, 1.0f) : randf(-1.0f, -0.3f);
    m_vy = randf(-0.4f, 0.4f);
    m_radius = randf(0.25f, 0.5f);
    m_rot_speed = randf(-0.03f, 0.03f);
    m_hp = 2;
    m_dead = false;
}

void Asteroid::init()
{
    m_brush.outline_opacity = 0.0f;
    m_brush.texture = m_state->getFullAssetPath("bullet_1.png");
}

void Asteroid::update(float dt)
{
    if (m_dead) return;
    float delta = dt / 1000.0f;
    m_x += m_vx * delta * 2.0f;
    m_y += m_vy * delta * 2.0f;
    m_rotation += m_rot_speed;

    // Bounce off top/bottom
    if (m_y - m_radius < 0 || m_y + m_radius > m_state->getCanvasHeight())
        m_vy *= -1.0f;

    // Dead if off screen left/right
    if (m_x < -1.5f || m_x > m_state->getCanvasWidth() + 1.5f)
        m_dead = true;
}

void Asteroid::draw()
{
    if (m_dead) return;

    graphics::setOrientation(m_rotation);

    // Dark rock with texture
    graphics::Brush rockBr;
    SETCOLOR(rockBr.fill_color, 0.6f, 0.5f, 0.4f);
    rockBr.outline_opacity = 0.0f;
    rockBr.fill_opacity = 0.9f;
    graphics::drawDisk(m_x, m_y, m_radius, rockBr);

    // Overlay with slight glow
    graphics::Brush glowBr;
    SETCOLOR(glowBr.fill_color, 1.0f, 0.6f, 0.2f);
    glowBr.fill_opacity = 0.15f;
    glowBr.outline_opacity = 0.0f;
    graphics::drawDisk(m_x, m_y, m_radius * 1.2f, glowBr);

    graphics::resetPose();
}

void Asteroid::hit(int dmg)
{
    m_hp -= dmg;
    if (m_hp <= 0) m_dead = true;
}
