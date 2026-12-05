// MIT License - see LICENSE
//
// Kellings: the screens (title, level select, briefing, play, results), the toolbar and the input handling. The game
// draws into a 320x230 Canvas; a front end shows it scaled up, feeds it pointer and key events, calls tick() every
// 80 ms and plays the sounds it asks for. desktop/main.cpp is the Nt front end, web/main.cpp the browser one.
#pragma once

#include "levels.h"

#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace kl {

enum class Key { Left, Right, Up, Down, Enter, Space, Escape, P, F, R, M, Plus, Minus, A, D, N1, N2, N3, N4, N5, N6, N7, N8 };
enum class Sfx { Click, Assign, Deny, Hatch, Cheers, Pop, Splash, Oi, Win, Lose };

class Game {
public:
    static constexpr int SW = 320, SH = 230, PF = 180, TickMs = 80;

    Game();
    Canvas screen{SW, SH};

    // Hooks for the front end.
    std::function<void(Sfx)> sound;
    std::function<std::string()> loadProgress;
    std::function<void(const std::string &)> saveProgress;

    void start(); // reads the saved medals
    void tick();
    void render();

    void pointerDown(double x, double y, bool touch);
    void pointerMove(double x, double y, bool touch);
    void pointerUp(double x, double y);
    void pointerLeave();
    void keyDown(Key k);
    void keyUp(Key k);

    // For buttons outside the game screen.
    void togglePause();
    void toggleFast();
    void restartLevel();
    void toLevels();
    bool soundOn() const { return m_soundOn; }
    void setSoundOn(bool on) { m_soundOn = on; }

    // For tests and screenshots.
    void playLevel(int i);
    World *world() { return m_world.get(); }

private:
    enum class Screen { Title, Select, Brief, Play, Result };
    struct Hit { int x, y, w, h; std::function<void()> fn; };
    struct Run { int level, sel, rate, nuke = 0; double time; bool paused = false, fast = false; std::array<int, kSkillCount> left; };
    struct Result { int saved, pct, need, medal; bool pass; };

    void play(Sfx s) { if (m_soundOn && sound) sound(s); }
    std::unique_ptr<World> makeWorld(int i) const;
    void brief(int i);
    void startLevel();
    void endLevel();
    bool canAssign(const Kelly &k, Act a) const;
    Kelly *hovered();
    void clickPlayfield();
    void selectSkill(int i);
    void toolbarPress(double x, double ly);
    void rateStep(int up);
    void mapJump(double x);
    void persist();

    void box(int x, int y, int w, int h, const std::string &label, std::function<void()> fn, bool hot = false);
    void center(const std::string &s, int y, uint32_t col, bool big = false);
    void skillButton(int x, int y, bool sel);
    void skillIcon(int i, int x, int y);
    void drawTitle();
    void drawSelect();
    void drawBrief();
    void drawPlay();
    void drawResult();
    void drawCursor();

    Screen m_screen = Screen::Title;
    int m_t = 0, m_level = 0, m_sel = 0;
    std::unique_ptr<World> m_world;
    Run m_run{};
    Result m_result{};
    std::vector<Hit> m_hits;
    std::vector<int> m_medals;
    bool m_soundOn = true;
    struct Pointer { double x = 160, y = 90, sx = 0, sy = 0, lastX = 0; bool in = false, down = false, moved = false, touch = false, map = false; int hold = -1, holdT = 0; } m_ptr;
    bool m_keys[32] = {};
};

} // namespace kl
