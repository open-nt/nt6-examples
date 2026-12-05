// MIT License - see LICENSE
//
// Plays every level with the demo solution that plan() wrote for it and checks that all the Kellys get home, and
// that each level hands out at least the skills its solution needs. Needs only the game core, no display.
#include "../core/levels.h"

#include <cstdio>
#include <map>

int main() {
    using namespace kl;
    int failed = 0;
    for (int i = 0; i < int(levelInfo().size()); ++i) {
        auto def = std::make_shared<LevelDef>(*levelDef(i));
        def->total = 10;
        def->rate = 30;
        def->loop = false;
        def->autoCam = false;
        def->maxT = 20000;
        World w(def);
        int n = 0;
        while (!w.done && n < 20000) {
            w.step();
            ++n;
        }
        std::map<Act, int> need;
        for (const Trigger &t : def->script)
            if (t.n != 999 && t.act != Act::Climb && t.act != Act::Glide && t.act != Act::ClimbGlide)
                need[t.act] += t.n;
        bool shortOf = false;
        for (auto [act, count] : need)
            for (int s = 0; s < kSkillCount; ++s)
                if (kSkills[s] == act && levelInfo()[i].skills[s] < count) {
                    std::printf("      level %d gives too few %s (needs %d)\n", i + 1, kSkillNames[s], count);
                    shortOf = true;
                }
        const bool ok = w.saved == 10 && !shortOf;
        failed += !ok;
        std::printf("%s  %2d  %-24s saved %d/10  lost %d  ticks %d\n", ok ? "PASS" : "FAIL", i + 1,
                    levelInfo()[i].name.c_str(), w.saved, w.lost, n);
    }
    if (failed) {
        std::printf("%d level(s) not solved\n", failed);
        return 1;
    }
    std::printf("All levels solvable.\n");
    return 0;
}
