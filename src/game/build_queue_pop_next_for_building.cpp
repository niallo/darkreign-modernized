// LP64 override for src/build_queue_pop_next_for_building.cpp (RVA 0x6de20).
// Uses canonical LP64 Building/BuildingType (building_full.h), UnitType
// (unit_type.h), and TeamData (team_data_full.h) instead of i386-offset views.

#include "building_full.h"
#include "team_data_full.h"
#include "unit_type.h"

struct BuildQueueEntry {
    int unitTypeIndex;
    int buildingId;
};

static inline unsigned short unitTypeCost(const UnitType *ut) {
    return *reinterpret_cast<const unsigned short *>(ut->unknown1a0 + 8);
}

extern "C" {
extern int g_provisional_lineCount;
extern unsigned int g_provisional_lineBuckets[200];
extern BuildQueueEntry g_buildQueueEntries[];
extern unsigned char g_apEnabledFlag;

UnitType *__fastcall Units_GetUnitType(int unitTypeIndex);
Building *__fastcall provisional_sub_37600(int team, int unitTypeIndex);
int __fastcall Ap_IsUnitBlockedForBuilding(Building *building, int unitTypeIndex);
unsigned char __fastcall Building_CanProduceUnitType(unsigned short buildingPrereqId,
                                              unsigned short unitPrereqId,
                                              int team);
unsigned char __fastcall Prereq_CanBuild(unsigned short unitPrereqId, int team);
}

extern "C" int __fastcall BuildQueue_PopNextForBuilding(Building *building) {
    for (int i = 0; i < g_provisional_lineCount; ++i) {
        int unitTypeIndex = g_buildQueueEntries[i].unitTypeIndex;
        int targetBuildingId = g_buildQueueEntries[i].buildingId;
        UnitType *unitType = Units_GetUnitType(unitTypeIndex);
        int matchesBuilding;

        if (g_apEnabledFlag) {
            Building *primary = provisional_sub_37600(building->team, unitTypeIndex);
            if (Ap_IsUnitBlockedForBuilding(building, unitTypeIndex)) {
                matchesBuilding = 0;
            } else if (building->id == targetBuildingId ||
                       (targetBuildingId == -1 && primary && primary->id == building->id)) {
                matchesBuilding = 1;
            } else {
                matchesBuilding = 0;
            }
        } else {
            matchesBuilding = (building->id == targetBuildingId || targetBuildingId == -1);
        }

        if (matchesBuilding &&
            Building_CanProduceUnitType(building->type->prereqId, unitType->prereqId, building->team) &&
            Prereq_CanBuild(unitType->prereqId, building->team) &&
            g_teamData[building->team].funds >= (int)unitTypeCost(unitType)) {
            --g_provisional_lineBuckets[g_buildQueueEntries[i].unitTypeIndex];
            for (int j = i; j < g_provisional_lineCount - 1; ++j) {
                g_buildQueueEntries[j] = g_buildQueueEntries[j + 1];
            }
            --g_provisional_lineCount;
            return unitTypeIndex;
        }
    }
    return -1;
}
