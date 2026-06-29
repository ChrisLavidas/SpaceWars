#include "level.h"
#include "gamestate.h"
#include "player.h"
#include "player2.h"

Level::Level(const std::string& name) : GameObject(name) {}

void Level::init()
{
    m_brush_bg.outline_opacity = 0.0f;
    m_brush_bg.texture = m_state->getFullAssetPath("space.png");
}

void Level::update(float dt)
{
    GameState* gs = GameState::getInstance();
    Player* p1 = gs->getPlayer();
    Player2* p2 = gs->getPlayer2();
    if (p1 && p1->isActive()) p1->update(dt);
    if (p2 && p2->isActive()) p2->update(dt);
}

void Level::draw()
{
    GameState* gs = GameState::getInstance();
    float w = gs->getCanvasWidth(), h = gs->getCanvasHeight();
    float ox = gs->m_global_offset_x + w/2.0f;
    float oy = gs->m_global_offset_y + h/2.0f;
    graphics::drawRect(ox, oy, 2.5f*w, 5.0f*w, m_brush_bg);

    Player* p1 = gs->getPlayer();
    Player2* p2 = gs->getPlayer2();
    if (p1 && p1->isActive()) { p1->draw(); p1->drawBullet(); }
    if (p2 && p2->isActive()) { p2->draw(); p2->drawBullet(); }
}
