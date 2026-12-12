#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x82d70, 0x82fc1) (593 bytes).
// Former queue symbol: @provisional_82d70@4.
// Source unit: D:\Dev\Projects\DarkReign\saveget.c
// Save type 0x08 (BUILDING, 656 bytes / 0x290) pointer-registration callback
// dispatched from Save_RegisterRecord (RVA 0x8d250) and called directly from
// Save_RegisterBuildingList (RVA 0x843c0) and RVA 0x847f7.

#include "explosion.h"
#include "genllist_types.h"
#include "unit_id.h"
#include "unitlist_layout.h"

#include <stddef.h>

struct BuildingQueue;
struct BuildingType;
struct Overlay;
struct OverviewArea;
struct SaveBuildingRecord;
struct UnitType;

struct SaveBuildingLinkPair {
    SaveBuildingRecord *first;
    SaveBuildingRecord *second;
};

struct SaveBuildingVisibilityMaps {
    void *primaryMap;
    int primaryMeta;
    void *secondaryMap;
    unsigned char secondaryMeta[0x14];
};

struct SaveBuildingRecord {
    BuildingType *type;                             // +0x00
    Overlay *primaryOverlay;                        // +0x04
    Overlay *secondaryOverlay;                      // +0x08
    Overlay *animOverlay;                           // +0x0c
    Overlay *extraOverlay;                          // +0x10
    Overlay *statusOverlay;                         // +0x14
    UnitId turretUnits[4];                          // +0x18..+0x37
    UnitId associatedUnit;                          // +0x38..+0x3f
    UnitType *buildUnitType;                        // +0x40
    unsigned char stateData44[0x90 - 0x44];         // +0x44..+0x8f
    void *builderUnit;                              // +0x90
    unsigned char visionData94[0x98 - 0x94];        // +0x94..+0x97
    UnitId teamUnits[9];                            // +0x98..+0xdf
    unsigned char resourceDataE0[0x118 - 0xe0];     // +0xe0..+0x117
    UnitList unitList;                              // +0x118..+0x123
    SaveBuildingVisibilityMaps visibilityMaps;      // +0x124..+0x143
    ExplosionId explosionId;                        // +0x144..+0x14b
    unsigned char reserved14c[0x154 - 0x14c];       // +0x14c..+0x153
    SaveBuildingRecord *nextGlobal;                 // +0x154
    SaveBuildingRecord *prevTeam;                   // +0x158
    SaveBuildingRecord *nextTeam;                   // +0x15c
    SaveBuildingRecord *mapgridPrev;                // +0x160
    SaveBuildingRecord *mapgridNext;                // +0x164
    OverviewArea *overviewArea;                     // +0x168
    SaveBuildingLinkPair primaryLinks[16];          // +0x16c..+0x1eb
    SaveBuildingLinkPair secondaryLinks[16];        // +0x1ec..+0x26b
    unsigned char upgradeData26c[0x278 - 0x26c];    // +0x26c..+0x277
    GenList *apList;                                // +0x278
    unsigned char reserved27c[0x288 - 0x27c];       // +0x27c..+0x287
    BuildingQueue *queue;                           // +0x288
    unsigned char tailFlags28c[0x290 - 0x28c];      // +0x28c..+0x28f
};

DR_I386_SIZE_CHECK(DrSaveBuildingRecordSizeCheck, sizeof(SaveBuildingRecord) == 0x290);
DR_I386_SIZE_CHECK(DrSaveBuildingVisibilityOffsetCheck, offsetof(SaveBuildingRecord, visibilityMaps) == 0x124);
DR_I386_SIZE_CHECK(DrSaveBuildingExplosionOffsetCheck, offsetof(SaveBuildingRecord, explosionId) == 0x144);
DR_I386_SIZE_CHECK(DrSaveBuildingLinksOffsetCheck, offsetof(SaveBuildingRecord, primaryLinks) == 0x16c);
DR_I386_SIZE_CHECK(DrSaveBuildingApListOffsetCheck, offsetof(SaveBuildingRecord, apList) == 0x278);
DR_I386_SIZE_CHECK(DrSaveBuildingQueueOffsetCheck, offsetof(SaveBuildingRecord, queue) == 0x288);

extern "C" {
extern unsigned g_saveFlags;
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
}

static inline void registerUnitId(UnitId *ref) {
    if (g_saveFlags & 2) {
        UnitId_IsValid(ref);
    }
    Save_RegisterPointer(&ref->unit, ref->unit, 0x20);
}

static inline void registerExplosionId(ExplosionId *ref) {
    if (g_saveFlags & 2) {
        if (!ref->explosion || ref->id != ref->explosion->id) {
            ref->id = -1;
            ref->explosion = 0;
        }
    }
    Save_RegisterPointer(&ref->explosion, ref->explosion, 0x0c);
}

static inline void registerVisibilityMaps(SaveBuildingVisibilityMaps *maps) {
    Save_RegisterPointer(&maps->primaryMap, maps->primaryMap, 0x2e);
    Save_RegisterPointer(&maps->secondaryMap, maps->secondaryMap, 0x2e);
}

extern "C" void __fastcall SaveGet_RegisterBuilding(SaveBuildingRecord *building) {
    int i;

    for (i = 0; i < 16; ++i) {
        Save_RegisterPointer(&building->primaryLinks[i].first, building->primaryLinks[i].first, 0x08);
        Save_RegisterPointer(&building->primaryLinks[i].second, building->primaryLinks[i].second, 0x08);
        Save_RegisterPointer(&building->secondaryLinks[i].first, building->secondaryLinks[i].first, 0x08);
        Save_RegisterPointer(&building->secondaryLinks[i].second, building->secondaryLinks[i].second, 0x08);
    }

    for (i = 0; i < 4; ++i) {
        registerUnitId(&building->turretUnits[i]);
    }

    for (i = 0; i < 9; ++i) {
        registerUnitId(&building->teamUnits[i]);
    }

    registerUnitId(&building->associatedUnit);

    Save_RegisterPointer(&building->unitList.head, building->unitList.head, 0x23);
    Save_RegisterPointer(&building->unitList.tail, building->unitList.tail, 0x23);

    registerExplosionId(&building->explosionId);

    Save_RegisterPointer(&building->overviewArea, building->overviewArea, 0x11);
    Save_RegisterPointer(&building->type, building->type, 0x0a);
    Save_RegisterPointer(&building->primaryOverlay, building->primaryOverlay, 0x12);
    Save_RegisterPointer(&building->secondaryOverlay, building->secondaryOverlay, 0x12);
    Save_RegisterPointer(&building->animOverlay, building->animOverlay, 0x12);
    Save_RegisterPointer(&building->extraOverlay, building->extraOverlay, 0x12);
    Save_RegisterPointer(&building->statusOverlay, building->statusOverlay, 0x12);
    Save_RegisterPointer(&building->buildUnitType, building->buildUnitType, 0x24);
    Save_RegisterPointer(&building->builderUnit, building->builderUnit, 0x20);
    Save_RegisterPointer(&building->nextGlobal, building->nextGlobal, 0x08);
    Save_RegisterPointer(&building->nextTeam, building->nextTeam, 0x08);
    Save_RegisterPointer(&building->prevTeam, building->prevTeam, 0x08);
    Save_RegisterPointer(&building->mapgridNext, building->mapgridNext, 0x08);
    Save_RegisterPointer(&building->mapgridPrev, building->mapgridPrev, 0x08);
    registerVisibilityMaps(&building->visibilityMaps);
    Save_RegisterPointer(&building->apList, building->apList, 0x37);
    Save_RegisterPointer(&building->queue, building->queue, 0x35);
}
