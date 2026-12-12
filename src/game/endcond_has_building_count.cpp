// LP64 override for src/endcond_has_building_count.cpp (Endcond_HasBuildingCount).
// Uses canonical Building / BuildingType from building_full.h so CritBuildBuilding
// reads the real LP64 field offsets for team, prereqId, flags, tileX/Y, width/height, nextGlobal.
#include "building_full.h"
#include "game_report.h"
#include "retail_strings.h"

namespace EndcondViews {
struct Region {
    unsigned char reservedHeader[8];
    int left, top, right, bottom;
};
struct BuildingCountCondition {
    unsigned short type;
    unsigned short reserved02;
    int regionId;
    Region *region;
    const char *buildingName;
    int cachedRegistryId;
    int minimumCount;
};
}

extern "C" {
Building *g_buildingList = {};
extern const char g_endcondBuildingCountFile[];
extern const char g_endcondMissingBuildingFormat[];
unsigned short __fastcall Prereq_FindTypeId(const char *name);

int __fastcall Endcond_HasBuildingCount(
    int team, EndcondViews::BuildingCountCondition *condition)
{
    if (condition->cachedRegistryId == 0) {
        condition->cachedRegistryId = Prereq_FindTypeId(condition->buildingName);
        if (condition->cachedRegistryId == 0) {
            g_reportFile = DR_STR(g_endcondBuildingCountFile, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
            g_reportLine = 786;
            Game_Report(1, DR_STR(g_endcondMissingBuildingFormat, "No such building type [%s]"), condition->buildingName);
            condition->cachedRegistryId = -1;
        }
    }
    if (condition->cachedRegistryId == -1)
        return 0;

    int count = 0;
    for (Building *building = g_buildingList; building; building = building->nextGlobal) {
        if (building->team == team &&
            building->type &&
            building->type->prereqId == condition->cachedRegistryId &&
            (building->flags & 1)) {
            if (condition->region) {
                int left = building->tileX * 24 - 12;
                int top = building->tileY * 24 - 12;
                int right = left + building->type->width * 24;
                int bottom = top + building->type->height * 24;
                if (condition->region->left > left ||
                    condition->region->right < right ||
                    condition->region->top > top ||
                    condition->region->bottom < bottom)
                    continue;
            }
            ++count;
        }
    }
    return condition->minimumCount <= count;
}
}
