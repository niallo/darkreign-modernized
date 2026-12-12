// LP64 override for src/ai_refund_prespent_credits.cpp (AI_RefundPrespentCredits, RVA 0x89c40).
// Aligns AiTeamBuildState::prespent_credits (+236) & category_credits (+248),
// AiRefundUnit (team_index=24, prespent_credits=660, prespent_category=676), and
// AiRefundBuilding (type/state=152, prespent_category=1128, prespent_credits=1132).
#include "aibuild_team_lp64.h"
#include "retail_strings.h"
#include <stddef.h>

struct AiTeamBuildState {
    unsigned char pad00[0x04];
    int active;
#ifdef DR_PORT_LP64
    unsigned char pad08[AITEAM_LP64_PRESPENT - 8];
    int prespent_credits;   // LP64: 236 (AITEAM_LP64_PRESPENT)
    void *accounts;         // LP64: 240..247 (AITEAM_LP64_ACCOUNTS)
    int category_credits[1];// LP64: 248 (AITEAM_LP64_CREDIT)
#else
    unsigned char pad08[0xec];
    int prespent_credits;   // +0xf4
    int category_credits[1];// +0xf8
#endif
};

struct AiRefundUnit {
#ifdef DR_PORT_LP64
    unsigned char pad00[24];
    unsigned char team_index; // LP64: 24
    unsigned char pad19[660 - 25];
    int prespent_credits;     // LP64: 660 (buildCost)
    unsigned char pad664[676 - 664];
    int prespent_category;    // LP64: 676 (buildResult)
#else
    unsigned char pad00[0x10];
    unsigned char team_index; // +0x10
    unsigned char pad11[0x1eb];
    int prespent_credits;     // +0x1fc
    unsigned char pad200[0x04];
    int prespent_category;    // +0x204
#endif
};

struct AiRefundBuilding {
#ifdef DR_PORT_LP64
    unsigned char pad00[156];
    int type;                 // LP64: 156 (Building::state)
    unsigned char pad160[1128 - 160];
    int prespent_category;    // LP64: 1128 (Building::choice)
    int prespent_credits;     // LP64: 1132 (Building::value)
#else
    unsigned char pad00[0x54];
    int type;                 // +0x54
    unsigned char pad58[0x214];
    int prespent_category;    // +0x26c
    int prespent_credits;     // +0x270
#endif
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiTeamBuildState, prespent_credits) == AITEAM_LP64_PRESPENT, "LP64 prespent");
static_assert(offsetof(AiTeamBuildState, category_credits) == AITEAM_LP64_CREDIT, "LP64 credit");
static_assert(offsetof(AiRefundUnit, team_index) == 24, "LP64 teamIndex");
static_assert(offsetof(AiRefundUnit, prespent_credits) == 660, "LP64 buildCost");
static_assert(offsetof(AiRefundUnit, prespent_category) == 676, "LP64 buildResult");
static_assert(offsetof(AiRefundBuilding, type) == 156, "LP64 Building::state");
static_assert(offsetof(AiRefundBuilding, prespent_category) == 1128, "LP64 Building::choice");
static_assert(offsetof(AiRefundBuilding, prespent_credits) == 1132, "LP64 Building::value");
#endif

extern "C" {
extern AiTeamBuildState **creditTeams;

extern const char g_aiRefundNotBuildingAssertExpr[];
extern const char retail_source_path_001ec7e0[];
extern const char g_aiRefundUnreachableAssertExpr[];
extern const char retail_source_path_001ec808[];
extern const char g_aiRefundPrespentCreditsAssertExpr[];
extern const char retail_source_path_001ec858[];

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall Aibuild_AddTeamCredits(int team, int credits);
}

extern "C" void __fastcall AI_RefundPrespentCredits(int team, AiRefundBuilding *building, AiRefundUnit *unit) {
    int teamIndex = unit ? static_cast<int>(unit->team_index) : team;
    AiTeamBuildState *the_team = creditTeams[teamIndex];
    if (!the_team || !the_team->active) {
        return;
    }

    int credits;
    int category;
    if (unit) {
        if (building) {
            DR_ASSERT_FILE_AT(
                1285,
                retail_source_path_001ec7e0,
                "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                g_aiRefundNotBuildingAssertExpr,
                "!building");
        }
        credits = unit->prespent_credits;
        category = unit->prespent_category;
    } else if (building) {
        int type = building->type;
        if (type == 2 || (type >= 6 && type <= 7)) {
            credits = building->prespent_credits;
            category = building->prespent_category;
        } else {
            credits = 0;
            category = 0;
        }
    } else {
        DR_ASSERT_FILE_AT(
            1314,
            retail_source_path_001ec808,
            "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiRefundUnreachableAssertExpr,
            "1 == 0");
    }

    if (the_team->prespent_credits < credits) {
        DR_ASSERT_FILE_AT(
            1318,
            retail_source_path_001ec858,
            "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiRefundPrespentCreditsAssertExpr,
            "the_team->aibuild.prespent_credits >= credits");
    }

    the_team->prespent_credits -= credits;
    if (credits != 0) {
        if (category != 0) {
            the_team->category_credits[0] += credits;
            the_team->category_credits[category] += credits;
        } else {
            Aibuild_AddTeamCredits(team, credits);
        }
    }
}
