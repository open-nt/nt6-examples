// MIT License - see LICENSE
#include "levels.h"

#include "gfx.h"

namespace kl {

const Act kSkills[kSkillCount] = {Act::Climb, Act::Glide, Act::Pop, Act::Block, Act::Build, Act::Bash, Act::Mine, Act::Dig};
const char *const kSkillNames[kSkillCount] = {"CROC GRIP", "BROLLY GLIDE", "BUBBLY POP", "OI! STOP",
                                              "CRATE STACKER", "BAT BASHER", "OPAL MINER", "FOSSICKER"};
const char *const kRatings[4] = {"EASY AS", "BIT TRICKY", "STREWTH", "MAD AS A CUT SNAKE"};

int rateTicks(int r) { return jsround(4 + (99 - r) * 0.6); }

namespace {

// ---------------------------------------------------------------------------------------------------------------
// The planner. Segments:
//   run len          flat passage                 sky len        passage open to the sky
//   up rise,len      small step up (<= 6)         drop d,len     ledge down to a lower passage (keep <= 56)
//   glide d,len      big drop: Brolly Glide       wall th,len    wall across the passage: Bat Basher
//   dig len          floor over a passage: Fossicker
//   mine len         dead end over a passage below and ahead: Opal Miner
//   pit w,len        bottomless gap: a Blocker holds the mob while a Crate Stacker bridges it
//   climb h,len      tall step up: Croc Grip      surf mat       resurfaces the floor just made
//   exit len         the last passage, with the cellar door
// ---------------------------------------------------------------------------------------------------------------
struct Seg {
    explicit Seg(std::string type, int aa = 0, int bb = 0) : t(std::move(type)), a(aa), b(bb) {}
    std::string t;
    int a = 0, b = 0;
    std::string mark;
    int mat = 0;      // wall material, or the surface of surf
    bool sky = false; // exit open to the sky
};

struct Spec {
    int H = 180, f0 = 60, hg = 40, mat = Rock;
    Act flags = Act::None; // a skill every Kelly gets at the start of the demo
    bool chan = false;     // a river channel along the bottom
    std::vector<Seg> segs;
};

using Op = std::function<void(World &)>;

std::shared_ptr<LevelDef> plan(const Spec &sp) {
    auto d = std::make_shared<LevelDef>();
    auto ops = std::make_shared<std::vector<Op>>();
    const int H = sp.H, hg = sp.hg;
    int x = 16, f = sp.f0, la = 16, lb = 16;
    auto room = [&](int a, int b, int c, int fl) {
        ops->push_back([=](World &w) { w.room(a, b, c, fl); });
        la = a;
        lb = b;
    };
    const int mat = sp.mat;
    ops->push_back([=](World &w) { w.fillAll(mat); });
    d->hatchX = x + 34;
    d->hatchY = std::max(6, f - hg + 10);
    if (sp.flags != Act::None) d->script.push_back({x, x + 120, 0, H, 0, sp.flags, 999});
    for (const Seg &s : sp.segs) {
        if (!s.mark.empty()) d->mk[s.mark] = {x, f};
        const int a = s.a, b = s.b;
        if (s.t == "run") { room(x - 12, x + a, f - hg, f); x += a; }
        else if (s.t == "sky") { room(x - 12, x + a, -60, f); x += a; }
        else if (s.t == "up") { room(x - 12, x + b, f - a - hg, f - a); f -= a; x += b; }
        else if (s.t == "drop" || s.t == "glide") { room(x - 14, x + b, f - hg, f + a); f += a; x += b; }
        else if (s.t == "wall") {
            const int th = a, wm = s.mat, xx = x, ff = f;
            if (wm) ops->push_back([=](World &w) { w.box(xx, ff - hg - 4, th, hg + 4, wm); });
            d->script.push_back({x - 6, x - 2, f - 8, f + 4, 1, Act::Bash});
            room(x + th, x + th + b, f - hg, f);
            x += th + b;
        } else if (s.t == "dig") {
            d->script.push_back({x - 32, x - 24, f - 8, f + 4, 0, Act::Dig});
            room(x - 56, x + a, f + 12, f + 48);
            f += 48; x += a;
        } else if (s.t == "mine") {
            d->script.push_back({x - 36, x - 32, f - 8, f + 4, 1, Act::Mine});
            room(x - 24, x + a, f + 20, f + 54);
            f += 54; x += a;
        } else if (s.t == "pit") {
            const int w0 = a, xx = x, ff = f;
            room(x - 34, x + w0 + 12, f - 56, f);
            Trigger blk{x - 64, x - 58, f - 8, f + 4, 1, Act::Block, 1, 1};
            blk.untilBuild = true;
            d->script.push_back(blk);
            d->script.push_back({x - 10, x - 6, f - 8, f + 4, 1, Act::Build});
            ops->push_back([=](World &w) { w.cut(xx, ff, w0, H - ff); });
            room(x + w0 - 2, x + w0 + b, f - 56, f);
            ops->push_back([=](World &w) { w.box(xx + w0, ff - 10, 6, 10, mat); }); // a lip, so nobody walks back in
            x += w0 + b;
        } else if (s.t == "climb") {
            room(x - 24, x, f - a - 36, f);
            room(x + 1, x + b, f - a - hg, f - a);
            f -= a; x += b + 1;
        } else if (s.t == "surf") {
            const int p = la, q = lb, ff = f, sm = s.mat;
            ops->push_back([=](World &w) { w.box(p, ff, q - p, 6, sm); });
        } else if (s.t == "exit") {
            room(x - 12, x + a, s.sky ? -60 : f - hg, f);
            d->exitX = x + a - 34;
            d->exitY = f;
            x += a;
        }
    }
    if (sp.chan) { const int xx = x; ops->push_back([=](World &w) { w.cut(16, H - 40, xx, 40); }); }
    d->W = x + 16;
    d->H = H;
    d->terrain = [ops](World &w) { for (auto &o : *ops) o(w); };
    return d;
}

Seg run(int n, std::string m = {}) { Seg s{"run", n}; s.mark = std::move(m); return s; }
Seg sky(int n, std::string m = {}) { Seg s{"sky", n}; s.mark = std::move(m); return s; }
Seg drop(int d, int n, std::string m = {}) { Seg s{"drop", d, n}; s.mark = std::move(m); return s; }
Seg glide(int d, int n) { return Seg{"glide", d, n}; }
Seg wall(int th, int n, int mat = 0) { Seg s{"wall", th, n}; s.mat = mat; return s; }
Seg dig(int n, std::string m = {}) { Seg s{"dig", n}; s.mark = std::move(m); return s; }
Seg mine(int n) { return Seg{"mine", n}; }
Seg pit(int w, int n, std::string m = {}) { Seg s{"pit", w, n}; s.mark = std::move(m); return s; }
Seg climb(int h, int n) { return Seg{"climb", h, n}; }
Seg surf(int mat) { Seg s{"surf"}; s.mat = mat; return s; }
Seg exitSeg(int n, bool open = false, std::string m = {}) { Seg s{"exit", n}; s.sky = open; s.mark = std::move(m); return s; }

void bottle(Canvas &c, int t, int x, int y) {
    if ((t >> 3) % 2) rect(c, x + 2, y - 8, 1, 1, C(0xffffff));
    rect(c, x, y - 6, 2, 6, pal('G'));
    rect(c, x, y - 8, 2, 2, pal('K'));
}

std::vector<std::shared_ptr<const LevelDef>> buildAll() {
    std::vector<std::shared_ptr<const LevelDef>> out;

    { // 1 G'day, Kelly
        auto d = plan({180, 50, 40, Rock, Act::None, false, {run(160), dig(160, "v"), run(80), dig(140), exitSeg(150)}});
        d->seed = 1; d->water = 168;
        d->front = [](Canvas &c, int t, World &w) { auto v = w.def().mk.at("v"); bottle(c, t, v.first + 60, v.second + 48); };
        out.push_back(d);
    }
    { // 2 Crocs on Hot Rock
        auto d = plan({180, 90, 40, Rock, Act::ClimbGlide, false,
                       {run(110), climb(40, 90), glide(90, 170), run(60), climb(30, 100), run(40), exitSeg(150)}});
        d->seed = 2; d->water = 168;
        out.push_back(d);
    }
    { // 3 Opal Fever
        auto d = plan({180, 40, 40, Rock, Act::None, false, {run(150), mine(170), run(80), dig(140), exitSeg(150)}});
        d->seed = 3; d->water = 168;
        d->front = [](Canvas &c, int t, World &w) {
            const uint32_t cols[4] = {C(0x5ff2e6), C(0xff6ad5), C(0x7ee06a), C(0xffd23f)};
            for (int i = 0; i < 22; ++i) {
                const int x = (i * 97) % w.W, y = 20 + (i * 53) % 140;
                if (w.g(x, y)) rect(c, x, y, 1, 1, cols[(i + (t >> 3)) % 4]);
            }
        };
        out.push_back(d);
    }
    { // 4 Road Train Rumble
        auto d = plan({180, 50, 40, Rock, Act::None, false,
                       {run(100), drop(40, 150, "r"), surf(Road), pit(30, 150), surf(Road), pit(30, 150), surf(Road),
                        exitSeg(130), surf(Road)}});
        d->seed = 4; d->water = 168; d->style = "roadhouse";
        d->back = [](Canvas &c, int t, World &w) {
            auto r = w.def().mk.at("r");
            const int a = r.first, L = w.W - a;
            const double p = std::fmod(t * 2.2, L + 400), x = a + L - p;
            const int y = r.second + 33;
            rect(c, x, y, 7, 7, C(0xc22b3a));
            rect(c, x + 1, y + 1, 2, 2, C(0x97c8f2));
            for (int i = 1; i < 5; ++i) rect(c, x + i * 11, y + 1, 10, 6, C(0xc7cdd1));
            for (int i = 0; i < 11; ++i) rect(c, x + i * 5 + 1, y + 7, 2, 1, C(0x111111));
        };
        out.push_back(d);
    }
    { // 5 Billabong Bother
        auto d = plan({180, 56, 40, Rock, Act::None, false,
                       {run(130), pit(34, 140, "cr"), wall(14, 140, Sand), drop(40, 160), pit(30, 130), exitSeg(130)}});
        d->seed = 5; d->water = 166; d->wcol = C(0x2a5a52);
        d->front = [](Canvas &c, int t, World &w) {
            const double x = w.def().mk.at("cr").first + 10 + std::sin(t / 14.0) * 6;
            rect(c, x, 166, 12, 2, C(0x3b5a2a));
            rect(c, x + 1, 165, 2, 1, C(0x3b5a2a));
            rect(c, x + 8, 165, 2, 1, C(0x3b5a2a));
            rect(c, x + 1, 165, 1, 1, C(0xffd23f));
            rect(c, x + 8, 165, 1, 1, C(0xffd23f));
        };
        out.push_back(d);
    }
    { // 6 Nullarbor Nothin' (open air)
        auto d = std::make_shared<LevelDef>();
        d->seed = 6; d->bg = "outdusk"; d->W = 800; d->H = 180; d->hatchX = 30; d->hatchY = 10; d->exitX = 770; d->exitY = 110;
        d->style = "roadhouse"; d->water = 168; d->glideEvery = 1; d->stal = false;
        d->terrain = [](World &w) {
            w.isl(0, 40, 120, 24, Rock); w.isl(100, 68, 130, 22, Rock); w.box(190, 50, 6, 20, Iron);
            w.isl(210, 96, 130, 22, Rock); w.isl(320, 124, 120, 22, Rock); w.box(400, 106, 6, 20, Iron);
            w.isl(420, 150, 200, 18, Rock); w.box(596, 110, 6, 40, Iron); w.slab(600, 110, 30, 14, Rock);
            w.isl(610, 110, 190, 20, Rock); w.isl(330, 30, 90, 14, Rock); w.isl(520, 50, 70, 14, Rock);
        };
        d->script = {{20, 110, 30, 50, 0, Act::Climb, 10}};
        d->over = [](Canvas &c, int t, World &w) {
            for (int i = 0; i < 10; ++i)
                c.blend(int(std::fmod(t * 3.0 + i * 97, w.W + 40) - 20), 20 + (i * 22) % 140, 10, 1, C(0xffffff), .55);
        };
        out.push_back(d);
    }
    { // 7 Story Bridge Shuffle (open air)
        auto d = std::make_shared<LevelDef>();
        d->seed = 7; d->bg = "bne"; d->W = 800; d->H = 180; d->hatchX = 40; d->hatchY = 10; d->exitX = 770; d->exitY = 130;
        d->style = "bar"; d->water = 160; d->stal = false;
        d->terrain = [](World &w) {
            w.box(20, 60, 400, 4, Iron); w.box(450, 60, 250, 4, Iron); w.box(452, 52, 4, 8, Iron); w.box(20, 52, 4, 8, Iron);
            w.box(180, 64, 8, 96, Concrete); w.box(350, 64, 8, 96, Concrete); w.box(520, 64, 8, 96, Concrete);
            w.isl(0, 130, 80, 30, Earth); w.isl(690, 130, 110, 30, Earth);
        };
        Trigger blk{340, 346, 55, 66, 1, Act::Block, 1, 1};
        blk.untilBuild = true;
        d->script = {{50, 90, 55, 66, 0, Act::Glide, 10}, blk, {406, 412, 55, 66, 1, Act::Build}};
        d->back = [](Canvas &c, int, World &) {
            const uint32_t col = C(0x6f7f8a);
            const int ch[7][2] = {{20, 58}, {184, 16}, {268, 44}, {354, 16}, {438, 44}, {524, 16}, {700, 58}};
            for (int i = 0; i < 6; ++i) {
                line(c, ch[i][0], ch[i][1], ch[i + 1][0], ch[i + 1][1], col);
                line(c, ch[i][0], ch[i][1] + 1, ch[i + 1][0], ch[i + 1][1] + 1, col);
            }
            for (int x = 26; x < 698; x += 12) {
                if (x > 418 && x < 452) continue;
                double top = 58;
                for (int i = 0; i < 6; ++i)
                    if (x >= ch[i][0] && x <= ch[i + 1][0])
                        top = ch[i][1] + double(ch[i + 1][1] - ch[i][1]) * (x - ch[i][0]) / (ch[i + 1][0] - ch[i][0]);
                line(c, x, 59, x, top, col);
                line(c, x, 59, x + 6, top + 3, col);
            }
        };
        d->front = [](Canvas &c, int t, World &) { // a CityCat
            const double x = std::fmod(t * .7, 900) - 60;
            rect(c, x, 158, 24, 2, C(0xf2f2f2));
            rect(c, x, 159, 24, 1, C(0x2a5bd7));
            rect(c, x + 5, 155, 14, 3, C(0xf2f2f2));
        };
        out.push_back(d);
    }
    { // 8 Swooping Season
        auto d = plan({180, 44, 40, Earth, Act::None, false, {sky(220, "s"), dig(160), run(90), drop(40, 150), exitSeg(150)}});
        d->seed = 8; d->skyTo = 44; d->glow = true; d->style = "bar";
        d->front = [](Canvas &c, int t, World &w) {
            const int a = w.def().mk.at("s").first;
            for (int x : {a + 60, a + 130, a + 190}) jacaranda(c, x, 45);
            for (int i = 0; i < 6; ++i) rect(c, a + std::fmod(i * 41 + t * .3, 200), std::fmod(i * 13 + t * .4, 42), 1, 1, C(0xb48ae6));
        };
        d->over = [](Canvas &c, int t, World &w) { // magpies
            const int a = w.def().mk.at("s").first;
            for (int o : {0, 90}) {
                const double x = a + std::fmod(t * 1.6 + o * 3, 260) - 30, y = 20 + std::sin((t + o) / 8.0) * 12;
                rect(c, x, y, 5, 2, C(0x111111));
                rect(c, x + 1, y, 2, 1, C(0xffffff));
                rect(c, x + 5, y, 1, 1, C(0xbbbbbb));
                rect(c, x + 1, y + ((t >> 2) % 2 ? -1 : 2), 3, 1, C(0x111111));
            }
        };
        out.push_back(d);
    }
    { // 9 Bin Chicken Boulevard
        auto d = plan({180, 50, 40, Brick, Act::None, false,
                       {run(120), surf(Concrete), wall(12, 120), surf(Concrete), drop(46, 130, "i"), surf(Concrete),
                        wall(12, 120), surf(Concrete), pit(30, 120), surf(Concrete), exitSeg(120), surf(Concrete)}});
        d->seed = 9; d->style = "bar"; d->stal = false;
        d->front = [](Canvas &c, int t, World &w) { // an ibis
            auto i = w.def().mk.at("i");
            auto [m, dd] = pingPong(t * .3, 70);
            const double x = i.first + 30 + m;
            const int iy = i.second;
            rect(c, x, iy - 5, 6, 4, C(0xf2f2f2));
            rect(c, x + (dd > 0 ? 5 : -1), iy - 8, 2, 3, C(0x111111));
            line(c, x + (dd > 0 ? 7 : -2), iy - 7, x + (dd > 0 ? 9 : -4), iy - 5, C(0x111111));
        };
        out.push_back(d);
    }
    { // 10 CityCat Crossing
        auto d = plan({180, 50, 40, Earth, Act::None, true,
                       {run(100), surf(Timber), drop(40, 130), pit(34, 140), run(60), pit(34, 140), exitSeg(130)}});
        d->seed = 10; d->glow = true; d->style = "bar"; d->water = 168;
        d->front = [](Canvas &c, int t, World &w) {
            const double x = std::fmod(t * .5, w.W + 60) - 40;
            rect(c, x, 166, 24, 2, C(0xf2f2f2));
            rect(c, x, 167, 24, 1, C(0x2a5bd7));
            rect(c, x + 5, 163, 14, 3, C(0xf2f2f2));
            for (int i = 0; i < 4; ++i) rect(c, x + 6 + i * 3, 164, 2, 1, C(0x2a3a4a));
        };
        out.push_back(d);
    }
    { // 11 Wet Season
        auto d = plan({180, 50, 40, Drain, Act::Climb, false,
                       {run(110), drop(50, 130), climb(40, 120), drop(50, 140), climb(46, 110), exitSeg(140, true, "x")}});
        d->seed = 11; d->skyTo = 70; d->style = "house"; d->stal = false;
        d->waterFn = [](int t) { return jsround(128 + std::sin(t / 45.0) * 14); };
        d->over = [](Canvas &c, int t, World &w) { // rain over the Queenslander, and lightning
            const int a = w.def().mk.at("x").first;
            for (int i = 0; i < 24; ++i) {
                const int x = a + (i * 37 + t * 2) % 150, y = (i * 23 + t * 5) % 60;
                line(c, x, y, x - 1, y + 3, C(0x8fb0d0));
            }
            if (t % 90 < 3) c.blend(a, 0, 150, 60, C(0xffffff), .3);
        };
        out.push_back(d);
    }
    { // 12 Sunset at Mt Coot-tha (open air)
        auto d = std::make_shared<LevelDef>();
        d->seed = 12; d->bg = "bnedusk"; d->W = 800; d->H = 180; d->hatchX = 30; d->hatchY = 10; d->exitX = 760; d->exitY = 40;
        d->style = "lookout"; d->stal = false;
        d->terrain = [](World &w) {
            w.isl(10, 44, 110, 22, Earth); w.slab(10, 26, 8, 20, Earth); w.isl(90, 96, 140, 24, Earth); w.slab(90, 80, 8, 18, Earth);
            w.hill(200, 800, {{200, 98}, {300, 80}, {340, 80}, {420, 64}, {470, 64}, {560, 50}, {620, 50}, {700, 40}, {800, 40}}, 172, Earth);
            w.slab(322, 52, 12, 29, Rock); w.slab(442, 36, 12, 29, Rock); w.slab(592, 22, 12, 29, Rock);
        };
        d->script = {{314, 318, 70, 90, 1, Act::Bash}, {434, 438, 54, 74, 1, Act::Bash}, {584, 588, 40, 60, 1, Act::Bash}};
        d->back = [](Canvas &c, int t, World &) { // the TV towers
            for (auto [x, y] : {std::pair{690, 44}, std::pair{708, 42}}) {
                line(c, x - 3, y, x, y - 24, C(0x9a9a9a));
                line(c, x + 3, y, x, y - 24, C(0x9a9a9a));
                if ((t >> 3) % 2) rect(c, x, y - 25, 1, 1, C(0xff3b3b));
            }
        };
        d->front = [](Canvas &c, int, World &) { gum(c, 150, 97); gum(c, 250, 89, .9); gum(c, 500, 60, .9); };
        out.push_back(d);
    }
    return out;
}

} // namespace

const std::vector<LevelInfo> &levelInfo() {
    //                                                             out save rate secs   climb glide pop block build bash mine dig
    static const std::vector<LevelInfo> info = {
        {1, "G'DAY, KELLY", "SANDSTONE CAVE", 0, 10, 5, 50, 240, {0, 0, 0, 0, 0, 0, 0, 3}},
        {1, "CROCS ON HOT ROCK", "GORGE CAVERN", 0, 20, 12, 50, 300, {20, 20, 0, 0, 0, 0, 0, 2}},
        {1, "OPAL FEVER", "COOBER PEDY MINE", 1, 30, 20, 50, 300, {0, 0, 0, 2, 0, 0, 3, 3}},
        {1, "ROAD TRAIN RUMBLE", "HIGHWAY TUNNEL", 1, 40, 30, 50, 360, {0, 0, 2, 4, 4, 0, 0, 0}},
        {1, "BILLABONG BOTHER", "UNDERGROUND BILLABONG", 2, 40, 30, 50, 420, {0, 4, 0, 4, 4, 3, 0, 0}},
        {1, "NULLARBOR NOTHIN'", "BUNDA CLIFFS", 3, 40, 32, 50, 480, {36, 10, 3, 3, 3, 3, 3, 3}},
        {2, "STORY BRIDGE SHUFFLE", "KANGAROO POINT", 0, 20, 14, 50, 300, {0, 20, 0, 3, 3, 0, 0, 0}},
        {2, "SWOOPING SEASON", "UNDER NEW FARM PARK", 1, 30, 22, 50, 300, {4, 0, 0, 3, 0, 0, 0, 3}},
        {2, "BIN CHICKEN BOULEVARD", "QUEEN STREET BASEMENTS", 1, 40, 30, 50, 360, {0, 0, 2, 3, 4, 4, 0, 0}},
        {2, "CITYCAT CROSSING", "RIVERBANK CAVES", 2, 40, 32, 50, 360, {0, 8, 0, 4, 4, 0, 0, 0}},
        {2, "WET SEASON", "STORM DRAIN", 2, 50, 40, 50, 420, {50, 0, 0, 0, 4, 0, 0, 2}},
        {2, "SUNSET AT MT COOT-THA", "SUMMIT LOOKOUT", 3, 60, 50, 50, 600, {6, 0, 4, 4, 4, 6, 0, 0}},
    };
    return info;
}

std::shared_ptr<const LevelDef> levelDef(int i) {
    static const auto all = buildAll();
    return all.at(size_t(i));
}

} // namespace kl
