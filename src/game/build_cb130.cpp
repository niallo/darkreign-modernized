// LP64 override for src/build_cb130.cpp (Building_CheckUpgradeStatus).
// Uses canonical Building / BuildingType from building_full.h.

#include "building_full.h"
#include "retail_strings.h"
#include "team_data.h"

extern "C" {

void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned char __fastcall Prereq_IsEnabled(unsigned short prereqId, int team);
unsigned char __fastcall Prereq_IsAvailable(unsigned short prereqId, int team);

extern const char g_buildGetStateAssertCond[];
extern const char g_buildGetStateAssertFile[];

static inline int Build_HasUpgradePrereqsInline(Building *b) {
    int ok;
    if (b && b->type->upgradeType &&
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

int __fastcall Building_CheckUpgradeStatus(Building *b) {
    if (!b || !b->type->upgradeType) {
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

}  // extern "C"
