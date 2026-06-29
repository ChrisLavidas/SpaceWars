#pragma once
#include "gameobject.h"
#include "sgg/graphics.h"

class Level : public GameObject
{
    graphics::Brush m_brush_bg;
public:
    Level(const std::string& name = "Level");
    ~Level() {}
    void init() override;
    void update(float dt) override;
    void draw() override;
};
