// MIT License - see LICENSE
//
// Kellings: the twelve levels. Most are built by plan() from a list of cave segments, each attached to the right of
// the one before; plan() also writes a demo solution, which tests/solve.cpp plays to prove each level can be won.
#pragma once

#include "world.h"

#include <array>
#include <memory>
#include <string>
#include <vector>

namespace kl {

constexpr int kSkillCount = 8;
extern const Act kSkills[kSkillCount];          // the order of the toolbar buttons
extern const char *const kSkillNames[kSkillCount];

struct LevelInfo {
    int world;           // 1 the outback, 2 Brisbane
    std::string name, place;
    int rating;          // 0 Easy As .. 3 Mad as a Cut Snake
    int out, save, rate; // Kellys, Kellys to save, starting pour rate 1-99
    int seconds;
    std::array<int, kSkillCount> skills;
};

extern const char *const kRatings[4];

const std::vector<LevelInfo> &levelInfo();
std::shared_ptr<const LevelDef> levelDef(int i); // the layout with its demo solution

int rateTicks(int rate); // pour rate to ticks between Kellys

} // namespace kl
