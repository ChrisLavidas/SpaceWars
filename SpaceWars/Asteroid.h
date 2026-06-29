#pragma once
#include "gameobject.h"
#include "sgg/graphics.h"

class Asteroid : public GameObject
{
    float m_x, m_y;
    float m_vx, m_vy;
    float m_radius;
    float m_rotation = 0.0f;
    float m_rot_speed;
    int m_hp = 2;
    bool m_dead = false;
    graphics::Brush m_brush;

public:
    Asteroid();
    ~Asteroid() {}

    void init() override;
    void update(float dt) override;
    void draw() override;

    float getX() const { return m_x; }
    float getY() const { return m_y; }
    float getRadius() const { return m_radius; }
    bool isDead() const { return m_dead; }
    void hit(int dmg);
};
