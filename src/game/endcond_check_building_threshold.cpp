#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0x7e0b0,0x7e202).
// Previous queue name provisional_sub_7e0b0; semantic name is descriptive.
#include "game_report.h"
#include "retail_strings.h"
#include <stddef.h>

// Lane-local proposed expansion of include/building_id.h. Shared headers are
// read-only in this lane. Preserve its id/state fields; parent should promote
// these typed fields rather than introduce byte-offset accessors.
struct BuildingType {
    unsigned char unknown00[0x224];
    unsigned lowFlags : 16;
    signed width : 4;
    signed height : 4;
    unsigned highFlags : 8;
    unsigned char unknown228[0x238 - 0x228];
    unsigned short registryId;
    unsigned char unknown23a[0x2a0 - 0x23a];
    BuildingType *upgrade;
};
struct Building {
    BuildingType *type;
    unsigned char unknown04[0x4c - 4];
    int id;
    int playerIndex;
    int state;
    unsigned char unknown58[0x70 - 0x58];
    int tileX, tileY;
    unsigned char unknown78[0x154 - 0x78];
    Building *nextBuilding;
};
struct EndcondRegion {
    unsigned char unknown00[8];
    int minX, minY, maxX, maxY;
};
struct EndcondBuildingRequirement {
    unsigned char unknown00[8];
    EndcondRegion *region;
    const char *typeName;
    int cachedTypeId;
    int minimumCount;
};
DR_I386_SIZE_CHECK(CheckBuildingState, (offsetof(Building, state) == 0x54));
DR_I386_SIZE_CHECK(CheckBuildingNext, (offsetof(Building, nextBuilding) == 0x154));
DR_I386_SIZE_CHECK(CheckTypeRegistry, (offsetof(BuildingType, registryId) == 0x238));
DR_I386_SIZE_CHECK(CheckTypeUpgrade, (offsetof(BuildingType, upgrade) == 0x2a0));
extern "C" {
extern Building *g_buildingList;
// Same identity as legacy @provisional_sub_c2f50@4, RVA 0xc2f50.
unsigned short __fastcall Prereq_FindTypeId(const char *name);
extern const char g_endcondSourcePath[]; // RVA 0x1ea6b8
extern const char g_endcondUnknownBuildingFormat[]; // RVA 0x1ea6dc

int __fastcall Endcond_CheckBuildingThreshold(int playerIndex, EndcondBuildingRequirement *requirement)
{
    if (!requirement->cachedTypeId) {
        requirement->cachedTypeId = Prereq_FindTypeId(requirement->typeName);
        if (!requirement->cachedTypeId) {
            g_reportFile = DR_STR(g_endcondSourcePath, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
            g_reportLine = 843;
            Game_Report(1, DR_STR(g_endcondUnknownBuildingFormat, "No such building type [%s]"), requirement->typeName);
            requirement->cachedTypeId = -1;
        }
    }
    if (requirement->cachedTypeId == -1)
        return 0;
    int count = 0;
    for (Building *building = g_buildingList; building; building = building->nextBuilding) {
        if (building->playerIndex == playerIndex) {
            BuildingType *type = building->type;
            if (type->registryId == requirement->cachedTypeId ||
                (building->state == 7 && type->upgrade->registryId == requirement->cachedTypeId)) {
                if (requirement->region) {
                    // Pinned VC4.2 i386 uses wrapping 32-bit arithmetic and
                    // sign-extends both four-bit footprint dimensions.
                    int minX = building->tileX * 24 - 12;
                    int minY = building->tileY * 24 - 12;
                    int maxX = minX + type->width * 24;
                    int maxY = minY + type->height * 24;
                    EndcondRegion *region = requirement->region;
                    if (region->minX > minX || region->maxX < maxX ||
                        region->minY > minY || region->maxY < maxY)
                        continue;
                }
                ++count;
            }
        }
    }
    return requirement->minimumCount <= count;
}
}
