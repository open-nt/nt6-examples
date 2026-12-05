// MIT License - see LICENSE
//
// Kellings: the palette, Kelly's 10x13 sprite, the 3x5 pixel font and the small props drawn everywhere.
#pragma once

#include "canvas.h"

#include <string>
#include <utility>
#include <vector>

namespace kl {

enum class Pose { Walk, NoGlass, Block, Up };

struct KellyLook {
    Pose pose = Pose::Walk;
    int leg = 0;     // 0..2, see kCycle
    int dir = 1;     // 1 faces right, -1 left
    bool nohat = false;
};

extern const int kCycle[4]; // walk cycle: the leg frames in order

uint32_t pal(char ch); // the sprite palette

void rect(Canvas &c, double x, double y, int w, int h, uint32_t col);
void line(Canvas &c, double x0, double y0, double x1, double y1, uint32_t col);
void disc(Canvas &c, double cx, double cy, int r, uint32_t col);
void poly(Canvas &c, const std::vector<std::pair<double, double>> &pts, uint32_t col);
void ell(Canvas &c, double cx, double cy, double rx, double ry, uint32_t col);

void kelly(Canvas &c, double x, double y, const KellyLook &o = {});
void txt(Canvas &c, const std::string &s, int x, int y, uint32_t col);  // 3x5 font, 4 px per letter
void txt2(Canvas &c, const std::string &s, int x, int y, uint32_t col); // doubled, 8 px per letter
void txtScaled(Canvas &c, const std::string &s, int x, int y, int k, const uint32_t rowCols[5]);
void bubble(Canvas &c, const std::string &s, int x, int y);

void bigHat(Canvas &c, int x, int y); // the cocktail umbrella of Brolly Glide
void hatch(Canvas &c, int x, int y);
void exitDoor(Canvas &c, int x, int y, const std::string &style);
void crate(Canvas &c, int x, int y);
void gum(Canvas &c, double x, double y, double s = 1);
void mesa(Canvas &c, double x, double w, double top, double base, uint32_t col);
void windmill(Canvas &c, int t, int x, int y);
void jacaranda(Canvas &c, int x, int y);

// Ping-pong: position within 0..L and the direction of travel.
std::pair<double, int> pingPong(double v, double L);

} // namespace kl
