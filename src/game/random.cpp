struct RandomSeeds {
    unsigned clock;
    unsigned level;
};

extern "C" {
RandomSeeds g_randomSeeds;
}

static inline unsigned advanceSeed(unsigned seed) {
    return (seed * 2273u + 31u) % 0x19981595u;
}

extern "C" unsigned __fastcall Random_Advance(unsigned seed) {
    return advanceSeed(seed);
}

extern "C" void __fastcall Random_SetClockSeed(unsigned seed) {
    g_randomSeeds.clock = seed;
}

extern "C" void __fastcall Random_SetLevelSeed(unsigned seed) {
    g_randomSeeds.level = seed;
}

extern "C" unsigned __fastcall Random_NextLevelSeeded(unsigned limit) {
    g_randomSeeds.level = advanceSeed(g_randomSeeds.level);
    if (limit)
        return g_randomSeeds.level % limit;
    return 0;
}

extern "C" unsigned __fastcall Random_NextClockSeeded(unsigned limit) {
    g_randomSeeds.clock = advanceSeed(g_randomSeeds.clock);
    if (limit)
        return g_randomSeeds.clock % limit;
    return 0;
}

#include "save.h"

extern "C" void __fastcall Random_RegisterSeeds() {
    Save_RegisterBlock(1, &g_randomSeeds.level, 3, sizeof(g_randomSeeds.level));
    Save_RegisterBlock(1, &g_randomSeeds.clock, 3, sizeof(g_randomSeeds.clock));
}
