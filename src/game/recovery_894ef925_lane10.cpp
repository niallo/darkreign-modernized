// LP64 override for src/recovery_894ef925_lane10.cpp.
// Fixes igi_346fdc/igi_346fe0 (64-bit pointers, not 32-bit ints) in Interface_ClearTrailSelection
// and uses canonical LP64 UnitType::unknown1a0 for Build_GetUnitProgress::productionTime (+0x1aa -> 442).

#include "building_full.h"
#include "file_record.h"
#include "unit_type.h"
#include <string.h>

struct PrereqRecord {
    unsigned char kind, unknown01[3];
    void *type;
    unsigned char side, unknown09[3];
    unsigned short *requiredPrereqs;
    unsigned short *directPrereqs;
    unsigned short *producerPrereqs;
    void *equivalents;
    unsigned unitCount[9];
    unsigned char hasPrereqs[9], canBuild[9], enabled[9], available[9];
};

extern "C" {
extern PrereqRecord *g_prereqRecords;
extern int g_buildUnitProgressTable[200];
extern unsigned short igi_346fd8, igi_346fda;
extern void *igi_346fdc;
extern void *igi_346fe0;
extern int igi_346fe4;
Building *__fastcall Resource_FindById(int id);
void __fastcall Build_StartDeconstruct(Building *building);
void __fastcall Build_CancelConstruction(Building *building);
void __fastcall Build_ToggleStatusOverride(Building *building);
void __fastcall UnitMisc_ClearGlobalTrail(int team, int index);

void __fastcall Interface_ClearTrailSelection() {
    igi_346fd8 = 0;
    igi_346fdc = 0;
    igi_346fda = 0;
    igi_346fe0 = 0;
    igi_346fe4 = 0;
}

unsigned short *__fastcall Prereq_GetRequiredList(unsigned short id) {
    return g_prereqRecords[id].requiredPrereqs;
}

unsigned short *__fastcall Prereq_GetDirectList(unsigned short id) {
    return g_prereqRecords[id].directPrereqs;
}

void __fastcall Prereq_RemoveFirstListEntry(unsigned short *cursor) {
    while (*cursor) {
        *cursor = cursor[1];
        ++cursor;
    }
}

void __fastcall Build_RecycleInstance(Building *building) {
    building->id = -1;
    building->nextGlobal = g_buildingFreeList;
    g_buildingFreeList = building;
}

void __fastcall Build_ResetUnitProgress() {
    memset(g_buildUnitProgressTable, 255, sizeof(g_buildUnitProgressTable));
}

int __fastcall Build_GetUnitProgress(UnitType *type, int *progress, int *total) {
    int current = g_buildUnitProgressTable[type->index];
    if (current == -1) {
        *progress = 0;
        *total = 0;
        return 0;
    }
    *progress = current;
    *total = *reinterpret_cast<const unsigned short *>(type->unknown1a0 + (0x1aa - 0x1a0));
    return 1;
}

void __fastcall Orders_DeconstructBuilding(FileRecord *order) {
    Building *building = Resource_FindById(*reinterpret_cast<int *>(order->payload));
    if (building)
        Build_StartDeconstruct(building);
}

void __fastcall Orders_CancelBuildingConstruction(FileRecord *order) {
    Building *building = Resource_FindById(*reinterpret_cast<int *>(order->payload));
    if (building)
        Build_CancelConstruction(building);
}

void __fastcall Orders_ClearGlobalTrail(FileRecord *order) {
    UnitMisc_ClearGlobalTrail(order->flags, order->payload[0]);
}

void __fastcall Orders_MarkBuildingFlag(FileRecord *order) {
    Building *building = Resource_FindById(*reinterpret_cast<int *>(order->payload));
    if (building && !(building->flags & 4))
        building->flags |= 4;
}

void __fastcall Orders_ToggleBuildingStatus(FileRecord *order) {
    Building *building = Resource_FindById(*reinterpret_cast<int *>(order->payload));
    if (building)
        Build_ToggleStatusOverride(building);
}
}
