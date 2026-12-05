// MIT License - see LICENSE
#include "gfx.h"

#include <cstring>
#include <map>

namespace kl {

const int kCycle[4] = {0, 1, 2, 1};

uint32_t pal(char ch) {
    switch (ch) {
    case 'Y': return C(0xecc673); // hair
    case 'y': return C(0xb8894a); // hair shadow
    case 'C': return C(0xf5ede0); // dress
    case 'k': return C(0x111111); // polka dots
    case 'O': return C(0xff5fa2); // Crocs
    case 'L': return C(0xff6a8a); // cocktail
    case 'S': return C(0xf4a47a); // skin
    case 's': return C(0xc76b4a);
    case 'E': return C(0x1a1010); // eye
    case 'W': return C(0xe8f6ff); // glass
    case 'R': return C(0xa3123a);
    case 'G': return C(0x2f7d3a);
    case 'K': return C(0xc9a86a);
    case 'H': return C(0x8b5a2b);
    case 'h': return C(0x3b2412);
    default: return C(0xff00ff);
    }
}

void rect(Canvas &c, double x, double y, int w, int h, uint32_t col) { c.fill(int(x), int(y), w, h, col); }

void line(Canvas &c, double fx0, double fy0, double fx1, double fy1, uint32_t col) {
    int x0 = int(fx0), y0 = int(fy0), x1 = int(fx1), y1 = int(fy1);
    const int dx = std::abs(x1 - x0), dy = -std::abs(y1 - y0), sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1;
    int e = dx + dy;
    for (int n = 0; n < 400; ++n) {
        c.fill(x0, y0, 1, 1, col);
        if (x0 == x1 && y0 == y1)
            break;
        const int e2 = 2 * e;
        if (e2 >= dy) {
            e += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            e += dx;
            y0 += sy;
        }
    }
}

void disc(Canvas &c, double cx, double cy, int r, uint32_t col) {
    for (int y = -r; y <= r; ++y) {
        const int w = jsround(std::sqrt(double(r * r - y * y)));
        c.fill(int(cx - w), int(cy + y), w * 2 + 1, 1, col);
    }
}

void poly(Canvas &c, const std::vector<std::pair<double, double>> &pts, uint32_t col) {
    double y0 = 1e9, y1 = -1e9;
    for (auto &p : pts) {
        y0 = std::min(y0, p.second);
        y1 = std::max(y1, p.second);
    }
    for (int y = int(std::ceil(y0)); y <= int(std::floor(y1)); ++y) {
        std::vector<double> xs;
        for (size_t i = 0; i < pts.size(); ++i) {
            auto a = pts[i], b = pts[(i + 1) % pts.size()];
            if ((a.second <= y && b.second > y) || (b.second <= y && a.second > y))
                xs.push_back(a.first + (y - a.second) * (b.first - a.first) / (b.second - a.second));
        }
        std::sort(xs.begin(), xs.end());
        for (size_t i = 0; i + 1 < xs.size(); i += 2) {
            const int xa = jsround(xs[i]), xb = jsround(xs[i + 1]);
            c.fill(xa, y, xb - xa + 1, 1, col);
        }
    }
}

void ell(Canvas &c, double cx, double cy, double rx, double ry, uint32_t col) {
    for (int y = int(-ry); y <= int(ry); ++y) {
        const int w = jsround(rx * std::sqrt(std::max(0.0, 1 - (y * y) / (ry * ry))));
        c.fill(jsround(cx - w), jsround(cy + y), 2 * w + 1, 1, col);
    }
}

namespace {
const char *HAT[3] = {"...YYY....", "..YYYYY...", "..YSSES..."};
const char *FACE[3] = {"..YSSSS...", "..YySSS...", "..Yy.S...."};
const char *ARMS_WALK[3] = {"..CkCCC.LL", ".SCCCkCSW.", "..CCkCC..."};
const char *ARMS_NOG[3] = {"..CkCCC...", ".SCCCkCS..", "..CCkCC..."};
const char *ARMS_BLOCK[3] = {"..CkCCC...", "SSCCCkCSS.", "..CCkCC..."};
const char *UP[6] = {"..YSSSS.LL", ".SYySSS.W.", ".SCkCCCS..", "..CCCkC...", "..CkCCC...", "..CCkCC..."};
const char *LEGS[3][4] = {{".CkCCCkC..", "..SS.SS...", "..S...S...", ".OO...OO.."},
                          {".CCkCkCC..", "...SSS....", "...SS.....", "..OOOO...."},
                          {".CkCCCkC..", ".SS...SS..", ".S.....S..", "OO.....OO."}};

const std::map<char, const char *> &font() {
    static const std::map<char, const char *> f = {
        {'0', "111101101101111"}, {'1', "010110010010111"}, {'2', "111001111100111"}, {'3', "111001111001111"},
        {'4', "101101111001001"}, {'5', "111100111001111"}, {'6', "111100111101111"}, {'7', "111001010010010"},
        {'8', "111101111101111"}, {'9', "111101111001111"}, {'A', "010101111101101"}, {'B', "110101110101110"},
        {'C', "111100100100111"}, {'D', "110101101101110"}, {'E', "111100110100111"}, {'F', "111100110100100"},
        {'G', "111100101101111"}, {'H', "101101111101101"}, {'I', "111010010010111"}, {'J', "001001001101111"},
        {'K', "101101110101101"}, {'L', "100100100100111"}, {'M', "101111111101101"}, {'N', "110101101101101"},
        {'O', "111101101101111"}, {'P', "111101111100100"}, {'Q', "111101101111001"}, {'R', "110101110101101"},
        {'S', "111100111001111"}, {'T', "111010010010010"}, {'U', "101101101101111"}, {'V', "101101101101010"},
        {'W', "101101111111101"}, {'X', "101101010101101"}, {'Y', "101101010010010"}, {'Z', "111001010100111"},
        {'!', "010010010000010"}, {':', "000010000010000"}, {'%', "101001010100101"}, {',', "000000000010100"},
        {'?', "111001010000010"}, {'/', "001001010100100"}, {'-', "000000111000000"}, {'.', "000000000000010"},
        {'\'', "010010000000000"}, {' ', "000000000000000"}};
    return f;
}
} // namespace

void kelly(Canvas &c, double x, double y, const KellyLook &o) {
    std::vector<const char *> r(HAT, HAT + 3);
    if (o.pose == Pose::Up)
        r.insert(r.end(), UP, UP + 6);
    else {
        r.insert(r.end(), FACE, FACE + 3);
        const char **arms = o.pose == Pose::Block ? ARMS_BLOCK : o.pose == Pose::NoGlass ? ARMS_NOG : ARMS_WALK;
        r.insert(r.end(), arms, arms + 3);
    }
    r.insert(r.end(), LEGS[o.leg], LEGS[o.leg] + 4);
    const int ox = jsround(x) - 5, oy = jsround(y) - 13;
    const bool flip = o.dir < 0;
    for (size_t i = 0; i < r.size(); ++i) {
        const int w = int(std::strlen(r[i]));
        for (int j = 0; j < w; ++j)
            if (r[i][j] != '.')
                c.fill(flip ? ox + w - 1 - j : ox + j, oy + int(i), 1, 1, pal(r[i][j]));
    }
}

static void glyphs(Canvas &c, const std::string &s, int x, int y, int k, int adv, const uint32_t *rowCols, uint32_t col) {
    int cx = x;
    for (char ch : s) {
        auto it = font().find(ch);
        if (it != font().end())
            for (int i = 0; i < 15; ++i)
                if (it->second[i] == '1')
                    c.fill(cx + (i % 3) * k, y + (i / 3) * k, k, k, rowCols ? rowCols[i / 3] : col);
        cx += adv;
    }
}

void txt(Canvas &c, const std::string &s, int x, int y, uint32_t col) { glyphs(c, s, x, y, 1, 4, nullptr, col); }
void txt2(Canvas &c, const std::string &s, int x, int y, uint32_t col) { glyphs(c, s, x, y, 2, 8, nullptr, col); }
void txtScaled(Canvas &c, const std::string &s, int x, int y, int k, const uint32_t rowCols[5]) {
    glyphs(c, s, x, y, k, 4 * k, rowCols, 0);
}

void bubble(Canvas &c, const std::string &s, int x, int y) {
    const int w = int(s.size()) * 4 + 3;
    c.fill(x - 1, y - 1, w + 2, 11, C(0x1d1410));
    c.fill(x, y, w, 9, C(0xffffff));
    c.fill(x + 2, y + 9, 2, 2, C(0xffffff));
    txt(c, s, x + 2, y + 2, C(0x1d1410));
}

void bigHat(Canvas &c, int x, int y) {
    const int W[3] = {4, 6, 7};
    for (int r = 0; r < 3; ++r)
        for (int dx = -W[r]; dx <= W[r]; ++dx)
            rect(c, x + dx, y - 21 + r, 1, 1, ((dx + 20) >> 1) % 2 ? C(0xffd23f) : C(0xff5fa2));
    rect(c, x - 7, y - 18, 15, 1, C(0xd63f80));
    line(c, x, y - 18, x + 1, y - 9, C(0xc8a96a));
}

void hatch(Canvas &c, int x, int y) {
    rect(c, x - 8, y, 16, 6, C(0x7a4a22));
    rect(c, x - 8, y, 16, 1, C(0xa8703a));
    rect(c, x - 6, y + 3, 12, 3, C(0x120a06));
    rect(c, x - 8, y - 2, 16, 2, C(0xf2f2f2));
    rect(c, x - 8, y - 2, 16, 1, C(0x3f8fe0));
}

void exitDoor(Canvas &c, int x, int y, const std::string &st) {
    if (st == "bar") {
        rect(c, x - 9, y - 14, 18, 14, C(0xe9d7b0));
        for (int i = 0; i < 10; ++i)
            rect(c, x - 10 + i * 2, y - 15, 2, 2, i % 2 ? C(0xffffff) : C(0xc22b3a));
        rect(c, x - 3, y - 8, 6, 8, C(0x2a1a12));
    } else if (st == "house") {
        for (int i = -8; i <= 8; i += 4)
            rect(c, x + i, y - 7, 1, 7, C(0x5a4029));
        rect(c, x - 10, y - 15, 20, 8, C(0xf2efe6));
        for (int i = 0; i < 4; ++i)
            rect(c, x - 11 + i, y - 19 + i, 22 - i * 2, 1, C(0xc23b2a));
        rect(c, x - 10, y - 16, 20, 1, C(0xc23b2a));
        rect(c, x - 2, y - 14, 4, 7, C(0x2a1a12));
        for (int i = -9; i <= 9; i += 3)
            rect(c, x + i, y - 11, 1, 4, C(0xbfb8a6));
        line(c, x + 10, y - 7, x + 14, y, C(0x5a4029));
    } else if (st == "lookout") {
        rect(c, x - 11, y - 10, 22, 10, C(0xd8cdb4));
        rect(c, x - 12, y - 12, 24, 2, C(0x6e5a46));
        rect(c, x - 3, y - 7, 6, 7, C(0x2a1a12));
        for (int i = -12; i <= 12; i += 3)
            rect(c, x + i, y - 15, 1, 3, C(0x3a2a1f));
        rect(c, x - 12, y - 15, 25, 1, C(0x3a2a1f));
    } else {
        rect(c, x - 9, y - 14, 18, 2, C(0x6e767b));
        rect(c, x - 8, y - 12, 16, 12, C(0x9aa3a8));
        for (int i = -7; i < 8; i += 2)
            rect(c, x + i, y - 12, 1, 12, C(0x80898e));
        rect(c, x - 3, y - 8, 6, 8, C(0x2a1a12));
        if (st == "roadhouse") {
            rect(c, x + 11, y - 8, 3, 8, C(0xc22b3a));
            rect(c, x + 11, y - 9, 3, 1, C(0xffffff));
        }
    }
    rect(c, x - 1, y - 11, 3, 2, pal('R'));
    rect(c, x, y - 9, 1, 1, C(0xffffff));
}

void crate(Canvas &c, int x, int y) {
    rect(c, x, y, 4, 3, C(0xa0682f));
    rect(c, x, y, 4, 1, C(0xc58a45));
    rect(c, x + 1, y + 1, 1, 1, pal('R'));
}

void gum(Canvas &c, double x, double y, double s) {
    rect(c, x, y - 10 * s, 2, int(10 * s), C(0xe8e2d0));
    line(c, x + 1, y - 7 * s, x + 4, y - 10 * s, C(0xe8e2d0));
    const int d[4][2] = {{-3, -13}, {2, -15}, {5, -11}, {-1, -17}};
    for (auto &p : d)
        disc(c, x + p[0] * s, y + p[1] * s, int(3 * s), C(0x4f7f3a));
}

void mesa(Canvas &c, double x, double w, double top, double base, uint32_t col) {
    for (double y = top; y < base; ++y) {
        const int k = std::min(4, int((y - top) / 2));
        rect(c, x - k, y, int(w + k * 2), 1, col);
    }
}

void windmill(Canvas &c, int t, int x, int y) {
    line(c, x - 4, y, x, y - 28, C(0x5a5a5a));
    line(c, x + 4, y, x, y - 28, C(0x5a5a5a));
    for (int i = 0; i < 4; ++i) {
        const double a = t / 6.0 + i * kPi / 2;
        line(c, x, y - 28, x + std::cos(a) * 6, y - 28 + std::sin(a) * 6, C(0xdcdcdc));
    }
}

void jacaranda(Canvas &c, int x, int y) {
    rect(c, x, y - 9, 2, 9, C(0x5a4029));
    const int d[5][2] = {{-4, -12}, {2, -14}, {5, -10}, {-1, -16}, {-6, -9}};
    for (auto &p : d)
        disc(c, x + p[0], y + p[1], 3, C(0x8a5cc8));
}

std::pair<double, int> pingPong(double v, double L) {
    const double m = std::fmod(v, 2 * L);
    return m < L ? std::make_pair(m, 1) : std::make_pair(2 * L - m, -1);
}

} // namespace kl
