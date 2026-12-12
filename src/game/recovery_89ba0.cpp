// LP64 override for src/recovery_89ba0.cpp (Ai_SpendBuildingCredits, RVA 0x89ba0).
// Aligns AiTeam::prespentCredits (+236) and Building (team=152, state=156,
// refundableCredits/value=1132) with canonical LP64 layouts.

#include "aibuild_team_lp64.h"
#include "retail_strings.h"
#include <stddef.h>

struct AiTeamCreditState {
    int team;
    int active;
    unsigned char unknown08[AITEAM_LP64_PRESPENT - 8];
    int prespentCredits;
};

struct AiBuildingCreditState {
    unsigned char unknown00[152];
    int teamIndex;         // LP64: 152 (Building::team)
    int buildingKind;      // LP64: 156 (Building::state)
    unsigned char unknownA0[1132 - 160];
    int refundableCredits; // LP64: 1132 (Building::value)
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiTeamCreditState, prespentCredits) == AITEAM_LP64_PRESPENT, "LP64 prespent");
static_assert(offsetof(AiBuildingCreditState, teamIndex) == 152, "LP64 Building::team");
static_assert(offsetof(AiBuildingCreditState, buildingKind) == 156, "LP64 Building::state");
static_assert(offsetof(AiBuildingCreditState, refundableCredits) == 1132, "LP64 Building::value");
#endif

extern "C" {
extern AiTeamCreditState **creditTeams;
extern const char retail_source_path_001ec748[];
extern const char retail_source_path_001ec78c[];
extern const char retail_source_path_001ec7b4[];
extern const char g_aiAssertPrespentCredits[];
extern const char g_aiAssertBuildingRefundable[];
extern const char g_aiAssertInvalidBuildingKind[];

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall Ai_SpendBuildingCredits(int unused, AiBuildingCreditState *building, int credits);
}

void __fastcall Ai_SpendBuildingCredits(int unused, AiBuildingCreditState *building, int credits) {
    (void)unused;
    AiTeamCreditState *the_team = creditTeams[building->teamIndex];
    if (the_team != 0 && the_team->active != 0) {
        if (!(the_team->prespentCredits >= credits)) {
            DR_ASSERT_FILE_AT(1240, retail_source_path_001ec748, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                              g_aiAssertPrespentCredits,
                              "the_team->aibuild.prespent_credits >= credits");
        }
        the_team->prespentCredits -= credits;

        int kind = building->buildingKind;
        if (kind == 2 || (kind >= 6 && kind <= 7)) {
            if (!(building->refundableCredits >= credits)) {
                DR_ASSERT_FILE_AT(1248, retail_source_path_001ec78c, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                                  g_aiAssertBuildingRefundable,
                                  "building->ai.refundable >= credits");
            }
            building->refundableCredits -= credits;
        } else {
            DR_ASSERT_FILE_AT(1254, retail_source_path_001ec7b4, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                              g_aiAssertInvalidBuildingKind, "1 == 0");
        }
    }
}
