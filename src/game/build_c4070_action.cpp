#include "battle_hud.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE .text RVA [0xc4070, 0xc416f) (255 bytes).
// Queue provenance: provisional_sub_c4070 (Build.c line 875).
// Semantic name: Build_LaunchResource (@Build_LaunchResource@8).
//
// Launches/converts stored resource in `slot` of building `b` into team credits
// when the resource definition has a positive credit rate (resDef->unknown08[1]),
// the building holds a positive amount, and the building's current state permits
// launch (g_buildingStateCanInteract[19][b->state]). Applies the early-launch
// penalty (resDef->unknown08[2]) if the slot is not at maximum capacity
// (resDef->unknown08[0]). If net credits > 0, credits the team and AI tracker,
// empties the resource slot, triggers launch animation (6, 2), and plays
// g_msgWaterLaunch for the local view team when launching slot 0 (water).

#include "building_full.h"
#include "retail_strings.h"

extern "C" {

extern const char g_buildLaunchAssertCondB[];            // RVA 0x1fabc8: "b"
extern const char g_buildLaunchAssertSourcePath[];       // RVA 0x1fabcc: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern unsigned char g_buildingStateCanInteract[20][14]; // RVA 0x317940 (row 19 at 0x317a4a)
extern void *g_msgWaterLaunch;                           // RVA 0x3182d0

void __fastcall Game_Assert(int line, const char *file, const char *condition);      // RVA 0x28740
void __fastcall provisional_Team_c_routine_at_0x1ca0(int team, int amount);                                 // RVA 0x1ca0
void __fastcall AiBuild_AdjustTeamCredits(int team, int amount);                     // RVA 0x89d40
void __fastcall Build_AdjustResource(Building *b, int slot, int delta, int account); // RVA 0xc4340
void __cdecl Effect_PlayFormattedAt(void *msgHandle, int tileX, int tileY, ...);     // RVA 0x639e0

int __fastcall Build_LaunchResource(Building *b, int slot) {
    int credits;
    int penalty = 0;

    if (!b) {
        DR_ASSERT_FILE_AT(
            875,
            g_buildLaunchAssertSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildLaunchAssertCondB,
            "b");
    }

    if (b->type->resources[slot].unknown08[1] > 0 &&
        b->resources[slot].amount > 0 &&
        g_buildingStateCanInteract[19][b->state]) {
        if (b->type->resources[slot].unknown08[0] != b->resources[slot].amount) {
            penalty = b->type->resources[slot].unknown08[2];
        }
        credits = (b->type->resources[slot].unknown08[1] * b->resources[slot].amount) / 100;
        if (credits > penalty) {
            credits -= penalty;
            provisional_Team_c_routine_at_0x1ca0(b->team, credits);
            AiBuild_AdjustTeamCredits(b->team, credits);
            hud::recordIncome(b->team, credits);
            Build_AdjustResource(b, slot, -b->resources[slot].amount, 0);
            Build_UpdateAnimation(b, 6, 2);
            if (slot == 0 && b->team == g_viewTeam) {
                Effect_PlayFormattedAt(g_msgWaterLaunch, b->tileX, b->tileY, credits);
            }
            return 1;
        }
    }
    return 0;
}

} // extern "C"
