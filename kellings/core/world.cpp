// MIT License - see LICENSE
#include "world.h"

#include "gfx.h"

namespace kl {

const char *jobName(St s) {
    switch (s) {
    case St::Walk: return "WALKER";
    case St::Fall: return "FALLER";
    case St::Climb: return "CLIMBER";
    case St::Block: return "BLOCKER";
    case St::Build: return "STACKER";
    case St::Bash: return "BASHER";
    case St::Mine: return "MINER";
    case St::Dig: return "DIGGER";
    case St::Exit: return "CHEERS";
    case St::Dizzy: return "DIZZY";
    case St::Pop: return "POPPER";
    default: return "";
    }
}

uint32_t rngNext(uint32_t &s) {
    s += 0x6D2B79F5u;
    uint32_t t = (s ^ (s >> 15)) * (1u | s);
    t = (t + ((t ^ (t >> 7)) * (61u | t))) ^ t;
    return t ^ (t >> 14);
}
static double rngUnit(uint32_t &s) { return rngNext(s) / 4294967296.0; }

static int hs(int x, int y) {
    const uint32_t a = uint32_t(int64_t(x) * 73856093), b = uint32_t(int64_t(y) * 19349663);
    return int((a ^ b) % 97u);
}
static int ns(int x) { return jsround(std::sin(x * 0.07) * 2 + std::sin(x * 0.19)); }
static int mod(int a, int b) { const int m = a % b; return m; } // the layouts only use it with a >= 0

static uint32_t matColour(int m, int x, int y, int td, int bd) {
    const int q = hs(x, y);
    switch (m) {
    case Rock:
    case Road:
        if (m == Road && td <= 3)
            return td == 2 && mod(x, 12) < 6 ? C(0xffd23f) : C(0x4a4a4a);
        if (td == 1) return q % 11 == 0 ? C(0xd9c45a) : C(0xf0a64a);
        if (td == 2) return C(0xe0913a);
        if (bd == 1) return C(0x4a1a0c);
        if (bd == 2) return C(0x6e2810);
        if ((y + ns(x)) % 8 == 0) return C(0x8a3215);
        return q % 3 == 0 ? C(0xb5481f) : q % 3 == 1 ? C(0xa8421c) : C(0xc25226);
    case Earth:
        if (td <= 2) return q % 2 ? C(0x6cbf4a) : C(0x4f9a3a);
        if (td == 3) return C(0x3f7a2e);
        if (bd == 1) return q % 3 ? C(0x33241a) : C(0x3f7a2e);
        if (bd == 2 && q % 5 == 0) return C(0x4f9a3a);
        if (q % 23 == 0) return C(0xa89878);
        return q % 3 == 0 ? C(0x7a5a3a) : q % 3 == 1 ? C(0x6e5034) : C(0x84623f);
    case Sand:
        if (td == 1) return C(0xf6e4be);
        if (bd == 1) return C(0xb89c6a);
        return q % 2 ? C(0xe8d2a8) : C(0xdcc293);
    case Iron:
        if (td == 1) return C(0xd6dcdf);
        if (bd == 1) return C(0x5a6266);
        if (x % 8 == 1 && y % 6 == 2) return C(0xeef3f5);
        return x % 4 < 2 ? C(0xa9b2b7) : C(0x7f888d);
    case Brick:
        if (td == 1) return C(0xc9b49a);
        if (y % 4 == 0 || ((x + ((y >> 2) % 2) * 4) % 8) == 0) return C(0xd8c8b0);
        return q % 2 ? C(0xa8432f) : C(0x96392a);
    case Concrete:
        if (td == 1) return C(0xb9c3cc);
        if (bd == 1) return C(0x4a535c);
        if (x % 6 >= 2 && x % 6 <= 3 && y % 8 >= 2 && y % 8 <= 5) return q % 3 ? C(0xf4e3a0) : C(0x2a3442);
        return C(0x7f8a96);
    case Timber:
        if (td == 1) return C(0xffffff);
        return y % 3 == 0 ? C(0xd9d3c4) : C(0xf2efe6);
    case Crate:
        if (td == 1) return C(0xc58a45);
        return x % 6 == 0 ? C(0x5e3a17) : C(0xa0682f);
    case Drain:
        if (td == 1) return C(0xb0b8c0);
        if (bd == 1) return C(0x4a535c);
        if (x % 16 == 0 || y % 12 == 0) return C(0x5f6870);
        if (q % 29 == 0) return C(0x4f7a3a);
        return q % 2 ? C(0x7d8590) : C(0x858d97);
    }
    return C(0xff00ff);
}

World::World(std::shared_ptr<const LevelDef> def)
    : W(def->W), H(def->H), vw(def->vw ? def->vw : def->W), off(def->W, def->H), bg(def->W, def->H),
      mask(size_t(def->W) * def->H), m_d(std::move(def)) {
    makeBg();
    reset();
}

int World::g(int x, int y) const {
    if (x < 0 || x >= W) return Iron;
    if (y < 0 || y >= H) return Empty;
    return mask[size_t(y) * W + x];
}

void World::set(int x, int y, int m) {
    if (x < 0 || x >= W || y < 0 || y >= H) return;
    mask[size_t(y) * W + x] = uint8_t(m);
    m_dirty[0] = std::min(m_dirty[0], x);
    m_dirty[1] = std::min(m_dirty[1], y);
    m_dirty[2] = std::max(m_dirty[2], x);
    m_dirty[3] = std::max(m_dirty[3], y);
}

void World::fillCol(int x, double y0, double y1, int m) {
    for (int y = std::max(0, int(y0)); y <= std::min(H - 1, int(y1)); ++y)
        set(x, y, m);
}

double World::rnd() { return rngUnit(m_seed); }

void World::isl(int x, int y, int w, int h, int m) {
    for (int i = 0; i < w; ++i) {
        const double u = (i + .5) / w * 2 - 1, au = std::abs(u);
        const double top = y + (au > .88 ? jsround((au - .88) * 40) : 0) + (rnd() < .15 ? 1 : 0);
        double dep = h * std::pow(std::max(0.0, 1 - u * u), .65) + rnd() * 3;
        if (rnd() < .06) dep += rnd() * h * .35;
        fillCol(x + i, top, y + dep, m);
    }
}

void World::slab(int x, int y, int w, int h, int m) {
    for (int i = 0; i < w; ++i) {
        const int a = rnd() < .2 ? 1 : 0;
        const int b = rnd() < .3 ? 1 : 0;
        fillCol(x + i, y + a, y + h - 1 + b, m);
    }
}

void World::box(int x, int y, int w, int h, int m) {
    for (int i = 0; i < w; ++i)
        fillCol(x + i, y, y + h - 1, m);
}

void World::fillAll(int m) { std::fill(mask.begin(), mask.end(), uint8_t(m)); }

void World::cut(int x, int y, int w, int h) {
    for (int i = 0; i < w; ++i)
        for (int j = 0; j < h; ++j)
            set(x + i, y + j, 0);
}

void World::room(int x0, int x1, int ceil, int floor) {
    const int s = m_d->seed;
    for (int x = x0; x <= x1; ++x) {
        const int d = std::min(x - x0, x1 - x);
        const int c = ceil + jsround(std::sin(x * .13 + s) * 2.5 + std::sin(x * .37 + s * 2) * 1.5) +
                      (d < 10 ? jsround((10 - d) * (10 - d) / 5.0) : 0);
        for (int y = std::max(0, c); y < floor; ++y)
            set(x, y, 0);
    }
}

void World::mound(int cx, int y, int hw, int h, int m) {
    for (int dx = -hw; dx <= hw; ++dx) {
        const int hh = jsround(h * (1 - std::abs(dx) / double(hw)));
        if (hh > 0) fillCol(cx + dx, y - hh, y, m);
    }
}

void World::hill(int x0, int x1, const std::vector<std::pair<double, double>> &pts, int base, int m) {
    for (int x = x0; x < x1; ++x) {
        size_t i = 0;
        while (i + 2 < pts.size() && pts[i + 1].first < x) ++i;
        const auto a = pts[i], b = pts[i + 1];
        const double tt = b.first == a.first ? 0 : std::min(1.0, std::max(0.0, (x - a.first) / (b.first - a.first)));
        const double top = a.second + (b.second - a.second) * tt;
        const double t = double(x - x0) / (x1 - x0);
        const double bot = base - (1 - std::sin(kPi * std::min(1.0, t * 1.4))) * 40 + rnd() * 3;
        fillCol(x, top, std::max(top + 6, bot), m);
    }
}

void World::stalactites() {
    glows.clear();
    for (int n = 0; n < W / 4; ++n) {
        const int x = int(2 + rnd() * (W - 4));
        for (int y = 1; y < H - 30; ++y) {
            const size_t i = size_t(y) * W + x;
            if (mask[i] && !mask[i + W]) {
                bool free = true;
                for (int k = 1; k < 26; ++k)
                    if (mask[i + size_t(k) * W]) { free = false; break; }
                if (free) {
                    const int m = mask[i], L = int(2 + rnd() * 7);
                    for (int k = 1; k <= L; ++k) {
                        set(x, y + k, m);
                        if (k < L / 2.0) { set(x - 1, y + k, m); set(x + 1, y + k, m); }
                    }
                    if (rnd() < .5) {
                        const int gx = x + int(rnd() * 8 - 4);
                        const int gy = y + L + 2 + int(rnd() * 4);
                        glows.push_back({gx, gy});
                    }
                }
                break;
            }
        }
    }
}

void World::paint(int x0, int y0, int x1, int y1) {
    x0 = std::max(0, x0); y0 = std::max(0, y0); x1 = std::min(W - 1, x1); y1 = std::min(H - 1, y1);
    for (int y = y0; y <= y1; ++y)
        for (int x = x0; x <= x1; ++x) {
            const size_t i = size_t(y) * W + x;
            const int m = mask[i];
            if (!m) { off.px[i] = 0; continue; }
            int td = 9, bd = 9;
            for (int k = 1; k <= 3; ++k)
                if (y - k < 0 || !mask[i - size_t(k) * W]) { td = k; break; }
            for (int k = 1; k <= 2; ++k)
                if (y + k >= H || !mask[i + size_t(k) * W]) { bd = k; break; }
            off.px[i] = matColour(m, x, y, td, bd);
        }
}

void World::flush() {
    if (m_dirty[2] >= m_dirty[0]) paint(m_dirty[0] - 1, m_dirty[1] - 3, m_dirty[2] + 1, m_dirty[3] + 3);
    m_dirty[0] = m_dirty[1] = 1 << 30;
    m_dirty[2] = m_dirty[3] = -1;
}

void World::makeBg() {
    uint32_t s = uint32_t(m_d->seed * 7 + 3);
    auto r = [&] { return rngUnit(s); };
    const std::string &b = m_d->bg;
    const uint32_t base = b == "storm" ? C(0x0b0e14) : C(0x000000);
    bg.clear(base);
    if (b == "cave") {
        if (const int sk = m_d->skyTo)
            for (int i = 0; i < W * sk / 500; ++i) {
                const double x = r() * W, y = r() * sk;
                rect(bg, x, y, 1, 1, r() < .2 ? C(0xd8d8f0) : C(0x4a4a6a));
            }
        return;
    }
    if (b.find("dusk") != std::string::npos) {
        const uint32_t cols[4] = {C(0x12060c), C(0x1d0a14), C(0x2b0f1a), C(0x3c1420)};
        for (int i = 0; i < 4; ++i) rect(bg, 0, H - 48 + i * 12, W, 12, cols[i]);
    }
    if (b != "storm")
        for (int i = 0; i < W * H / 700; ++i) {
            const double x = r() * W, y = r() * H * .8;
            rect(bg, x, y, 1, 1, r() < .2 ? C(0xd8d8f0) : C(0x4a4a6a));
        }
    if (b.rfind("out", 0) == 0) {
        double px = 0;
        while (px < W) {
            const double w = 30 + r() * 70, h = 12 + r() * 30;
            mesa(bg, px, w, H - 30 - h, H, C(0x1a0b07));
            px += w + 10 + r() * 40;
        }
    } else {
        double px = 0;
        while (px < W) {
            const double w = 8 + r() * 14, h = 20 + r() * 60;
            rect(bg, px, H - h - 10, int(w), int(h + 10), C(0x0b1322));
            for (double wy = H - h - 6; wy < H; wy += 5)
                for (double wx = px + 2; wx < px + w - 2; wx += 4)
                    if (r() < .18) rect(bg, wx, wy, 1, 1, C(0x4a4628));
            px += w + 2;
        }
    }
}

void World::reset() {
    std::fill(mask.begin(), mask.end(), 0);
    m_seed = uint32_t(m_d->seed);
    m_d->terrain(*this);
    if (m_d->stal) stalactites();
    paint(0, 0, W - 1, H - 1);
    m_dirty[0] = m_dirty[1] = 1 << 30;
    m_dirty[2] = m_dirty[3] = -1;
    ks.clear();
    focus = nullptr;
    spawned = saved = lost = t = endAt = bn = 0;
    built = stopSpawn = done = false;
    rate = m_d->rate;
    nextSpawn = 16;
    used.assign(m_d->script.size(), Used{});
}

int World::waterAt() const { return m_d->waterFn ? m_d->waterFn(t) : m_d->water; }

int World::carve(int x0, int y0, int w, int h) {
    int n = 0;
    bool hard = false;
    for (int x = x0; x < x0 + w; ++x)
        for (int y = y0; y < y0 + h; ++y) {
            const int m = g(x, y);
            if (m == Iron && x >= 0 && x < W) { hard = true; continue; }
            if (m && x >= 0 && x < W) { set(x, y, 0); ++n; }
        }
    return hard ? -1 : n;
}

static bool isAction(St s) {
    return s == St::Block || s == St::Build || s == St::Bash || s == St::Dig || s == St::Mine || s == St::Climb;
}

void World::step() {
    const LevelDef &d = *m_d;
    ++t;
    if (!stopSpawn && spawned < d.total && t >= nextSpawn) {
        nextSpawn = t + rate;
        const int i = spawned++;
        Kelly k;
        k.x = d.hatchX;
        k.y = d.hatchY + 10;
        k.glider = d.glideEvery && i % d.glideEvery == 0;
        ks.push_back(k);
    }
    for (Kelly &k : ks) update(k);
    ks.erase(std::remove_if(ks.begin(), ks.end(), [](const Kelly &k) { return k.st == St::Gone; }), ks.end());
    focus = nullptr;
    for (Kelly &k : ks)
        if (isAction(k.st)) focus = &k;
    if (d.autoCam) {
        double tx;
        if (focus) tx = focus->x;
        else {
            double m = -1;
            for (const Kelly &k : ks) m = std::max(m, k.x);
            tx = m < 0 ? d.hatchX : m + 30;
        }
        const double goal = std::max(0.0, std::min(double(W - vw), tx - vw / 2.0));
        cam += (goal - cam) * .08;
    }
    flush();
    if (((spawned >= d.total || stopSpawn) && ks.empty()) || t > d.maxT) {
        if (!d.loop) { done = true; return; }
        if (!endAt) endAt = t + 30;
        if (t > endAt) reset();
    }
}

bool World::assign(Kelly &k, Act a) {
    if (k.st == St::Exit || k.st == St::Splash || k.st == St::Dizzy || k.st == St::Gone || k.st == St::Sit) return false;
    const bool ground = k.st == St::Walk || k.st == St::Build || k.st == St::Bash || k.st == St::Mine || k.st == St::Dig;
    switch (a) {
    case Act::Climb: if (k.climber) return false; k.climber = true; return true;
    case Act::Glide: if (k.glider) return false; k.glider = true; return true;
    case Act::Pop: if (k.st == St::Pop) return false; k.st = St::Pop; k.dt = 0; return true;
    default: break;
    }
    static const std::map<Act, St> to = {{Act::Block, St::Block}, {Act::Build, St::Build}, {Act::Bash, St::Bash},
                                         {Act::Mine, St::Mine}, {Act::Dig, St::Dig}};
    auto it = to.find(a);
    if (it == to.end() || !ground || k.st == it->second) return false;
    k.st = it->second;
    k.f = k.dt = k.b = k.ms = k.em = 0;
    k.untilBuild = false;
    k.dur = 1 << 30;
    return true;
}

void World::lastDrinks() {
    stopSpawn = true;
    for (Kelly &k : ks)
        if (k.st != St::Exit && k.st != St::Splash && k.st != St::Dizzy && k.st != St::Gone) { k.st = St::Sit; k.dt = 0; }
}

void World::update(Kelly &k) {
    const LevelDef &d = *m_d;
    ++k.f;
    const int wy = waterAt();
    auto lose = [&] { ++lost; if (onLost) onLost(); };
    if (wy && k.st != St::Splash && k.st != St::Gone && k.st != St::Exit && k.y >= wy + 1) {
        k.st = St::Splash; k.dt = 0; lose();
    }
    switch (k.st) {
    case St::Fall: {
        const bool gl = k.glider && k.fd > 16;
        for (int s = 0; s < (gl ? 1 : 2); ++s) {
            if (solid(jsround(k.x), k.y)) {
                k.x = jsround(k.x);
                k.st = (k.fd > 60 && !k.glider) ? St::Dizzy : St::Walk;
                k.dt = 0;
                if (k.st == St::Dizzy) lose();
                return;
            }
            ++k.y; ++k.fd;
            if (gl) {
                const double nx = k.x + k.dir * .25;
                if (!solid(jsround(nx), k.y - 4)) k.x = std::max(1.0, std::min(double(W - 2), nx));
            }
        }
        if (k.y > H + 14) { k.st = St::Gone; lose(); }
        return;
    }
    case St::Dizzy: if (++k.dt > 40) k.st = St::Gone; return;
    case St::Sit: if (++k.dt > 30) k.st = St::Gone; return;
    case St::Pop: {
        if (++k.dt >= 40) {
            const int kx = int(k.x);
            for (int dy = -11; dy <= 9; ++dy)
                for (int dx = -10; dx <= 10; ++dx)
                    if (dx * dx + dy * dy <= 100) {
                        const int m = g(kx + dx, k.y - 3 + dy);
                        if (m && m != Iron) set(kx + dx, k.y - 3 + dy, 0);
                    }
            k.st = St::Fall; k.fd = 0;
            if (onPop) onPop();
        }
        return;
    }
    case St::Splash: if (++k.dt > 14) k.st = St::Gone; return;
    case St::Exit:
        if (++k.dt > 14) { k.st = St::Gone; ++saved; if (onSave) onSave(); }
        return;
    case St::Block:
        ++k.dt;
        if (k.untilBuild ? bn > k.b0 : k.dt > k.dur) k.st = St::Walk;
        return;
    case St::Dig: {
        if (k.f % 4) return;
        bool any = false;
        const int kx = int(k.x);
        for (int dx = -4; dx <= 4; ++dx) {
            const int m = g(kx + dx, k.y);
            if (m == Iron) { k.st = St::Walk; return; }
            if (m) { set(kx + dx, k.y, 0); any = true; }
        }
        if (!any) { k.st = St::Fall; k.fd = 0; } else ++k.y;
        return;
    }
    case St::Bash: {
        if (k.f % 3) return;
        const int kx = int(k.x);
        if (carve(k.dir > 0 ? kx + 3 : kx - 4, k.y - 13, 2, 13) < 0) { k.st = St::Walk; k.dir = -k.dir; return; }
        k.x += k.dir;
        if (!solid(k.x, k.y)) { k.st = St::Fall; k.fd = 0; return; }
        bool ahead = false;
        for (int j = 3; j <= 8 && !ahead; ++j)
            for (int y = k.y - 13; y <= k.y - 7; ++y)
                if (solid(k.x + k.dir * j, y)) { ahead = true; break; }
        if (!ahead) k.st = St::Walk;
        return;
    }
    case St::Mine: {
        if (k.f % 4) return;
        ++k.ms;
        k.x += k.dir;
        if (k.ms % 2 == 0) ++k.y;
        const int kx = int(k.x);
        const int r = carve(k.dir > 0 ? kx - 1 : kx - 4, k.y - 12, 6, 12);
        if (r < 0) { k.st = St::Walk; return; }
        k.em = r == 0 ? k.em + 1 : 0;
        if (!solid(k.x, k.y)) { k.st = St::Fall; k.fd = 0; return; }
        if (k.em > 5 || k.ms > 220) k.st = St::Walk;
        return;
    }
    case St::Build: {
        if (k.f % 10) return;
        if (k.b >= 12 || solid(k.x + k.dir * 3, k.y - 14)) { k.st = St::Walk; built = true; ++bn; return; }
        const int kx = int(k.x);
        for (int j = 1; j <= 6; ++j)
            for (int r = 1; r <= 2; ++r)
                if (!solid(kx + k.dir * j, k.y - r)) set(kx + k.dir * j, k.y - r, Crate);
        k.x += k.dir * 4; k.y -= 2; ++k.b;
        return;
    }
    case St::Climb: {
        if (k.f % 2) return;
        if (solid(k.x, k.y - 14) || k.y < 14) { k.st = St::Fall; k.fd = 0; k.dir = -k.dir; return; }
        --k.y;
        if (!solid(k.x + k.dir, k.y - 1)) { k.x += k.dir * 2; k.st = St::Fall; k.fd = 0; }
        return;
    }
    case St::Walk: {
        for (size_t i = 0; i < d.script.size(); ++i) {
            const Trigger &tr = d.script[i];
            Used &u = used[i];
            if (k.st != St::Walk || u.n >= tr.n || (k.seen >> i & 1)) continue;
            if (k.x >= tr.x0 && k.x <= tr.x1 && k.y >= tr.y0 && k.y <= tr.y1 && (!tr.dir || tr.dir == k.dir)) {
                k.seen |= uint64_t(1) << i;
                if (++u.c <= tr.after) continue;
                ++u.n;
                switch (tr.act) {
                case Act::Climb: k.climber = true; break;
                case Act::Glide: k.glider = true; break;
                case Act::ClimbGlide: k.climber = k.glider = true; break;
                default: {
                    static const std::map<Act, St> to = {{Act::Block, St::Block}, {Act::Build, St::Build},
                                                         {Act::Bash, St::Bash}, {Act::Mine, St::Mine},
                                                         {Act::Dig, St::Dig}, {Act::Pop, St::Pop}};
                    k.st = to.at(tr.act);
                    k.f = k.dt = k.b = k.ms = k.em = 0;
                    k.dur = tr.dur ? tr.dur : (1 << 30);
                    k.untilBuild = tr.untilBuild;
                    k.b0 = bn;
                }
                }
            }
        }
        if (k.st != St::Walk) return;
        for (const Kelly &b : ks)
            if (&b != &k && b.st == St::Block && std::abs(b.y - k.y) < 8 && (b.x - k.x) * k.dir > 0 && std::abs(b.x - k.x) <= 4) {
                k.dir = -k.dir;
                return;
            }
        const int fy = k.y - 1;
        const double nx = k.x + k.dir;
        if (solid(nx, fy)) {
            int r = 0;
            while (r < 8 && solid(nx, fy - r)) ++r;
            if (r > 6) {
                if (k.climber) { k.st = St::Climb; return; }
                k.dir = -k.dir;
                return;
            }
            k.x = nx; k.y = fy - r + 1;
        } else {
            int dd = 0;
            while (dd < 4 && !solid(nx, fy + 1 + dd)) ++dd;
            k.x = nx;
            if (dd < 4) k.y = fy + 1 + dd;
            else { k.st = St::Fall; k.fd = 0; k.y = fy + 1; }
        }
        if (std::abs(k.x - d.exitX) <= 2 && std::abs(k.y - d.exitY) <= 4) { k.st = St::Exit; k.dt = 0; }
        return;
    }
    default: return;
    }
}

void World::drawKelly(Canvas &c, const Kelly &k) {
    const int x = jsround(k.x), y = k.y, t = k.f, leg = kCycle[(t >> 2) % 4];
    switch (k.st) {
    case St::Walk: kelly(c, x, y, {Pose::Walk, leg, k.dir}); break;
    case St::Fall:
        if (k.glider && k.fd > 16) { kelly(c, x, y, {Pose::Up, 0, 1, true}); bigHat(c, x, y); }
        else kelly(c, x, y, {(t >> 1) % 2 ? Pose::Up : Pose::Block, 0, k.dir});
        break;
    case St::Climb: kelly(c, x, y, {Pose::Up, leg, k.dir}); break;
    case St::Block:
        kelly(c, x, y, {Pose::Block});
        if (k.dt % 50 < 16) bubble(c, "OI!", x + 3, y - 26);
        break;
    case St::Dig: {
        kelly(c, x, y, {Pose::NoGlass});
        const int s = (t >> 2) % 2;
        rect(c, x + 4, y - (s ? 9 : 5), 1, 6, C(0x7a4a22));
        rect(c, x + 3, y - (s ? 3 : 0), 3, 2, C(0x9aa3a8));
        if (s) rect(c, x - 6 - (t % 4), y - 4 - (t % 4), 1, 1, C(0x8a3215));
        break;
    }
    case St::Bash: {
        kelly(c, x, y, {Pose::NoGlass, 0, k.dir});
        const int tp[3][2] = {{2, -7}, {7, -3}, {7, 2}};
        const int *p = tp[(t >> 2) % 3];
        line(c, x + k.dir * 3, y - 7, x + k.dir * (3 + p[0]), y - 7 + p[1], C(0xd9b26a));
        break;
    }
    case St::Mine: {
        kelly(c, x, y, {Pose::NoGlass, 0, k.dir});
        const int s = (t >> 2) % 2;
        line(c, x + k.dir * 2, y - 7, x + k.dir * (s ? 7 : 5), y - (s ? 3 : 10), C(0x7a4a22));
        rect(c, x + k.dir * (s ? 6 : 4) - 1, y - (s ? 4 : 11), 3, 1, C(0x9aa3a8));
        break;
    }
    case St::Build:
        kelly(c, x, y, {Pose::NoGlass, 0, k.dir});
        if (t % 10 < 5) crate(c, x + (k.dir > 0 ? 2 : -6), y - 9);
        break;
    case St::Exit:
        kelly(c, x, y, {Pose::Up});
        if ((t >> 1) % 2) rect(c, x + 3, y - 13, 1, 1, C(0xffffff));
        break;
    case St::Dizzy: {
        kelly(c, x, y, {Pose::NoGlass});
        const double a = t / 4.0;
        for (int i = 0; i < 3; ++i)
            rect(c, x + std::cos(a + i * 2.1) * 5, y - 15 + std::sin(a + i * 2.1) * 2, 1, 1, C(0xffd23f));
        if (k.dt > 18) { // the Flying Doctor
            const int px = x + 60 - (k.dt - 18) * 4;
            rect(c, px - 7, y - 34, 14, 3, C(0xf2f2f2));
            rect(c, px - 7, y - 33, 14, 1, C(0xc22b3a));
            rect(c, px - 2, y - 35, 3, 1, C(0x9aa3a8));
        }
        break;
    }
    case St::Sit: kelly(c, x, y + 2, {Pose::Up}); break;
    case St::Pop: {
        kelly(c, x, y, {Pose::NoGlass});
        const int j = (t >> 1) % 2;
        rect(c, x + 3 + j, y - 11, 2, 6, pal('G'));
        rect(c, x + 3 + j, y - 13, 2, 2, pal('K'));
        if (k.dt > 28) bubble(c, "POP!", x + 4, y - 28);
        break;
    }
    case St::Splash:
        for (int i = 0; i < 6; ++i)
            rect(c, x - 4 + i * 1.6, y - 2 - std::sin((k.dt + i * 3) / 3.0) * 4, 1, 1, C(0xbfe0ff));
        break;
    default: break;
    }
}

void World::draw(Canvas &c) {
    const LevelDef &d = *m_d;
    const int saveOx = c.ox;
    c.ox = saveOx - jsround(cam);
    c.blit(bg, 0, 0);
    if (const int wy = waterAt()) {
        rect(c, 0, wy, W, H - wy, d.wcol);
        for (int i = 0; i < W / 12; ++i)
            rect(c, std::fmod(i * 29 + t * .7, W), wy + 1 + (i % 3) * 3, 3, 1, C(0x9cc8f0));
    }
    if (d.back) d.back(c, t, *this);
    c.blit(off, 0, 0);
    if (d.glow)
        for (auto [gx, gy] : glows)
            if ((gx * 7 + (t >> 2)) % 5)
                rect(c, gx, gy, 1, 1, (gx + (t >> 3)) % 3 ? C(0x5fe8d0) : C(0xb8fff0));
    if (d.front) d.front(c, t, *this);
    hatch(c, d.hatchX, d.hatchY);
    exitDoor(c, d.exitX, d.exitY, d.style);
    for (int s : {-13, 13}) {
        rect(c, d.exitX + s, d.exitY - 12, 1, 12, C(0x5a4029));
        const int fl = (t + (s > 0 ? 1 : 0)) % 3;
        rect(c, d.exitX + s - 1, d.exitY - 15 + fl % 2, 3, 3, fl ? C(0xff9a2a) : C(0xffd23f));
        rect(c, d.exitX + s, d.exitY - 16, 1, 1, C(0xfff2a0));
    }
    for (const Kelly &k : ks) drawKelly(c, k);
    if (d.over) d.over(c, t, *this);
    c.ox = saveOx;
}

} // namespace kl
