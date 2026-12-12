// LP64 override for src/ap_build_candidate_list.cpp (Ap_BuildCandidateList).
// Uses canonical BuildingType, Building, and UnitType layouts.

#include "building_id.h"
#include "genllist_types.h"
#include "retail_strings.h"
#include "unit_type.h"
#include "unitinit.h"
#include <string.h>

namespace ApBuildBldg {
#include "building_full.h"
}

struct ApEntry {
    BuildId primary;
    GenList *upflist;
    int usersetprimary;
    int allpaused;
    int primarypaused;
    GenList *pausedlist;
};

extern "C" {
extern unsigned char g_apEnabledFlag;
extern int g_apActive;
extern ApEntry g_apEntries[9][200];

extern char apEnableCondition35de0[];
extern char retail_source_path_001d26d4[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned char __fastcall Building_CanProduceUnitType(
    unsigned short buildingTypeId,
    unsigned short unitClassId,
    int team);
int __fastcall Ap_AddBuilding(GenList **listptr, Building *building);
}

extern "C" void __fastcall Ap_BuildCandidateList(Building *rawBuilding) {
    ApBuildBldg::Building *building = reinterpret_cast<ApBuildBldg::Building *>(rawBuilding);

    if (!g_apEnabledFlag) {
        DR_ASSERT_FILE_AT(
            250,
            retail_source_path_001d26d4,
            "D:\\Dev\\Projects\\DarkReign\\ap.c",
            apEnableCondition35de0,
            "tinfo.enableap");
    }

    if (!g_apActive) {
        return;
    }

    if (building->type->flags & 0x40) {
        int unitTypeCount = Units_UnitTypeCount();
        for (int unitTypeIndex = 0; unitTypeIndex < unitTypeCount; ++unitTypeIndex) {
            UnitType *unitType = Units_GetUnitType(unitTypeIndex);
            unsigned short produceClassId =
                *reinterpret_cast<unsigned short *>(unitType->unknownfa0 + 2);
            if (Building_CanProduceUnitType(
                    building->type->prereqId,
                    produceClassId,
                    building->team)) {
                Ap_AddBuilding(
                    &g_apEntries[building->team][unitTypeIndex].upflist,
                    rawBuilding);
                if (g_apEntries[building->team][unitTypeIndex].allpaused) {
                    Ap_AddBuilding(
                        &g_apEntries[building->team][unitTypeIndex].pausedlist,
                        rawBuilding);
                }
            }
        }
    }

    memset(building->unknown278, 0, sizeof(building->unknown278));
}
