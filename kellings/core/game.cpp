// MIT License - see LICENSE
#include "game.h"

#include "gfx.h"

#include <sstream>

namespace kl {

namespace {

const uint32_t kGreen = C(0x7ee06a);
const char *const kMedals[4] = {"", "CASK", "BOTTLE", "MAGNUM"};
const uint32_t kMedalCol[4] = {0, C(0xa0682f), C(0x2f7d3a), C(0xffd23f)};
const char *const kLoading[5] = {"POURING THE FIRST GLASS", "WAXING THE CROCS", "SHAKING THE COCKTAILS", "COUNTING KELLYS",
                                 "OPENING THE ESKY HATCH"};

std::string pad2(int v) { return v < 10 ? "0" + std::to_string(v) : std::to_string(v); }

using Pts = std::vector<std::pair<double, double>>;
Pts mirror(const Pts &p) { Pts o; for (auto [x, y] : p) o.push_back({100 - x, y}); return o; }
bool inside(double x, double y, const Pts &pts) {
    bool in = false;
    for (size_t i = 0, j = pts.size() - 1; i < pts.size(); j = i++) {
        auto [xi, yi] = pts[i];
        auto [xj, yj] = pts[j];
        if ((yi > y) != (yj > y) && x < (xj - xi) * (y - yi) / (yj - yi) + xi) in = !in;
    }
    return in;
}

// Kelly as she appears on the title screen, 100x160: long blonde hair, a polka-dot cocktail dress, a pink cocktail
// with an umbrella, pearl earrings and pink Crocs.
Canvas makeKellyFigure() {
    Canvas c(100, 160);
    const uint32_t HA = C(0xe6bf78), HL = C(0xf7dfa6), HS = C(0xb8894a), HD = C(0x8f6634), SK = C(0xf2b48e), SKS = C(0xd9906c),
                   TOP = C(0xf5ede0), TOPS = C(0xdcd2c2), DOT = C(0x151515), CR = C(0xff5fa2), CRS = C(0xd63f80), CRL = C(0xff9cc6);
    const Pts hairL = {{34, 28}, {31, 62}, {29, 94}, {36, 98}, {42, 96}, {41, 60}, {40, 40}};
    ell(c, 50, 27, 17, 18, HA); poly(c, hairL, HA); poly(c, mirror(hairL), HA);
    line(c, 36, 44, 33, 92, HS); line(c, 64, 44, 67, 92, HS); line(c, 33, 40, 31, 80, HL); line(c, 67, 40, 69, 80, HL);
    poly(c, {{45, 42}, {55, 42}, {56, 55}, {44, 55}}, SK); rect(c, 45, 44, 11, 2, SKS);
    poly(c, {{23, 62}, {30, 62}, {33, 96}, {27, 98}}, SK); line(c, 23, 63, 27, 97, SKS); ell(c, 31, 98, 3, 3, SK);
    poly(c, {{69, 62}, {76, 61}, {83, 83}, {77, 86}}, SK); poly(c, {{77, 86}, {83, 82}, {88, 58}, {82, 56}}, SK); line(c, 77, 85, 82, 57, SKS);
    const Pts torso = {{35, 52}, {65, 52}, {67, 98}, {33, 98}};
    poly(c, torso, TOP); ell(c, 30, 60, 9, 8, TOP); ell(c, 70, 60, 9, 8, TOP);
    poly(c, {{60, 56}, {65, 52}, {67, 98}, {62, 98}}, TOPS); rect(c, 23, 67, 15, 1, TOPS); rect(c, 62, 67, 15, 1, TOPS); ell(c, 50, 52, 7, 4, SK);
    for (int y = 55, r = 0; y <= 96; y += 6, ++r)
        for (int x = 22 + (r % 2) * 4; x <= 78; x += 8) {
            const bool sleeve = ((x - 30) * (x - 30) / 81.0 + (y - 60) * (y - 60) / 64.0 <= .8) ||
                                ((x - 70) * (x - 70) / 81.0 + (y - 60) * (y - 60) / 64.0 <= .8);
            if ((inside(x, y, torso) || sleeve) && !((x - 50) * (x - 50) / 49.0 + (y - 52) * (y - 52) / 16.0 <= 1.4))
                rect(c, x, y, 2, 2, DOT);
        }
    const Pts legL = {{34, 113}, {47, 115}, {45, 147}, {38, 147}};
    poly(c, legL, SK); poly(c, mirror(legL), SK); line(c, 46, 116, 44, 146, SKS); line(c, 54, 116, 56, 146, SKS);
    const Pts skirt = {{33, 96}, {67, 96}, {75, 122}, {25, 122}};
    poly(c, skirt, TOP); poly(c, {{61, 96}, {67, 96}, {75, 122}, {67, 122}}, TOPS); rect(c, 25, 121, 51, 1, TOPS);
    for (int y = 103, r = 0; y <= 119; y += 6, ++r)
        for (int x = 26 + (r % 2) * 4; x <= 74; x += 8)
            if (inside(x, y, skirt)) rect(c, x, y, 2, 2, DOT);
    rect(c, 33, 96, 35, 3, CR); rect(c, 33, 96, 35, 1, CRL); ell(c, 58, 98, 3, 2, CR); // the sash
    for (int s : {1, -1}) { // the Crocs
        const int cx = s > 0 ? 41 : 59;
        ell(c, cx, 151, 9, 5, CR);
        Pts upper = {{double(cx - 8), 147}, {double(cx + 6), 147}, {double(cx + 9), 151}, {double(cx - 9), 151}};
        if (s < 0) for (auto &p : upper) p.first = 2 * cx - p.first;
        poly(c, upper, CR);
        rect(c, cx - 7, 147, 13, 1, CRL); rect(c, cx - 9, 155, 19, 1, CRS);
        for (auto [dx, dy] : {std::pair{-4, 149}, {0, 148}, {4, 149}, {-2, 152}, {2, 152}, {6, 151}}) rect(c, cx + dx * s, dy, 1, 1, CRS);
        line(c, cx - 8 * s, 150, cx - 10 * s, 147, CRS);
        rect(c, cx - 6 * s, 149, 2, 1, pal('R')); rect(c, cx - 6 * s, 150, 1, 1, C(0xffffff));
    }
    ell(c, 50, 29, 12, 15, SK); rect(c, 38, 27, 2, 10, SKS); rect(c, 61, 27, 2, 10, SKS);
    rect(c, 41, 35, 3, 1, C(0xeba08c)); rect(c, 57, 35, 3, 1, C(0xeba08c));
    for (int ex : {42, 53}) {
        rect(c, ex, 29, 5, 2, C(0xffffff)); rect(c, ex + 2, 29, 2, 2, C(0x3f86d8)); rect(c, ex + 3, 29, 1, 1, C(0xbfe0ff));
        rect(c, ex - 1, 28, 7, 1, C(0x1a1010));
        for (int i = 0; i < 4; ++i) rect(c, ex - 1 + i * 2, 27, 1, 1, C(0x1a1010));
    }
    line(c, 41, 24, 47, 23, C(0xa67a44)); line(c, 53, 23, 59, 24, C(0xa67a44));
    rect(c, 50, 31, 1, 2, SKS); rect(c, 49, 34, 1, 1, SKS); rect(c, 51, 34, 1, 1, SKS);
    rect(c, 47, 38, 7, 1, C(0xe07a90)); rect(c, 48, 39, 5, 1, C(0xc8607a)); rect(c, 46, 37, 1, 1, C(0xe07a90)); rect(c, 54, 37, 1, 1, C(0xe07a90));
    for (int px : {37, 63}) { ell(c, px, 37, 1, 1, C(0xefe8d8)); rect(c, px, 36, 1, 1, C(0xffffff)); } // pearls
    const Pts fringe = {{50, 13}, {38, 17}, {35, 26}, {35, 44}, {37, 44}, {38, 30}, {42, 21}, {50, 16}};
    poly(c, fringe, HA); poly(c, mirror(fringe), HA); rect(c, 50, 13, 1, 4, HD); line(c, 44, 16, 39, 24, HL); line(c, 56, 16, 61, 24, HL);
    const Pts front = {{35, 44}, {38, 44}, {40, 70}, {37, 82}, {33, 80}, {32, 60}};
    poly(c, front, HA); poly(c, mirror(front), HA); line(c, 36, 50, 35, 78, HS); line(c, 64, 50, 65, 78, HS); line(c, 38, 48, 39, 68, HL);
    poly(c, {{76, 36}, {96, 36}, {86, 48}}, C(0xdff3ff)); poly(c, {{78, 38}, {94, 38}, {86, 46}}, C(0xff6a8a));
    rect(c, 78, 38, 17, 1, C(0xffb0c0)); rect(c, 76, 36, 21, 1, C(0xffffff)); rect(c, 86, 48, 1, 8, C(0xdff3ff)); rect(c, 83, 56, 7, 1, C(0xdff3ff));
    ell(c, 85, 55, 3, 3, SK);
    ell(c, 96, 35, 2, 2, C(0x8fd14f)); rect(c, 96, 35, 1, 1, C(0xe9ffd0));
    line(c, 80, 40, 76, 28, C(0xc8a96a)); poly(c, {{69, 28}, {82, 23}, {81, 30}}, C(0xffd23f)); line(c, 70, 28, 81, 25, C(0xff5f3a));
    return c;
}

const Canvas &kellyFigure() {
    static const Canvas fig = makeKellyFigure();
    return fig;
}

void logo(Canvas &c, int x, int y, int k) {
    const uint32_t shadow[5] = {C(0x1a0a14), C(0x1a0a14), C(0x1a0a14), C(0x1a0a14), C(0x1a0a14)};
    const uint32_t edge[5] = {C(0x2a0a12), C(0x2a0a12), C(0x2a0a12), C(0x2a0a12), C(0x2a0a12)};
    const uint32_t fire[5] = {C(0xfff2a0), C(0xffd23f), C(0xffb52a), C(0xff8a2a), C(0xe8551f)};
    const int sh = std::max(2, k / 2);
    txtScaled(c, "KELLINGS", x + sh, y + sh, k, shadow);
    for (auto [dx, dy] : {std::pair{-1, 0}, {1, 0}, {0, -1}, {0, 1}}) txtScaled(c, "KELLINGS", x + dx, y + dy, k, edge);
    txtScaled(c, "KELLINGS", x, y, k, fire);
}

void sparkle(Canvas &c, int x, int y, int t) {
    if ((t >> 2) % 4 == 0) { rect(c, x, y - 2, 1, 5, C(0xffffff)); rect(c, x - 2, y, 5, 1, C(0xffffff)); }
    else if ((t >> 2) % 4 == 1) rect(c, x, y, 1, 1, C(0xffffff));
}

// The outback-sunset loading screen, 320x200.
void titleArt(Canvas &c, int t) {
    const uint32_t sky[6] = {C(0x2b2a6b), C(0x59357a), C(0xa8466b), C(0xe0694a), C(0xf79a46), C(0xfbc867)};
    for (int i = 0; i < 6; ++i) rect(c, 0, i * 25, 320, 25, sky[i]);
    ell(c, 232, 112, 30, 30, C(0xffd23f)); ell(c, 232, 112, 22, 22, C(0xfff2a0));
    const int ys[5] = {120, 127, 133, 138, 142};
    for (int i = 0; i < 5; ++i) rect(c, 200, ys[i], 64, i < 2 ? 1 : 2, i < 2 ? C(0xf79a46) : C(0xfbc867));
    mesa(c, 10, 70, 124, 150, C(0x6a2a3a)); mesa(c, 150, 140, 132, 150, C(0x7a3438));
    rect(c, 0, 150, 320, 50, C(0xb5481f)); rect(c, 0, 150, 320, 2, C(0xe0913a));
    for (int x = 0; x < 320; x += 3)
        for (int y = 155 + (x % 4); y < 200; y += 5) rect(c, x, y, 1, 1, C(0x8a3215));
    gum(c, 24, 152, 2.2); windmill(c, t, 296, 152);
    c.blit(kellyFigure(), 182, 38);
    sparkle(c, 276, 74, t);
    if (t % 40 < 20) rect(c, 270, 79, 1, 1, C(0xffd0dc));
    logo(c, 12, 14, 4);
    txt(c, "SAVE ALL THE KELLYS!", 14, 42, C(0xfff2d8));
    for (int i = 0; i < 5; ++i) {
        auto [m, d] = pingPong(t * .5 + i * 31, 140);
        kelly(c, 14 + m, 166, {Pose::Walk, kCycle[((t >> 2) + i) % 4], d});
    }
    const double p = (t % 160) / 150.0;
    txt(c, kLoading[(t / 160) % 5], 14, 172, C(0xfff2d8));
    rect(c, 13, 180, 152, 9, C(0x2a0a12)); rect(c, 14, 181, 150, 7, C(0x5a1a12));
    for (int i = 0; i < std::min(15, int(p * 15) + 1); ++i) rect(c, 15 + i * 10, 182, 9, 5, i % 2 ? C(0xffd23f) : C(0xffb52a));
}

} // namespace

Game::Game() : m_medals(levelInfo().size(), 0) {}

void Game::start() {
    if (!loadProgress) return;
    std::istringstream in(loadProgress());
    std::string item;
    for (size_t i = 0; i < m_medals.size() && std::getline(in, item, ','); ++i) m_medals[i] = std::clamp(std::atoi(item.c_str()), 0, 3);
}

void Game::persist() {
    if (!saveProgress) return;
    std::string s;
    for (size_t i = 0; i < m_medals.size(); ++i) s += (i ? "," : "") + std::to_string(m_medals[i]);
    saveProgress(s);
}

// --------------------------------------------------------------------------------------------- level lifecycle
std::unique_ptr<World> Game::makeWorld(int i) const {
    const LevelInfo &L = levelInfo()[size_t(i)];
    auto def = std::make_shared<LevelDef>(*levelDef(i));
    def->total = L.out;
    def->rate = rateTicks(L.rate);
    def->script.clear();
    def->vw = SW;
    def->autoCam = false;
    def->loop = false;
    def->maxT = 1 << 30;
    return std::make_unique<World>(def);
}

void Game::brief(int i) {
    m_level = i;
    m_world = makeWorld(i);
    m_screen = Screen::Brief;
}

void Game::startLevel() {
    const LevelInfo &L = levelInfo()[size_t(m_level)];
    m_world = makeWorld(m_level);
    m_world->cam = std::clamp(double(m_world->def().hatchX - SW / 2), 0.0, double(m_world->W - SW));
    m_run = Run{};
    m_run.level = m_level;
    m_run.left = L.skills;
    m_run.sel = -1;
    for (int s = 0; s < kSkillCount; ++s)
        if (L.skills[s] > 0) { m_run.sel = s; break; }
    m_run.rate = L.rate;
    m_run.time = L.seconds * 1000.0 / TickMs;
    m_world->onSave = [this] { play(Sfx::Cheers); };
    m_world->onPop = [this] { play(Sfx::Pop); };
    m_world->onLost = [this] { play(Sfx::Splash); };
    m_screen = Screen::Play;
    play(Sfx::Hatch);
}

void Game::playLevel(int i) {
    brief(i);
    startLevel();
}

void Game::endLevel() {
    const LevelInfo &L = levelInfo()[size_t(m_level)];
    const int s = m_world->saved;
    const bool pass = s >= L.save;
    const int medal = !pass ? 0 : s >= L.out ? 3 : s >= std::min(L.out, L.save + (L.out + 9) / 10) ? 2 : 1;
    if (medal > m_medals[size_t(m_level)]) { m_medals[size_t(m_level)] = medal; persist(); }
    m_result = {s, jsround(100.0 * s / L.out), jsround(100.0 * L.save / L.out), medal, pass};
    m_screen = Screen::Result;
    play(pass ? Sfx::Win : Sfx::Lose);
}

// ------------------------------------------------------------------------------------------- picking and skills
bool Game::canAssign(const Kelly &k, Act a) const {
    if (k.st == St::Exit || k.st == St::Splash || k.st == St::Dizzy || k.st == St::Gone || k.st == St::Sit) return false;
    if (a == Act::Climb) return !k.climber;
    if (a == Act::Glide) return !k.glider;
    if (a == Act::Pop) return k.st != St::Pop;
    const bool ground = k.st == St::Walk || k.st == St::Build || k.st == St::Bash || k.st == St::Mine || k.st == St::Dig;
    const St to = a == Act::Block ? St::Block : a == Act::Build ? St::Build : a == Act::Bash ? St::Bash : a == Act::Mine ? St::Mine : St::Dig;
    return ground && k.st != to;
}

Kelly *Game::hovered() {
    if (!m_world || m_ptr.y >= PF || !m_ptr.in) return nullptr;
    const double wx = m_ptr.x + m_world->cam, wy = m_ptr.y;
    const Act a = m_run.sel >= 0 ? kSkills[m_run.sel] : Act::None;
    Kelly *best = nullptr;
    double bd = 1e9;
    for (Kelly &k : m_world->ks) {
        const double dx = std::abs(k.x - wx);
        if (dx > 5 || wy < k.y - 15 || wy > k.y + 2) continue;
        const double score = dx + ((k.st == St::Block || (a != Act::None && canAssign(k, a))) ? 0 : 20);
        if (score < bd) { bd = score; best = &k; }
    }
    return best;
}

void Game::clickPlayfield() {
    Kelly *k = hovered();
    if (!k) return;
    if (k->st == St::Block) { k->st = St::Walk; play(Sfx::Oi); return; } // standing a Blocker down is free
    const int i = m_run.sel;
    if (i < 0 || m_run.left[i] <= 0) { play(Sfx::Deny); return; }
    if (m_world->assign(*k, kSkills[i])) { --m_run.left[i]; play(kSkills[i] == Act::Block ? Sfx::Oi : Sfx::Assign); }
    else play(Sfx::Deny);
}

void Game::selectSkill(int i) {
    if (m_run.left[i] > 0) { m_run.sel = i; play(Sfx::Click); }
    else play(Sfx::Deny);
}

void Game::rateStep(int up) { m_run.rate = std::clamp(m_run.rate + (up ? 1 : -1), levelInfo()[size_t(m_level)].rate, 99); }

void Game::mapJump(double x) { m_world->cam = std::clamp((x - 202) / 112 * m_world->W - SW / 2.0, 0.0, double(m_world->W - SW)); }

void Game::toolbarPress(double x, double ly) {
    if (x >= 200 && ly >= 17 && ly <= 45) { m_ptr.map = true; mapJump(x); return; }
    const int i = int(std::floor((x - 1) / 16));
    if (ly < 15 || i < 0 || i > 11) return;
    if (i < 2) { m_ptr.hold = i; m_ptr.holdT = 0; rateStep(i); return; }
    if (i < 10) { selectSkill(i - 2); return; }
    if (i == 10) { togglePause(); return; }
    if (m_run.nuke > 0) { m_world->lastDrinks(); m_run.nuke = 0; play(Sfx::Lose); } // tapped twice: Last Drinks
    else { m_run.nuke = 40; play(Sfx::Click); }
}

// ------------------------------------------------------------------------------------------------------- input
void Game::pointerDown(double x, double y, bool touch) {
    m_ptr.x = x; m_ptr.y = y; m_ptr.sx = x; m_ptr.sy = y; m_ptr.lastX = x;
    m_ptr.in = m_ptr.down = true; m_ptr.moved = m_ptr.map = false; m_ptr.touch = touch; m_ptr.hold = -1;
    if (m_screen == Screen::Play && y >= PF) toolbarPress(x, y - PF);
}

void Game::pointerMove(double x, double y, bool touch) {
    m_ptr.x = x; m_ptr.y = y; m_ptr.in = true; m_ptr.touch = touch;
    if (m_screen == Screen::Play && m_ptr.down) {
        if (m_ptr.map) mapJump(x);
        else if (m_ptr.sy < PF) {
            if (std::abs(x - m_ptr.sx) > 6) m_ptr.moved = true; // a drag scrolls the level
            if (m_ptr.moved) m_world->cam = std::clamp(m_world->cam - (x - m_ptr.lastX), 0.0, double(m_world->W - SW));
        }
    }
    m_ptr.lastX = x;
}

void Game::pointerUp(double x, double y) {
    m_ptr.down = false;
    m_ptr.hold = -1;
    if (m_screen == Screen::Play) {
        if (y < PF && !m_ptr.moved && !m_ptr.map) { m_ptr.x = x; m_ptr.y = y; clickPlayfield(); }
    } else {
        const auto hits = m_hits;
        for (const Hit &h : hits)
            if (x >= h.x && x < h.x + h.w && y >= h.y && y < h.y + h.h) { h.fn(); break; }
    }
    m_ptr.map = false;
}

void Game::pointerLeave() { m_ptr.in = false; }

void Game::keyDown(Key k) {
    m_keys[int(k)] = true;
    if (k == Key::M) { m_soundOn = !m_soundOn; return; }
    switch (m_screen) {
    case Screen::Title:
        if (k == Key::Enter || k == Key::Space) { m_screen = Screen::Select; play(Sfx::Click); }
        break;
    case Screen::Select:
        if (k == Key::Down) m_sel = (m_sel + 1) % 12;
        else if (k == Key::Up) m_sel = (m_sel + 11) % 12;
        else if (k == Key::Left || k == Key::Right) m_sel = (m_sel + 6) % 12;
        else if (k == Key::Enter || k == Key::Space) { brief(m_sel); play(Sfx::Click); }
        else if (k == Key::Escape) m_screen = Screen::Title;
        break;
    case Screen::Brief:
        if (k == Key::Enter || k == Key::Space) startLevel();
        else if (k == Key::Escape) m_screen = Screen::Select;
        break;
    case Screen::Play:
        if (k >= Key::N1 && k <= Key::N8) selectSkill(int(k) - int(Key::N1));
        else if (k == Key::P || k == Key::Space) togglePause();
        else if (k == Key::F) toggleFast();
        else if (k == Key::Plus) rateStep(1);
        else if (k == Key::Minus) rateStep(0);
        else if (k == Key::R) startLevel();
        else if (k == Key::Escape) m_screen = Screen::Select;
        break;
    case Screen::Result:
        if (k == Key::Enter) brief(m_result.pass && m_level < 11 ? m_level + 1 : m_level);
        else if (k == Key::Escape) m_screen = Screen::Select;
        break;
    }
}

void Game::keyUp(Key k) { m_keys[int(k)] = false; }

void Game::togglePause() { if (m_screen == Screen::Play) { m_run.paused = !m_run.paused; play(Sfx::Click); } }
void Game::toggleFast() { if (m_screen == Screen::Play) m_run.fast = !m_run.fast; }
void Game::restartLevel() { if (m_screen == Screen::Play || m_screen == Screen::Result) startLevel(); }
void Game::toLevels() { m_screen = Screen::Select; }

// -------------------------------------------------------------------------------------------------------- tick
void Game::tick() {
    ++m_t;
    if (m_screen != Screen::Play) return;
    if (m_ptr.hold >= 0 && m_ptr.down && ++m_ptr.holdT > 4 && m_ptr.holdT % 2 == 0) rateStep(m_ptr.hold);
    double sc = 0;
    if (m_keys[int(Key::Left)] || m_keys[int(Key::A)]) sc -= 6;
    if (m_keys[int(Key::Right)] || m_keys[int(Key::D)]) sc += 6;
    if (m_ptr.in && !m_ptr.touch && m_ptr.y < PF) { // push the mouse against an edge to scroll
        if (m_ptr.x < 8) sc -= 5;
        else if (m_ptr.x > SW - 8) sc += 5;
    }
    m_world->cam = std::clamp(m_world->cam + sc, 0.0, double(m_world->W - SW));
    if (m_run.nuke > 0) --m_run.nuke;
    if (m_run.paused) return;
    for (int s = 0; s < (m_run.fast ? 3 : 1); ++s) {
        m_world->rate = rateTicks(m_run.rate);
        m_world->step();
        m_run.time -= 1;
        if (m_world->done || m_run.time <= 0) { endLevel(); return; }
    }
}

// ----------------------------------------------------------------------------------------------------- drawing
void Game::box(int x, int y, int w, int h, const std::string &label, std::function<void()> fn, bool hot) {
    m_hits.push_back({x, y, w, h, std::move(fn)});
    const bool over = m_ptr.in && m_ptr.x >= x && m_ptr.x < x + w && m_ptr.y >= y && m_ptr.y < y + h;
    rect(screen, x, y, w, h, over || hot ? C(0x3c3c7a) : C(0x24244a));
    rect(screen, x, y, w, 1, C(0x9a9ad8));
    rect(screen, x, y + h - 1, w, 1, C(0x121230));
    txt(screen, label, x + jsround((w - int(label.size()) * 4) / 2.0) + 1, y + jsround((h - 5) / 2.0), C(0xffffff));
}

void Game::center(const std::string &s, int y, uint32_t col, bool big) {
    if (big) txt2(screen, s, jsround((SW - int(s.size()) * 8) / 2.0), y, col);
    else txt(screen, s, jsround((SW - int(s.size()) * 4) / 2.0), y, col);
}

void Game::skillButton(int x, int y, bool sel) {
    Canvas &c = screen;
    rect(c, x, y, 16, 28, C(0x34346a)); rect(c, x, y, 16, 1, C(0x9a9ad8)); rect(c, x, y, 1, 28, C(0x9a9ad8));
    rect(c, x, y + 27, 16, 1, C(0x121230)); rect(c, x + 15, y, 1, 28, C(0x121230)); rect(c, x + 2, y + 2, 12, 9, C(0x0a0a1e));
    if (sel) {
        rect(c, x - 1, y - 1, 18, 1, C(0xffffff)); rect(c, x - 1, y + 28, 18, 1, C(0xffffff));
        rect(c, x - 1, y - 1, 1, 30, C(0xffffff)); rect(c, x + 16, y - 1, 1, 30, C(0xffffff));
    }
}

void Game::skillIcon(int i, int x, int y) {
    Canvas &c = screen;
    const int bx = x + 8, by = y + 26;
    switch (i) {
    case 0: kelly(c, bx - 1, by, {Pose::Up, 1}); rect(c, x + 13, y + 13, 2, 13, C(0xb5481f)); break;
    case 1:
        kelly(c, bx, by, {Pose::Up, 0, 1, true});
        for (int dx = -5; dx <= 5; ++dx) rect(c, bx + dx, by - 15 - (std::abs(dx) < 3 ? 1 : 0), 1, 1, ((dx + 10) >> 1) % 2 ? C(0xffd23f) : C(0xff5fa2));
        break;
    case 2: kelly(c, bx - 1, by, {Pose::NoGlass}); rect(c, bx + 3, by - 10, 2, 5, pal('G')); rect(c, bx + 3, by - 12, 2, 2, pal('K')); break;
    case 3: kelly(c, bx, by, {Pose::Block}); break;
    case 4: kelly(c, bx - 2, by, {Pose::NoGlass}); crate(c, bx + 2, by - 9); break;
    case 5: kelly(c, bx - 2, by, {Pose::NoGlass}); line(c, bx + 1, by - 7, bx + 6, by - 11, C(0xd9b26a)); break;
    case 6: kelly(c, bx - 2, by, {Pose::NoGlass}); line(c, bx + 1, by - 7, bx + 5, by - 12, C(0x7a4a22)); rect(c, bx + 3, by - 13, 4, 1, C(0x9aa3a8)); break;
    case 7: kelly(c, bx - 1, by, {Pose::NoGlass}); rect(c, bx + 3, by - 9, 1, 6, C(0x7a4a22)); rect(c, bx + 2, by - 3, 3, 2, C(0x9aa3a8)); break;
    }
}

void Game::drawTitle() {
    titleArt(screen, m_t);
    rect(screen, 0, 200, SW, 30, C(0x000000));
    if ((m_t >> 3) % 2) center("CLICK OR PRESS ENTER TO PLAY", 209, kGreen);
    txt(screen, "M: SOUND", 4, 222, C(0x555555));
    m_hits.push_back({0, 0, SW, SH, [this] { m_screen = Screen::Select; play(Sfx::Click); }});
}

void Game::drawSelect() {
    Canvas &c = screen;
    c.clear(C(0x000000));
    logo(c, 96, 6, 4);
    txt(c, "WORLD 1: THE OUTBACK", 8, 40, C(0xff8a3d));
    txt(c, "WORLD 2: BRISBANE", 164, 40, C(0x5fb4ff));
    const uint32_t rateCol[4] = {C(0x7ee06a), C(0xffd23f), C(0xff8a3d), C(0xff4d6d)};
    for (int i = 0; i < 12; ++i) {
        const LevelInfo &L = levelInfo()[size_t(i)];
        const int x = i < 6 ? 6 : 162, y = 52 + (i % 6) * 20, w = 152, h = 17;
        if (m_ptr.in && m_ptr.x >= x && m_ptr.x < x + w && m_ptr.y >= y && m_ptr.y < y + h) m_sel = i;
        rect(c, x, y, w, h, i == m_sel ? C(0x2a1a3a) : C(0x0c0c18));
        if (i == m_sel) { rect(c, x, y, w, 1, C(0xffd23f)); rect(c, x, y + h - 1, w, 1, C(0xffd23f)); }
        txt(c, (i < 9 ? " " : "") + std::to_string(i + 1) + " " + L.name, x + 3, y + 3, C(0xffffff));
        txt(c, kRatings[L.rating], x + 15, y + 10, rateCol[L.rating]);
        if (const int m = m_medals[size_t(i)]) { rect(c, x + w - 12, y + 4, 8, 9, kMedalCol[m]); rect(c, x + w - 10, y + 2, 4, 2, kMedalCol[m]); }
        m_hits.push_back({x, y, w, h, [this, i] { brief(i); play(Sfx::Click); }});
    }
    const LevelInfo &L = levelInfo()[size_t(m_sel)];
    txt(c, L.place, 8, 180, C(0xbfe0ff));
    txt(c, "OUT " + std::to_string(L.out) + "   SAVE " + std::to_string(L.save) + "   TIME " + std::to_string(L.seconds / 60) + " MIN", 8, 190, C(0xa8a8a8));
    int done = 0;
    for (int m : m_medals) done += m > 0;
    txt(c, "MEDALS: " + std::to_string(done) + " OF 12", 8, 212, C(0xffd23f));
    txt(c, "ARROWS + ENTER, OR CLICK. M: SOUND", 150, 212, C(0x666666));
    box(258, 176, 56, 14, "PLAY", [this] { brief(m_sel); play(Sfx::Click); });
}

void Game::drawBrief() {
    Canvas &c = screen;
    c.clear(C(0x000000));
    const LevelInfo &L = levelInfo()[size_t(m_level)];
    rect(c, 9, 9, 302, 70, C(0x121230));
    c.blitScaled(m_world->off, 0, 0, m_world->W, m_world->H, 10, 10, 300, 68);
    center("LEVEL " + std::to_string(m_level + 1), 88, C(0xa8a8a8));
    center(L.name, 98, C(0xffd23f), true);
    center(L.place + "  -  " + kRatings[L.rating], 116, C(0xbfe0ff));
    center("NUMBER OF KELLYS " + std::to_string(L.out), 130, C(0xffffff));
    center("SAVE " + std::to_string(L.save) + " (" + std::to_string(jsround(100.0 * L.save / L.out)) + "%)", 138, C(0xffffff));
    center("POUR RATE " + std::to_string(L.rate) + "    TIME " + std::to_string(L.seconds / 60) + " MINUTES", 146, C(0xffffff));
    for (int i = 0; i < kSkillCount; ++i) {
        const int bx = 96 + i * 16;
        skillButton(bx, 158, false);
        txt(c, pad2(L.skills[size_t(i)]), bx + 4, 162, L.skills[size_t(i)] ? C(0xffffff) : C(0x666666));
        skillIcon(i, bx, 158);
    }
    box(60, 200, 90, 16, "BACK", [this] { m_screen = Screen::Select; });
    box(170, 200, 90, 16, "LET'S GO!", [this] { startLevel(); }, true);
}

void Game::drawResult() {
    Canvas &c = screen;
    c.clear(C(0x000000));
    const Result &r = m_result;
    center("ALL KELLYS ACCOUNTED FOR.", 30, C(0xffffff));
    center("YOU SAVED " + std::to_string(r.pct) + "%", 50, kGreen, true);
    center("YOU NEEDED " + std::to_string(r.need) + "%", 70, C(0xbfe0ff), true);
    const char *line = r.medal == 3 ? "MAGNUM! EVERY KELLY'S HOME." : r.medal == 2 ? "TOO EASY! THAT EARNS A BOTTLE."
                     : r.medal == 1 ? "BEAUTY. THAT'S A CASK." : "STREWTH. HAVE ANOTHER CRACK.";
    center(line, 96, r.pass ? C(0xffd23f) : C(0xff8a3d));
    if (r.medal) {
        rect(c, 152, 112, 16, 18, kMedalCol[r.medal]);
        rect(c, 156, 108, 8, 4, kMedalCol[r.medal]);
        center(kMedals[r.medal], 134, kMedalCol[r.medal]);
    }
    kelly(c, 60 + (m_t % 60 < 30 ? 0 : 1), 150, {r.pass ? Pose::Up : Pose::NoGlass});
    kelly(c, 260, 150, {r.pass ? Pose::Up : Pose::NoGlass, 0, -1});
    box(20, 180, 84, 16, "LEVELS", [this] { m_screen = Screen::Select; });
    box(118, 180, 84, 16, "RETRY", [this] { brief(m_level); });
    if (r.pass && m_level < 11) box(216, 180, 84, 16, "NEXT LEVEL", [this] { brief(m_level + 1); }, true);
}

void Game::drawPlay() {
    Canvas &c = screen;
    World &w = *m_world;
    rect(c, 0, 0, SW, PF, C(0x000000));
    w.draw(c);
    const Kelly *k = hovered();
    if (m_run.paused) center("SMOKO", 70, C(0xffd23f), true);
    if (m_run.nuke > 0 && (m_t >> 2) % 2) center("TAP AGAIN FOR LAST DRINKS", 60, C(0xff8a3d));
    if (m_run.fast) txt(c, "HOON X3", 4, 4, C(0xffd23f));

    c.oy = PF; // the toolbar, laid out like the original's
    rect(c, 0, 0, SW, 50, C(0x000000));
    const LevelInfo &L = levelInfo()[size_t(m_level)];
    const int pct = jsround(100.0 * w.saved / L.out), secs = std::max(0, int(std::ceil(m_run.time * TickMs / 1000)));
    if (k) txt2(c, jobName(k->st), 2, 2, kGreen);
    txt2(c, "OUT " + std::to_string(w.ks.size()), 118, 2, kGreen);
    txt2(c, "IN " + std::to_string(pct) + "%", 178, 2, kGreen);
    txt2(c, "TIME " + std::to_string(secs / 60) + "-" + pad2(secs % 60), 236, 2, kGreen);
    for (int i = 0; i < 12; ++i) {
        const int x = 1 + i * 16, y = 17;
        skillButton(x, y, i == m_run.sel + 2 || (i == 10 && m_run.paused) || (i == 11 && m_run.nuke > 0));
        if (i == 0) txt(c, pad2(L.rate), x + 4, y + 4, C(0xffffff));
        else if (i == 1) txt(c, pad2(m_run.rate), x + 4, y + 4, C(0xffffff));
        else if (i < 10) txt(c, pad2(m_run.left[size_t(i - 2)]), x + 4, y + 4, m_run.left[size_t(i - 2)] ? C(0xffffff) : C(0x666666));
        if (i == 0) rect(c, x + 4, y + 18, 8, 2, kGreen);
        if (i == 1) { rect(c, x + 4, y + 18, 8, 2, kGreen); rect(c, x + 7, y + 15, 2, 8, kGreen); }
        if (i >= 2 && i < 10) skillIcon(i - 2, x, y);
        if (i == 10) { // Smoko: a pair of Crocs
            for (int dx : {3, 9}) {
                rect(c, x + dx, y + 6, 4, 9, C(0xff5fa2));
                rect(c, x + dx + 1, y + 8, 1, 1, C(0xd63f80)); rect(c, x + dx + 2, y + 10, 1, 1, C(0xd63f80));
                rect(c, x + dx + 1, y + 12, 1, 1, C(0xd63f80)); rect(c, x + dx, y + 14, 4, 1, C(0xd63f80));
            }
            rect(c, x + 3, y + 19, 10, 1, C(0x9a9ad8));
            txt(c, "II", x + 5, y + 21, C(0xffffff));
        }
        if (i == 11) { // Last Drinks: a cocktail
            rect(c, x + 5, y + 6, 6, 5, C(0xe8f6ff)); rect(c, x + 6, y + 8, 4, 3, C(0xff6a8a));
            rect(c, x + 7, y + 11, 2, 5, C(0xe8f6ff)); rect(c, x + 5, y + 16, 6, 1, C(0xe8f6ff));
            for (int q = 0; q < 3; ++q) rect(c, x + 4 + q * 3, y + 20 + ((m_t >> 2) + q) % 3, 1, 1, C(0xffd23f));
        }
    }
    const int mx = 202, my = 19, mw = 112, mh = 24;
    rect(c, mx - 2, my - 2, mw + 4, mh + 4, C(0x121230));
    c.blitScaled(w.off, 0, 0, w.W, w.H, mx, my, mw, mh);
    for (const Kelly &q : w.ks) rect(c, mx + q.x * mw / w.W, my + double(q.y) * mh / w.H - 1, 1, 1, C(0xffd23f));
    const int vx = int(mx + w.cam * mw / w.W), vwid = jsround(double(SW) * mw / w.W);
    rect(c, vx, my - 1, vwid, 1, C(0x3cff3c)); rect(c, vx, my + mh, vwid, 1, C(0x3cff3c));
    rect(c, vx, my - 1, 1, mh + 2, C(0x3cff3c)); rect(c, vx + vwid - 1, my - 1, 1, mh + 2, C(0x3cff3c));
    for (int q = 0; q < 4; ++q) {
        rect(c, 198 - q, my + 12 - q, 1, q * 2 + 1, C(0xe23b3b));
        rect(c, 316 + q, my + 12 - q, 1, q * 2 + 1, C(0xe23b3b));
    }
    c.oy = 0;
}

void Game::drawCursor() {
    if (!m_ptr.in || m_ptr.touch) return;
    const int x = jsround(m_ptr.x), y = jsround(m_ptr.y);
    const uint32_t W = C(0xffffff);
    if (m_screen == Screen::Play && y < PF && hovered()) {
        for (auto [dx, dy, w, h] : {std::tuple{-8, -8, 4, 1}, {-8, -8, 1, 4}, {5, -8, 4, 1}, {8, -8, 1, 4},
                                    {-8, 8, 4, 1}, {-8, 5, 1, 4}, {5, 8, 4, 1}, {8, 5, 1, 4}})
            rect(screen, x + dx, y + dy, w, h, W);
    } else {
        rect(screen, x - 5, y, 4, 1, W); rect(screen, x + 2, y, 4, 1, W);
        rect(screen, x, y - 5, 1, 4, W); rect(screen, x, y + 2, 1, 4, W);
    }
}

void Game::render() {
    m_hits.clear();
    switch (m_screen) {
    case Screen::Title: drawTitle(); break;
    case Screen::Select: drawSelect(); break;
    case Screen::Brief: drawBrief(); break;
    case Screen::Play: drawPlay(); break;
    case Screen::Result: drawResult(); break;
    }
    drawCursor();
}

} // namespace kl
