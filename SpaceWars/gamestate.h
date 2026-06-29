#pragma once
#include <string>
#include <vector>
#include "sgg/graphics.h"

class Level;
class Player;
class Player2;
class Asteroid;

class GameState
{
public:
    enum Status {
        STATUS_START,       // Main menu
        STATUS_NAMES,       // Enter player names
        STATUS_DIFFICULTY,  // Choose difficulty
        STATUS_COUNTDOWN,   // 3-2-1
        STATUS_PLAYING,     // Game
        STATUS_END          // Round over
    };

    enum Difficulty { EASY = 0, MEDIUM, HARD };

private:
    static GameState* unique_inst;

    Level* m_level = nullptr;
    Player* m_player = nullptr;
    Player2* m_player2 = nullptr;
    std::vector<Asteroid*> m_asteroids;

    std::string m_asset_path = "assets\\";
    float m_canvas_width = 10.0f;
    float m_canvas_height = 5.0f;

    Status m_status = STATUS_START;
    Difficulty m_difficulty = MEDIUM;
    int m_winner = 0; // 1 or 2

    // Player names
    std::string m_name_p1 = "PLAYER 1";
    std::string m_name_p2 = "PLAYER 2";
    int m_naming_who = 1; // which player is typing name

    // Score
    int m_score_p1 = 0;
    int m_score_p2 = 0;
    int m_round = 1;

    // Countdown
    float m_countdown_timer = 0.0f;
    int m_countdown_num = 3;

    // Asteroids
    float m_asteroid_timer = 0.0f;
    int m_max_asteroids = 3;
    float m_asteroid_interval = 3000.0f;

    // Key debounce
    bool m_enter_prev = false;
    bool m_esc_prev = false;
    bool m_up_prev = false;
    bool m_down_prev = false;
    int m_end_selection = 0; // 0=next round, 1=change level, 2=main menu

    // Drawing
    void drawStartScreen();
    void drawNamesScreen();
    void drawDifficultyScreen();
    void drawCountdown();
    void drawPlaying();
    void drawEndScreen();
    void drawHealthBar(float x, float y, float w, float h, float pct, float r, float g, float b);

    // Logic
    void startNewRound();
    void goToMenu();
    void spawnAsteroid();
    void clearAsteroids();
    void setupDifficulty();

    GameState();

public:
    static GameState* getInstance();
    ~GameState();

    void init();
    void update(float dt);
    void draw();

    float getCanvasWidth() const { return m_canvas_width; }
    float getCanvasHeight() const { return m_canvas_height; }
    std::string getFullAssetPath(const std::string& asset);

    Player* getPlayer() { return m_player; }
    Player2* getPlayer2() { return m_player2; }
    std::vector<Asteroid*>& getAsteroids() { return m_asteroids; }

    float m_global_offset_x = 0.0f;
    float m_global_offset_y = 0.0f;
};
