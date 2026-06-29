#include "sgg/graphics.h"
#include "gamestate.h"
#include <Windows.h>

void draw()  { GameState::getInstance()->draw(); }
void update(float dt) { GameState::getInstance()->update(dt); }

int main(int argc, char** argv)
{
    // Hide the console window
    HWND consoleWnd = GetConsoleWindow();
    if (consoleWnd) ShowWindow(consoleWnd, SW_HIDE);

    graphics::createWindow(1200, 600, "Space Wars");
    GameState::getInstance()->init();
    graphics::setDrawFunction(draw);
    graphics::setUpdateFunction(update);
    graphics::setCanvasSize(GameState::getInstance()->getCanvasWidth(),
                            GameState::getInstance()->getCanvasHeight());
    graphics::setCanvasScaleMode(graphics::CANVAS_SCALE_FIT);
    graphics::startMessageLoop();
    return 0;
}
