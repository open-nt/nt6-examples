// MIT License - see LICENSE
//
// Kellings: a level as a pixel mask (every pixel solid or empty, so it can be dug, bashed, mined, built on and
// popped), the Kellys walking in it, and the drawing of both.
#pragma once

#include "canvas.h"

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace kl {

class World;

enum Mat : uint8_t { Empty = 0, Rock = 1, Earth = 2, Sand = 3, Iron = 4, Brick = 5, Concrete = 6, Timber = 7, Road = 8,
                     Crate = 9, Drain = 10 };

enum class Act { None, Climb, Glide, Pop, Block, Build, Bash, Mine, Dig, ClimbGlide };
enum class St { Walk, Fall, Climb, Block, Build, Bash, Mine, Dig, Pop, Exit, Dizzy, Splash, Sit, Gone };

const char *jobName(St s); // as shown on the status line

// A demo-solution step: the first Kelly to walk through the box (after `after` others) gets the skill.
struct Trigger {
    int x0, x1, y0, y1;
    int dir = 0;
    Act act = Act::None;
    int n = 1;
    int after = 0;
    bool untilBuild = false; // a Blocker who stands down once the next bridge is finished
    int dur = 0;             // or after this many ticks
};

using Decor = std::function<void(Canvas &, int t, World &)>;

struct LevelDef {
    int W = 320, H = 180, seed = 1;
    std::string bg = "cave"; // cave, out, outdusk, bne, bnedusk, storm
    int skyTo = 0;           // stars above this row in a cave
    bool glow = false, stal = true;
    int hatchX = 30, hatchY = 10, exitX = 290, exitY = 100;
    std::string style = "shed";
    int water = 0;
    std::function<int(int)> waterFn;
    uint32_t wcol = C(0x1f4f8a);
    int glideEvery = 0;
    std::vector<Trigger> script;
    std::function<void(World &)> terrain;
    Decor back, front, over;
    std::map<std::string, std::pair<int, int>> mk; // named spots from the planner, for the decorations
    // run settings
    int total = 10, rate = 30, vw = 320, maxT = 2600;
    bool loop = true, autoCam = true;
};

struct Kelly {
    double x = 0;
    int y = 0, dir = 1, fd = 0, f = 0, dt = 0, b = 0, ms = 0, em = 0, dur = 0, b0 = 0;
    St st = St::Fall;
    bool glider = false, climber = false, untilBuild = false;
    uint64_t seen = 0;
};

class World {
public:
    explicit World(std::shared_ptr<const LevelDef> def);

    const LevelDef &def() const { return *m_d; }
    int W, H, vw;
    double cam = 0;
    Canvas off, bg; // the terrain (transparent where empty) and the backdrop
    std::vector<uint8_t> mask;
    std::vector<Kelly> ks;
    std::vector<std::pair<int, int>> glows;
    int spawned = 0, saved = 0, lost = 0, t = 0, endAt = 0, bn = 0, rate = 30, nextSpawn = 16;
    bool built = false, stopSpawn = false, done = false;
    Kelly *focus = nullptr;
    struct Used { int n = 0, c = 0; };
    std::vector<Used> used;
    std::function<void()> onSave, onPop, onLost;

    // terrain building
    int g(int x, int y) const;
    bool solid(double x, double y) const { return g(int(x), int(y)) > 0; }
    void set(int x, int y, int m);
    void fillCol(int x, double y0, double y1, int m);
    void isl(int x, int y, int w, int h, int m);
    void slab(int x, int y, int w, int h, int m);
    void box(int x, int y, int w, int h, int m);
    void fillAll(int m);
    void cut(int x, int y, int w, int h);
    void room(int x0, int x1, int ceil, int floor);
    void mound(int cx, int y, int hw, int h, int m);
    void hill(int x0, int x1, const std::vector<std::pair<double, double>> &pts, int base, int m);
    double rnd();

    void reset();
    void step();
    bool assign(Kelly &k, Act a);
    void lastDrinks();
    int waterAt() const;
    void draw(Canvas &c);

private:
    void stalactites();
    void paint(int x0, int y0, int x1, int y1);
    void flush();
    void makeBg();
    int carve(int x0, int y0, int w, int h);
    void update(Kelly &k);
    void drawKelly(Canvas &c, const Kelly &k);

    std::shared_ptr<const LevelDef> m_d;
    uint32_t m_seed = 0;
    int m_dirty[4] = {1 << 30, 1 << 30, -1, -1};
};

uint32_t rngNext(uint32_t &s); // mulberry32, the same numbers as the browser concept

} // namespace kl
