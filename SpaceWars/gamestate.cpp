#include "gamestate.h"
#include "level.h"
#include "player.h"
#include "player2.h"
#include "Asteroid.h"
#include "Bullet.h"
#include "utility.h"
#include "util.h"
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>

GameState* GameState::unique_inst = nullptr;
GameState::GameState() { srand((unsigned)time(nullptr)); }
GameState::~GameState()
{
    delete m_player; delete m_player2; delete m_level;
    clearAsteroids();
}

GameState* GameState::getInstance()
{
    if (!unique_inst) unique_inst = new GameState();
    return unique_inst;
}

std::string GameState::getFullAssetPath(const std::string& asset)
{
    return m_asset_path + asset;
}

void GameState::clearAsteroids()
{
    for (auto* a : m_asteroids) delete a;
    m_asteroids.clear();
}

void GameState::setupDifficulty()
{
    switch (m_difficulty) {
    case EASY:   m_max_asteroids = 1; m_asteroid_interval = 5000.0f; break;
    case MEDIUM: m_max_asteroids = 2; m_asteroid_interval = 3500.0f; break;
    case HARD:   m_max_asteroids = 3; m_asteroid_interval = 2000.0f; break;
    }
}

void GameState::spawnAsteroid()
{
    if ((int)m_asteroids.size() >= m_max_asteroids) return;
    Asteroid* a = new Asteroid();
    a->init();
    m_asteroids.push_back(a);
}

// ================================================================
void GameState::init()
{
    graphics::setFont(getFullAssetPath("Roboto-Regular.ttf"));

    graphics::playMusic(getFullAssetPath("music.wav"), 0.5f, true);

    m_level = new Level("MainLevel");
    m_level->init();

    m_player = new Player("Ship1");
    m_player->init();

    m_player2 = new Player2("Ship2");
    m_player2->init();

    m_status = STATUS_START;
    m_score_p1 = 0;
    m_score_p2 = 0;
    m_round = 1;
}

void GameState::startNewRound()
{
    m_player->reset(); m_player2->reset();
    clearAsteroids();
    setupDifficulty();
    m_asteroid_timer = 0.0f;
    m_countdown_timer = 0.0f; m_countdown_num = 3;
    m_end_selection = 0;
    m_status = STATUS_COUNTDOWN;
    graphics::stopMusic();
    graphics::playMusic(getFullAssetPath("one-life-left-to-live-227310.wav"), 0.4f, true);
}

void GameState::goToMenu()
{
    m_player->reset(); m_player2->reset();
    clearAsteroids();
    m_score_p1 = 0; m_score_p2 = 0; m_round = 1;
    m_status = STATUS_START;
    graphics::stopMusic();
    graphics::playMusic(getFullAssetPath("music.wav"), 0.5f, true);
}

// ================================================================
//  UPDATE
// ================================================================
void GameState::update(float dt)
{
    if (dt > 500.0f) return;

    if (m_player && m_player2) {
        float cx = (m_player->getX() + m_player2->getX()) / 2.0f;
        float cy = (m_player->getY() + m_player2->getY()) / 2.0f;
        m_global_offset_x = m_canvas_width / 2.0f - cx;
        m_global_offset_y = m_canvas_height / 2.0f - cy;
    }

    bool enter_now = graphics::getKeyState(graphics::SCANCODE_RETURN);
    bool esc_now = graphics::getKeyState(graphics::SCANCODE_ESCAPE);
    bool up_now = graphics::getKeyState(graphics::SCANCODE_UP) || graphics::getKeyState(graphics::SCANCODE_W);
    bool down_now = graphics::getKeyState(graphics::SCANCODE_DOWN) || graphics::getKeyState(graphics::SCANCODE_S);
    bool enter_p = enter_now && !m_enter_prev;
    bool esc_p = esc_now && !m_esc_prev;
    bool up_p = up_now && !m_up_prev;
    bool down_p = down_now && !m_down_prev;
    m_enter_prev = enter_now; m_esc_prev = esc_now;
    m_up_prev = up_now; m_down_prev = down_now;

    switch (m_status)
    {
    case STATUS_START:
        if (enter_p) { m_naming_who = 1; m_name_p1 = ""; m_status = STATUS_NAMES; }
        break;

    case STATUS_NAMES:
    {
        static bool key_was[26] = { false };
        static bool bs_was = false;

        std::string& name = (m_naming_who == 1) ? m_name_p1 : m_name_p2;

        // Γράμματα A-Z
        for (int sc = graphics::SCANCODE_A; sc <= graphics::SCANCODE_Z; sc++)
        {
            int idx = sc - graphics::SCANCODE_A;
            bool pressed = graphics::getKeyState((graphics::scancode_t)sc);

            if (pressed && !key_was[idx])
            {
                if (name.length() < 12)
                {
                    name += (char)('A' + idx);
                }
            }

            key_was[idx] = pressed;
        }

        // Delete με Backspace
        bool backspace_now = graphics::getKeyState(graphics::SCANCODE_BACKSPACE);
        if (backspace_now && !bs_was)
        {
            if (!name.empty())
            {
                name.pop_back();
            }
        }
        bs_was = backspace_now;

        // Enter για επιβεβαίωση
        if (enter_p)
        {
            if (m_naming_who == 1)
            {
                if (m_name_p1.empty())
                    m_name_p1 = "PLAYER 1";

                m_naming_who = 2;
                m_name_p2 = "";
            }
            else
            {
                if (m_name_p2.empty())
                    m_name_p2 = "PLAYER 2";

                m_status = STATUS_DIFFICULTY;
            }
        }

        break;
    }

    case STATUS_DIFFICULTY:
        if (up_p) m_difficulty = (Difficulty)std::max(0, (int)m_difficulty - 1);
        if (down_p) m_difficulty = (Difficulty)std::min(2, (int)m_difficulty + 1);
        if (enter_p) startNewRound();
        if (esc_p) m_status = STATUS_START;
        break;

    case STATUS_COUNTDOWN:
        m_countdown_timer += dt;
        if (m_countdown_timer > 900.0f) {
            m_countdown_timer = 0.0f; m_countdown_num--;
            if (m_countdown_num < 0) m_status = STATUS_PLAYING;
        }
        break;

    case STATUS_PLAYING:
        if (m_level) m_level->update(dt);

        // Asteroids
        m_asteroid_timer += dt;
        if (m_asteroid_timer > m_asteroid_interval) {
            spawnAsteroid(); m_asteroid_timer = 0.0f;
        }
        for (auto* a : m_asteroids) a->update(dt);

        // Asteroid vs players
        for (auto* a : m_asteroids) {
            if (a->isDead()) continue;
            if (m_player && m_player->isActive()) {
                if (checkCollision(a->getX(), a->getY(), a->getRadius()*2, a->getRadius()*2,
                    m_player->getX(), m_player->getY(), 0.5f, 0.5f)) {
                    m_player->takeDamage(1); a->hit(10);
                }
            }
            if (m_player2 && m_player2->isActive()) {
                if (checkCollision(a->getX(), a->getY(), a->getRadius()*2, a->getRadius()*2,
                    m_player2->getX(), m_player2->getY(), 0.5f, 0.5f)) {
                    m_player2->takeDamage(1); a->hit(10);
                }
            }
        }

        // Remove dead asteroids
        m_asteroids.erase(
            std::remove_if(m_asteroids.begin(), m_asteroids.end(),
                [](Asteroid* a) { if (a->isDead()) { delete a; return true; } return false; }),
            m_asteroids.end());

        // Check death
        if (m_player && m_player->getHP() <= 0) {
            m_score_p2++; m_winner = 2;
            graphics::stopMusic();
            graphics::playSound(getFullAssetPath("dead-8bit-41400.wav"), 0.6f);
            m_status = STATUS_END; m_end_selection = 0;
        }
        if (m_player2 && m_player2->getHP() <= 0) {
            m_score_p1++; m_winner = 1;
            graphics::stopMusic();
            graphics::playSound(getFullAssetPath("dead-8bit-41400.wav"), 0.6f);
            m_status = STATUS_END; m_end_selection = 0;
        }
        break;

    case STATUS_END:
        if (up_p) m_end_selection = std::max(0, m_end_selection - 1);
        if (down_p) m_end_selection = std::min(2, m_end_selection + 1);
        if (enter_p) {
            if (m_end_selection == 0) { m_round++; startNewRound(); }        // Play again
            else if (m_end_selection == 1) { m_status = STATUS_DIFFICULTY; }  // Change level
            else { goToMenu(); }                                              // Main menu
        }
        break;
    }
}

// ================================================================
//  DRAW
// ================================================================
void GameState::draw()
{
    switch (m_status) {
    case STATUS_START:     drawStartScreen(); break;
    case STATUS_NAMES:     drawNamesScreen(); break;
    case STATUS_DIFFICULTY:drawDifficultyScreen(); break;
    case STATUS_COUNTDOWN: drawCountdown(); break;
    case STATUS_PLAYING:   drawPlaying(); break;
    case STATUS_END:       drawEndScreen(); break;
    }
}

// ================================================================
void GameState::drawHealthBar(float x, float y, float w, float h,
    float pct, float r, float g, float b)
{
    graphics::Brush bgBr;
    SETCOLOR(bgBr.fill_color, 0.15f, 0.15f, 0.2f);
    bgBr.outline_opacity = 0.0f;
    graphics::drawRect(x + w / 2.0f, y, w, h, bgBr);

    float fw = w * pct;
    if (fw > 0.01f) {
        graphics::Brush fillBr;
        SETCOLOR(fillBr.fill_color, r, g, b);
        fillBr.outline_opacity = 0.0f;
        fillBr.gradient = true; fillBr.gradient_dir_u = 1.0f; fillBr.gradient_dir_v = 0.0f;
        SETCOLOR(fillBr.fill_secondary_color, r*0.5f, g*0.5f, b*0.5f);
        graphics::drawRect(x + fw / 2.0f, y, fw, h, fillBr);
    }
    graphics::Brush borderBr;
    borderBr.fill_opacity = 0.0f;
    SETCOLOR(borderBr.outline_color, r, g, b);
    borderBr.outline_opacity = 0.4f; borderBr.outline_width = 1.5f;
    graphics::drawRect(x + w / 2.0f, y, w, h, borderBr);
}

// ================================================================
//  START SCREEN
// ================================================================
void GameState::drawStartScreen()
{
    float w = m_canvas_width, h = m_canvas_height;

    // Black background first
    graphics::Brush black;
    SETCOLOR(black.fill_color, 0, 0, 0);
    black.outline_opacity = 0;
    graphics::drawRect(w/2, h/2, w + 1, h + 1, black);

    // Space background
    graphics::Brush bgBr;
    bgBr.outline_opacity = 0.0f;
    bgBr.texture = getFullAssetPath("space.png");
    graphics::drawRect(w/2, h/2, w, h, bgBr);

    // Dark overlay
    graphics::Brush ov;
    SETCOLOR(ov.fill_color, 0, 0, 0.02f);
    ov.fill_opacity = 0.6f;
    ov.outline_opacity = 0;
    graphics::drawRect(w/2, h/2, w + 1, h + 1, ov);

    // Title
    graphics::Brush t;
    t.outline_opacity = 0;
    SETCOLOR(t.fill_color, 0.0f, 0.85f, 1.0f);
    t.fill_opacity = 1.0f;
    graphics::drawText(w/2 - 2.5f, 1.5f, 0.6f, "SPACE WARS", t);

    // Flashing start text
    float al = 0.4f + 0.6f * sinf(graphics::getGlobalTime() / 300.0f);
    SETCOLOR(t.fill_color, 1, 1, 1);
    t.fill_opacity = al;
    graphics::drawText(w/2 - 2.0f, 2.8f, 0.28f, "PRESS ENTER TO START", t);

    // Controls
    t.fill_opacity = 0.6f;
    SETCOLOR(t.fill_color, 0.0f, 0.7f, 1.0f);
    graphics::drawText(w/2 - 1.5f, 3.8f, 0.18f, "P1: WASD + R shoot", t);
    SETCOLOR(t.fill_color, 1.0f, 0.3f, 0.5f);
    graphics::drawText(w/2 - 1.5f, 4.2f, 0.18f, "P2: Arrows + L shoot", t);

    // Ships
    graphics::Brush sh;
    sh.outline_opacity = 0;
    sh.texture = getFullAssetPath("myspaceship.png");
    graphics::drawRect(1.2f, 2.2f, 0.6f, 0.6f, sh);
    sh.texture = getFullAssetPath("enemyspaceship.png");
    graphics::drawRect(w - 1.2f, 2.2f, 0.6f, 0.6f, sh);

    graphics::resetPose();
}

// ================================================================
//  NAMES SCREEN
// ================================================================
void GameState::drawNamesScreen()
{
    float w = m_canvas_width, h = m_canvas_height;
    graphics::Brush bg; SETCOLOR(bg.fill_color, 0.02f, 0.02f, 0.08f); bg.outline_opacity=0;
    graphics::drawRect(w/2, h/2, w, h, bg);

    graphics::Brush t; t.outline_opacity=0;
    SETCOLOR(t.fill_color, 1,1,1);
    graphics::drawText(w/2-1.8f, 1.0f, 0.35f, "ENTER YOUR NAMES", t);

    // Player 1 name
    if (m_naming_who == 1) { SETCOLOR(t.fill_color, 0, 0.85f, 1.0f); }
    else { SETCOLOR(t.fill_color, 0.5f, 0.5f, 0.5f); }
    graphics::drawText(w/2-1.5f, 2.0f, 0.22f, "Player 1:", t);
    std::string disp1 = m_name_p1;
    if (m_naming_who == 1) disp1 += "_";
    graphics::drawText(w/2-1.5f, 2.4f, 0.28f, disp1, t);

    // Player 2 name
    if (m_naming_who == 2) { SETCOLOR(t.fill_color, 1.0f, 0.3f, 0.5f); }
    else { SETCOLOR(t.fill_color, 0.5f, 0.5f, 0.5f); }
    graphics::drawText(w/2-1.5f, 3.2f, 0.22f, "Player 2:", t);
    std::string disp2 = m_name_p2;
    if (m_naming_who == 2) disp2 += "_";
    graphics::drawText(w/2-1.5f, 3.6f, 0.28f, disp2, t);

    SETCOLOR(t.fill_color, 1,1,1); t.fill_opacity = 0.4f;
    graphics::drawText(w/2-1.8f, 4.5f, 0.16f, "Type name + ENTER to confirm", t);
    graphics::resetPose();
}

// ================================================================
//  DIFFICULTY SCREEN
// ================================================================
void GameState::drawDifficultyScreen()
{
    float w = m_canvas_width, h = m_canvas_height;
    graphics::Brush bg; SETCOLOR(bg.fill_color, 0.02f, 0.02f, 0.08f); bg.outline_opacity=0;
    graphics::drawRect(w/2, h/2, w, h, bg);

    graphics::Brush t; t.outline_opacity=0;
    SETCOLOR(t.fill_color, 1,1,1);
    graphics::drawText(w/2-1.8f, 1.0f, 0.35f, "SELECT DIFFICULTY", t);

    const char* labels[] = {"EASY", "MEDIUM", "HARD"};
    const char* descs[] = {"1 meteor, slow", "2 meteors, normal", "3 meteors, fast"};
    float colors[][3] = {{0,1,0.4f},{1,0.7f,0},{1,0.2f,0.2f}};

    for (int i = 0; i < 3; i++) {
        float y = 2.0f + i * 0.9f;
        bool sel = ((int)m_difficulty == i);

        if (sel) {
            graphics::Brush hlBr;
            SETCOLOR(hlBr.fill_color, colors[i][0], colors[i][1], colors[i][2]);
            hlBr.fill_opacity = 0.15f; hlBr.outline_opacity = 0;
            graphics::drawRect(w/2, y, 5.0f, 0.6f, hlBr);

            graphics::Brush arrow; arrow.outline_opacity=0;
            SETCOLOR(arrow.fill_color, colors[i][0], colors[i][1], colors[i][2]);
            graphics::drawText(w/2-2.8f, y+0.1f, 0.25f, ">", arrow);
        }

        graphics::Brush lb; lb.outline_opacity=0;
        SETCOLOR(lb.fill_color, colors[i][0], colors[i][1], colors[i][2]);
        lb.fill_opacity = sel ? 1.0f : 0.4f;
        graphics::drawText(w/2-2.2f, y+0.1f, 0.28f, labels[i], lb);

        graphics::Brush db; db.outline_opacity=0;
        SETCOLOR(db.fill_color, 0.7f, 0.7f, 0.7f);
        db.fill_opacity = sel ? 0.7f : 0.3f;
        graphics::drawText(w/2+0.5f, y+0.08f, 0.16f, descs[i], db);
    }

    graphics::Brush hint; hint.outline_opacity=0;
    SETCOLOR(hint.fill_color, 1,1,1); hint.fill_opacity=0.4f;
    graphics::drawText(w/2-2.0f, 4.5f, 0.16f, "Up/Down to select, ENTER to play", hint);
    graphics::resetPose();
}

// ================================================================
//  COUNTDOWN
// ================================================================
void GameState::drawCountdown()
{
    float w = m_canvas_width, h = m_canvas_height;
    if (m_level) m_level->draw();
    if (m_player) m_player->draw();
    if (m_player2) m_player2->draw();

    graphics::Brush ov; SETCOLOR(ov.fill_color,0,0,0.03f); ov.fill_opacity=0.5f; ov.outline_opacity=0;
    graphics::drawRect(w/2, h/2, w, h, ov);

    char txt[16];
    if (m_countdown_num > 0) sprintf_s(txt, "%d", m_countdown_num);
    else sprintf_s(txt, "FIGHT!");

    graphics::Brush nb; nb.outline_opacity=0;
    if (m_countdown_num > 0) {
        SETCOLOR(nb.fill_color, 1,1,1);
        graphics::drawText(w/2-0.3f, h/2+0.3f, 0.8f, txt, nb);
    } else {
        SETCOLOR(nb.fill_color, 1, 0.7f, 0);
        graphics::drawText(w/2-1.0f, h/2+0.3f, 0.6f, txt, nb);
    }

    char rt[32]; sprintf_s(rt, "Round %d", m_round);
    graphics::Brush rb; rb.outline_opacity=0; SETCOLOR(rb.fill_color,1,1,1); rb.fill_opacity=0.5f;
    graphics::drawText(w/2-0.5f, h/2+1.0f, 0.2f, rt, rb);

    const char* diff[] = {"Easy","Medium","Hard"};
    graphics::drawText(w/2-0.4f, h/2+1.4f, 0.16f, diff[m_difficulty], rb);
    graphics::resetPose();
}

// ================================================================
//  PLAYING
// ================================================================
void GameState::drawPlaying()
{
    float w = m_canvas_width;
    if (m_level) m_level->draw();

    // Draw asteroids
    for (auto* a : m_asteroids) a->draw();

    // HUD
    float hp1 = m_player ? (m_player->getHP() / 10.0f) : 0;
    drawHealthBar(0.3f, 0.35f, 2.8f, 0.2f, hp1, 0, 0.85f, 1);
    float hp2 = m_player2 ? (m_player2->getHP() / 10.0f) : 0;
    drawHealthBar(w-3.1f, 0.35f, 2.8f, 0.2f, hp2, 1, 0.2f, 0.4f);

    graphics::Brush lb; lb.outline_opacity=0;
    SETCOLOR(lb.fill_color, 0, 0.85f, 1); lb.fill_opacity=0.8f;
    graphics::drawText(0.3f, 0.15f, 0.13f, m_name_p1, lb);
    SETCOLOR(lb.fill_color, 1, 0.2f, 0.4f);
    graphics::drawText(w-1.8f, 0.15f, 0.13f, m_name_p2, lb);

    char sc[32]; sprintf_s(sc, "%d - %d", m_score_p1, m_score_p2);
    graphics::Brush sb; sb.outline_opacity=0; SETCOLOR(sb.fill_color, 1, 0.7f, 0); sb.fill_opacity=0.9f;
    graphics::drawText(w/2-0.4f, 0.3f, 0.25f, sc, sb);

    char rt[20]; sprintf_s(rt, "Round %d", m_round);
    sb.fill_opacity=0.35f; SETCOLOR(sb.fill_color,1,1,1);
    graphics::drawText(w/2-0.45f, 0.55f, 0.12f, rt, sb);
    graphics::resetPose();
}

// ================================================================
//  END SCREEN
// ================================================================

void GameState::drawEndScreen()
{
    float w = m_canvas_width, h = m_canvas_height;

    // Κοινό background για όλους
    graphics::Brush bgBr;
    bgBr.outline_opacity = 0;
    bgBr.texture = getFullAssetPath("gameover_bg.png");
    graphics::drawRect(w / 2, h / 2, w, h, bgBr);

    // Σκούρο overlay
    graphics::Brush ov;
    SETCOLOR(ov.fill_color, 0, 0, 0);
    ov.fill_opacity = 0.55f;
    ov.outline_opacity = 0;
    graphics::drawRect(w / 2, h / 2, w, h, ov);

    // Νικητής
    graphics::Brush wb;
    wb.outline_opacity = 0;

    if (m_winner == 1)
    {
        SETCOLOR(wb.fill_color, 0, 0.85f, 1);
    }
    else
    {
        SETCOLOR(wb.fill_color, 1, 0.3f, 0.5f);
    }
    std::string winText = (m_winner == 1) ? "PLAYER 1 WINS!" : "PLAYER 2 WINS!";
    graphics::drawText(w / 2 - 2.3f, 1.1f, 0.45f, winText, wb);

    // Score
    char sc[32];
    sprintf_s(sc, "%d - %d", m_score_p1, m_score_p2);

    graphics::Brush scb;
    scb.outline_opacity = 0;
    SETCOLOR(scb.fill_color, 1, 0.7f, 0);
    scb.fill_opacity = 1.0f;
    graphics::drawText(w / 2 - 0.5f, 1.8f, 0.4f, sc, scb);

    // Round
    char rt[32];
    sprintf_s(rt, "Round %d", m_round);

    SETCOLOR(scb.fill_color, 1, 1, 1);
    scb.fill_opacity = 0.5f;
    graphics::drawText(w / 2 - 0.6f, 2.3f, 0.17f, rt, scb);

    // Επιλογές menu
    const char* opts[] = { "NEXT ROUND", "CHANGE LEVEL", "MAIN MENU" };

    for (int i = 0; i < 3; i++)
    {
        float y = 3.0f + i * 0.55f;
        bool sel = (m_end_selection == i);

        graphics::Brush ob;
        ob.outline_opacity = 0;

        if (sel)
        {
            float al = 0.6f + 0.4f * sinf(graphics::getGlobalTime() / 200.0f);
            SETCOLOR(ob.fill_color, 0, 0.85f, 1);
            ob.fill_opacity = al;
            graphics::drawText(w / 2 - 2.2f, y, 0.22f, ">", ob);
        }

        SETCOLOR(ob.fill_color, 1, 1, 1);
        ob.fill_opacity = sel ? 1.0f : 0.4f;
        graphics::drawText(w / 2 - 1.8f, y, 0.22f, opts[i], ob);
    }

    // Hint
    graphics::Brush hb;
    hb.outline_opacity = 0;
    SETCOLOR(hb.fill_color, 1, 1, 1);
    hb.fill_opacity = 0.3f;
    graphics::drawText(w / 2 - 1.5f, 4.7f, 0.13f, "Up/Down + ENTER to select", hb);

    graphics::resetPose();
}