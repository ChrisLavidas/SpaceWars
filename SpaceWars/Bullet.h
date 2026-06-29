#pragma once
#include "gameobject.h"
#include "sgg/graphics.h"

class Bullet : public GameObject
{
    graphics::Brush m_brush;
    bool m_is_player1;       // true = moves right, false = moves left
    int m_damage = 1;
    float m_x = 0.0f, m_y = 0.0f;
    float m_speed = 0.06f;
    float m_size = 0.35f;
    bool m_alive = false;

public:
    Bullet(bool is_player1);
    ~Bullet() {}

    void fire(float x, float y);
    bool isOutOfBounds();

    // Getters
    float getX() const { return m_x; }
    float getY() const { return m_y; }
    float getSize() const { return m_size; }
    int getDamage() const { return m_damage; }
    bool isAlive() const { return m_alive; }
    bool isPlayer1() const { return m_is_player1; }

    // Setters
    void kill() { m_alive = false; }
    void setPos(float x, float y) { m_x = x; m_y = y; }

    void update(float dt) override;
    void draw() override;
    void init() override;
};
