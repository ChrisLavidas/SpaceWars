#pragma once
#include "gameobject.h"
#include "sgg/graphics.h"

class Bullet;

class Player2 : public GameObject
{
    Bullet* m_bullet = nullptr;
    graphics::Brush m_brush;
    float m_x = 9.0f;
    float m_y = 2.5f;
    float m_hp = 10.0f;
    bool m_shooting = false;

public:
    Player2(const std::string& name);
    ~Player2();

    void init() override;
    void update(float dt) override;
    void draw() override;
    void drawBullet();

    // Getters
    float getX() const { return m_x; }
    float getY() const { return m_y; }
    float getHP() const { return m_hp; }

    // Actions
    void takeDamage(int dmg);
    void reset();
};
