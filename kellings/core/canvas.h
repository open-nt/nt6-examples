// MIT License - see LICENSE
//
// Kellings: a 32-bit pixel buffer and the drawing primitives the whole game is built from. No Nt or Qt here, so
// the same core builds for the desktop (with Nt) and for the browser (with Emscripten).
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace kl {

// Colours are 0xAARRGGBB. C() makes an opaque one from 0xRRGGBB.
constexpr double kPi = 3.14159265358979323846;

constexpr uint32_t C(uint32_t rgb) { return 0xFF000000u | rgb; }

// JavaScript's Math.round, which the level layouts were tuned with (rounds halves up, also below zero).
inline int jsround(double v) { return int(std::floor(v + 0.5)); }

struct Canvas {
    int w = 0, h = 0;
    int ox = 0, oy = 0; // translation applied to everything drawn
    std::vector<uint32_t> px;

    Canvas() = default;
    Canvas(int width, int height, uint32_t fill = 0) : w(width), h(height), px(size_t(width) * height, fill) {}

    void clear(uint32_t c) { std::fill(px.begin(), px.end(), c); }

    void fill(int x, int y, int ww, int hh, uint32_t c) {
        x += ox;
        y += oy;
        int x0 = std::max(0, x), y0 = std::max(0, y), x1 = std::min(w, x + ww), y1 = std::min(h, y + hh);
        for (int yy = y0; yy < y1; ++yy) {
            uint32_t *row = &px[size_t(yy) * w];
            for (int xx = x0; xx < x1; ++xx)
                row[xx] = c;
        }
    }

    // Draws c over the pixels with the given opacity, for the wind streaks and the lightning flash.
    void blend(int x, int y, int ww, int hh, uint32_t c, double a) {
        x += ox;
        y += oy;
        int x0 = std::max(0, x), y0 = std::max(0, y), x1 = std::min(w, x + ww), y1 = std::min(h, y + hh);
        const int ia = int(a * 256);
        for (int yy = y0; yy < y1; ++yy)
            for (int xx = x0; xx < x1; ++xx) {
                uint32_t &d = px[size_t(yy) * w + xx];
                auto mix = [&](int s) { return ((((c >> s) & 255) * ia + ((d >> s) & 255) * (256 - ia)) >> 8) << s; };
                d = 0xFF000000u | mix(16) | mix(8) | mix(0);
            }
    }

    // Copies the pixels of src whose alpha is not zero.
    void blit(const Canvas &src, int dx, int dy) {
        dx += ox;
        dy += oy;
        for (int y = 0; y < src.h; ++y) {
            const int ty = dy + y;
            if (ty < 0 || ty >= h)
                continue;
            const uint32_t *s = &src.px[size_t(y) * src.w];
            uint32_t *d = &px[size_t(ty) * w];
            for (int x = 0; x < src.w; ++x) {
                const int tx = dx + x;
                if (tx >= 0 && tx < w && (s[x] >> 24))
                    d[tx] = s[x];
            }
        }
    }

    // Nearest-neighbour scaled copy of a rectangle of src, skipping transparent pixels.
    void blitScaled(const Canvas &src, int sx, int sy, int sw, int sh, int dx, int dy, int dw, int dh) {
        dx += ox;
        dy += oy;
        for (int y = 0; y < dh; ++y) {
            const int ty = dy + y, syy = sy + y * sh / dh;
            if (ty < 0 || ty >= h || syy < 0 || syy >= src.h)
                continue;
            for (int x = 0; x < dw; ++x) {
                const int tx = dx + x, sxx = sx + x * sw / dw;
                if (tx < 0 || tx >= w || sxx < 0 || sxx >= src.w)
                    continue;
                const uint32_t p = src.px[size_t(syy) * src.w + sxx];
                if (p >> 24)
                    px[size_t(ty) * w + tx] = p;
            }
        }
    }
};

} // namespace kl
