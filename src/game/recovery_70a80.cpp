// LP64 override for src/recovery_70a80.cpp (Team_UpdateAlertTimers, RVA 0x70a80).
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

extern "C" void __fastcall Team_UpdateAlertTimers(void) {
    for (int i = 0; i < 9; ++i) {
        TeamAlertState &st = teamAlertState(i);
        if (st.alertTimer != 0) {
            st.alertTimer--;
        }
    }
}
