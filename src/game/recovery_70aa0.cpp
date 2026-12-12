// LP64 override for src/recovery_70aa0.cpp (Team_ClearAlertTimers, RVA 0x70aa0).
// Uses canonical LP64 g_teamData[i].unknown254 + 12 (i386 +0x260) instead of detached 32-bit g_teamAlertStates.

#include "team_data.h"

struct TeamAlertState {
    int counter0;
    int counter1;
    int counter2;
    int alertTimer;
};

static inline TeamAlertState &teamAlertState(int i) {
    return *reinterpret_cast<TeamAlertState *>(g_teamData[i].unknown254 + (0x260 - 0x254));
}

extern "C" void __fastcall Team_ClearAlertTimers(void) {
    for (int i = 0; i < 9; ++i) {
        teamAlertState(i).alertTimer = 0;
    }
}
