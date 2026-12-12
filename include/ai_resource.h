#pragma once

#include "dr_types.h"
#include <stddef.h>

#include "team_data.h"
#include "unit_area_iterator.h"
#include "unit_state.h"

// LP64 override for include/ai_resource.h matching port/overrides/ai_team_update.cpp,
// port/overrides/ai_team_init_grassfire_grids.cpp, and port/overrides/ai_team_78a10.cpp.

struct AiResourceTeamState {
    int available;
    int rating;
    int unknown08;
};

struct AiResourceSite {
    int x;
    int y;
    int unknown08;
    int unknown0c;
    AiResourceTeamState teamState[9];
};

struct AiResourceCell {
    unsigned char unknown00[0x0c];
    int product;
    unsigned char unknown10[0x08];
    int enemyUnitCount;
    unsigned char unknown1c[0x0c];
    int friendlyUnitCount;
    int resourceVisitCount;
    float score;
    union {
        float friendlyWeight;
        int friendlyWeightBits;
    };
    int strategicWeight;
};

struct AiResourceProfile {
    int multiplier;
    int productWeight;
    int distanceWeight;
    unsigned char unknown0c[0x0c];
    int friendlyWeightScale;
    int scoreWeightScale;
    unsigned char unknown20[0x08];
    int strategicWeightScale;
};

struct AiResourceTeam {
    int number;                       // LP64: 0
    unsigned char unknown04[136 - 4]; // LP64: 4..135
    AiResourceProfile *profile;       // LP64: 136
    unsigned char unknown144[152 - 144];
    int **baseMask;                   // LP64: 152
    int **baseDistance;               // LP64: 160
    int maxBaseDistance;              // LP64: 168
    int **coverage;                   // LP64: 176
    int **coverageDistance;           // LP64: 184
    unsigned char pad192[208 - 192];
    int rows;                         // LP64: 208
    int cols;                         // LP64: 212
    AiResourceCell ***grid;           // LP64: 216
};

struct AiResourceContext {
    AiResourceTeam *teams[9];
    int rows;
    int cols;
    int gridCellSize;
};

extern "C" {
extern const double g_aiResourceEnemyScale;

SquadMember *__fastcall Unit_AtTile(int level, int x, int y);
void __fastcall UnitAct_RespondToAttack(
    MapgridUnit *unit, SquadMember *attacker, int flags);

void __fastcall AiTeam_UpdateResourceRating(
    AiResourceContext *context, AiResourceTeam *team, AiResourceSite *site);
}
