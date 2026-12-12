#include "team_data.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char provisional_condition_1c22f0[];
extern const char provisional_path_1c2310[];
}

// Provisional identity. Retail adds to the shared funds field before testing sign.
// Signed overflow behavior is dependent on the pinned VC4.2 profile.
extern "C" void __fastcall provisional_Team_c_routine_at_0x1ca0(int team, int amount) {
    if (team < 0 || team >= 9)
        Game_Assert(126, provisional_path_1c2310, provisional_condition_1c22f0);
    int sum = g_teamData[team].funds + amount;
    g_teamData[team].funds = sum;
    if (sum < 0)
        g_teamData[team].funds = 0;
}
