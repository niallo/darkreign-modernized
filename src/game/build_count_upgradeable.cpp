// LP64 override for src/build_count_upgradeable.cpp (Build_CountUpgradeable, RVA 0xcc410).
// Uses canonical LP64 Building / BuildingType (building_full.h) and g_teamData[b->team].funds.

#include "building_full.h"
#include "retail_strings.h"
#include "team_data.h"

struct BuildTeamIterator {
    unsigned char opaque[0x40];
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);

extern const char g_buildGetStateAssertCond[];
extern const char g_buildGetStateAssertFile[];

static inline int Build_HasUpgradePrereqsInline(Building *b) {
    int ok;
    if (b && b->type && b->type->upgradeType &&
        Prereq_IsEnabled(b->type->upgradeType->prereqId, b->team)) {
        ok = (Prereq_IsAvailable(b->type->upgradeType->prereqId, b->team) != 0);
    } else {
        ok = 0;
    }
    return ok;
}

static inline int Build_GetStateInline(Building *b) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            518,
            g_buildGetStateAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildGetStateAssertCond,
            "b");
    }
    return b->state;
}

static inline int Build_CheckUpgradeStatusInline(Building *b) {
    if (!b || !b->type || !b->type->upgradeType) {
        return 1;
    }

    if (!Build_HasUpgradePrereqsInline(b)) {
        return 4;
    }

    if (g_teamData[b->team].funds < b->type->upgradeType->cost) {
        return 3;
    }

    return (Build_GetStateInline(b) != 0) ? 2 : 0;
}

int __fastcall Build_CountUpgradeable(int team) {
    BuildTeamIterator iterator;
    Building *b;
    int count = 0;

    BuildTeamIterator_Start(&iterator, team, 0);
    while ((b = BuildTeamIterator_Next(&iterator)) != 0) {
        if (Build_CheckUpgradeStatusInline(b) == 0) {
            count++;
        }
    }

    return count;
}
}
