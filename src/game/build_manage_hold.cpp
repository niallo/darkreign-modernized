#include "dr_types.h"
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0xc9750, 0xc9b33) (995 bytes).
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Queue symbol: provisional_sub_c9750
// Semantic symbol: Build_RemoveInstance (@Build_RemoveInstance@8)
// Source unit: Build.c (Game_Assert at lines 3783 'b' and 4277 'bhold';
//   Game_Report at line 3926 'Building lost in space')
//
// Removes a building instance from all active game systems: clears linked
// units, removes or marks pending-removal on its overview area ("minib"),
// unlinks it from the per-team building list and mapgrid, stops any active
// explosion, deducts its power production/consumption and recalculates team
// power ratio, optionally removes building references from unit tables,
// destroys all held and per-team units, notifies AI/AP/prereq/tactics/resource
// subsystems, unlinks from the global building list (reporting if missing),
// removes overlays, turrets, associated unit, builder unit, fog coverage,
// seemap visibility, and terrain overlay effect, optionally returns the slot
// to g_buildingFreeList, and decrements g_buildingCount.

#include <stdio.h>
#include <stdint.h>
#include "building_full.h"
#include "explosion.h"
#include "game_report.h"
#include "retail_strings.h"

namespace BuildRemoveViews {

struct UnitListIterator {
    alignas(8) unsigned char raw[72];
};

struct TeamView {
    unsigned char unknown00[0xd0];
    int powerProduced;             // +0xd0 (TeamData.valueD0)
    int powerConsumed;             // +0xd4 (TeamData.valueD4)
    int unknownD8;                 // +0xd8 (TeamData.valueD8)
    int powerRatio;                // +0xdc (TeamData.valueDC)
    unsigned char unknownE0[48];   // 6 unitListHeads
    Building *buildingListHead;    // +0xe0 + 48
    unsigned char unknownFC[16];   // pad -> total 72 (0x48)
    int side;
    unsigned char unknown110[4];
    unsigned palette;
    unsigned paletteRamp;
    unsigned char unknown11c[4];
    void *globalTrailPtrs[60];
    unsigned char unknown210[0x64];
};

DR_I386_SIZE_CHECK(DrUnitListIteratorSizeCheck, sizeof(UnitListIterator) == 0x40);
DR_I386_SIZE_CHECK(DrTeamViewSizeCheck, sizeof(TeamView) == 0x274);

}  // namespace BuildRemoveViews

using BuildRemoveViews::TeamView;
using BuildRemoveViews::UnitListIterator;

extern "C" {

extern OverviewArea *g_overviewAreaListHead;   // RVA 0x1fa914
extern OverviewArea *g_overviewAreaFreeList;   // RVA 0x1fa918
extern int g_buildingCount;                    // RVA 0x317920
extern Building *g_buildingList;               // RVA 0x31792c
extern unsigned char g_apEnabledFlag;          // RVA 0x34f161
extern TeamView g_teamData[9];                 // RVA 0x3611a0

// Externally bound retail .data string symbols (Build.c):
//   0x1fb3c8: "b"
//   0x1fb3cc: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fb534: "bhold"
//   0x1fb53c: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fb3f0: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fb414: "Building lost in space"
extern const char g_buildRemoveAssertCond[];
extern const char g_buildRemoveAssertFile[];
extern const char g_buildHoldAssertCond[];
extern const char g_buildHoldAssertFile[];
extern const char g_buildLostReportFile[];
extern const char g_buildLostReportMsg[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Build_ClearLinkedUnits(Building *b);              // RVA 0xccd00
void __fastcall provisional_sub_1e180(OverviewArea *area);   // RVA 0x1e180
void __fastcall RemoveBuildingAt(Building *b, int tileX, int tileY); // RVA 0x1e440
int __fastcall ExplosionId_Validate(ExplosionId *id);             // RVA 0x53990
void __fastcall Explosion_RequestStop(ExplosionId *id);           // RVA 0x539d0
void __fastcall Unitmisc_RemoveBuildingRefs(Building *b);         // RVA 0x6dfb0
void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, UnitList *list); // RVA 0x6b7d0
void *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);   // RVA 0x6b7e0
void __fastcall Unit_Destroy(void *unit);                         // RVA 0x735e0
void __fastcall AI_BuildingUpgradeCompleted(Building *b);         // RVA 0x89780
void __fastcall AI_BuildingRemove(Building *b);                   // RVA 0x89810
void __fastcall AI_BuildingRemoveUnderConstruction(Building *b);  // RVA 0x898b0
void __fastcall AI_BuildingRemoveUnderUpgrade(Building *b);       // RVA 0x89920
void __fastcall provisional_sub_35ed0(Building *b);                   // RVA 0x35ed0
void __fastcall Prereq_RemoveUnit(unsigned short prereqId, int team); // RVA 0xc21a0
void __fastcall provisional_sub_11180(int team, int delta);        // RVA 0x11180
void __fastcall UpdateBuilding(Building *b, int dir);             // RVA 0xc44c0
void __fastcall Ovl_Remove(Overlay *overlay);                     // RVA 0x74f30
void __fastcall Fog_RemoveBuildingCoverage(Building *b);          // RVA 0x1cfb0
void __fastcall Seemap_ReleaseVisibility(BuildingBitmapState *state); // RVA 0x573d0
void __fastcall Ovl_RemoveOverlayEffect(const char *name, int tileX, int tileY); // RVA 0x768f0

}  // extern "C"

static inline ExplosionId *Building_ExplosionId(Building *b) {
    return reinterpret_cast<ExplosionId *>(b->unknown144);
}

static inline void Build_DestroyHeldUnits(Building *bhold) {
    UnitListIterator iter;
    void *unit;
    int i;

    if (reinterpret_cast<unsigned long>(bhold) == 0) {
        DR_ASSERT_FILE_AT(
            4277,
            g_buildHoldAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildHoldAssertCond,
            "bhold");
    }

    provisional_sub_6b7d0(&iter, &bhold->unitList);
    while ((unit = provisional_Iterate_06b7e0(&iter)) != 0) {
        Unit_Destroy(unit);
    }

    for (i = 0; i < 9; ++i) {
        unit = UnitId_GetUnit(&bhold->teamUnits[i]);
        if (unit) {
            Unit_Destroy(unit);
        }
    }
}

extern "C" void __fastcall Build_RemoveInstance(Building *b, int freeSlot) {
    BuildingType *type;
    OverviewArea *area;
    Building *curr;
    Building *prev;
    int i;

    if (!b) {
        DR_ASSERT_FILE_AT(
            3783,
            g_buildRemoveAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildRemoveAssertCond,
            "b");
    }

    Build_ClearLinkedUnits(b);

    type = b->type;
    area = b->overviewArea;
    if (area->pendingAdd) {
        area->pendingRemove = 1;
    } else {
        if (area->prev) {
            area->prev->next = area->next;
        } else {
            g_overviewAreaListHead = area->next;
        }
        if (area->next) {
            area->next->prev = area->prev;
        }
        provisional_sub_1e180(area);
        area->prev = 0;
        area->next = g_overviewAreaFreeList;
        if (area->next) {
            area->next->prev = area;
        }
        g_overviewAreaFreeList = area;
    }

    if (b->nextTeam) {
        b->nextTeam->prevTeam = b->prevTeam;
    }
    if (b->prevTeam) {
        b->prevTeam->nextTeam = b->nextTeam;
    } else {
        g_teamData[b->team].buildingListHead = b->nextTeam;
    }

    RemoveBuildingAt(b, b->tileX, b->tileY);

    if (ExplosionId_Validate(Building_ExplosionId(b))) {
        Explosion_RequestStop(Building_ExplosionId(b));
    }

    g_teamData[b->team].powerProduced -= type->powerProduced;
    g_teamData[b->team].powerConsumed -= type->powerConsumed;
    if (g_teamData[b->team].powerConsumed != 0) {
        g_teamData[b->team].powerRatio =
            (g_teamData[b->team].powerProduced * 100) / g_teamData[b->team].powerConsumed;
    } else {
        g_teamData[b->team].powerRatio = 0;
    }

    if (freeSlot) {
        Unitmisc_RemoveBuildingRefs(b);
    }

    Build_DestroyHeldUnits(b);

    if (b->flags & 1) {
        if (b->state != 7) {
            AI_BuildingRemove(b);
        } else if (b->upgradePaid) {
            AI_BuildingUpgradeCompleted(b);
        } else {
            AI_BuildingRemoveUnderUpgrade(b);
        }

        if (g_apEnabledFlag) {
            provisional_sub_35ed0(b);
        }

        if (!(b->flags & 2)) {
            Prereq_RemoveUnit(type->prereqId, b->team);
            if (type->flags & 0x800) {
                provisional_sub_11180(b->team, -1);
            }
            UpdateBuilding(b, -1);
        }
    } else {
        AI_BuildingRemoveUnderConstruction(b);
    }

    curr = g_buildingList;
    prev = 0;
    while (curr && curr != b) {
        prev = curr;
        curr = curr->nextGlobal;
    }

    if (curr) {
        if (prev) {
            prev->nextGlobal = b->nextGlobal;
        } else {
            g_buildingList = b->nextGlobal;
        }

        Ovl_Remove(b->primaryOverlay);
        Ovl_Remove(b->secondaryOverlay);
        if (b->extraOverlay) {
            Ovl_Remove(b->extraOverlay);
        }
        if (b->statusOverlay) {
            Ovl_Remove(b->statusOverlay);
        }
        if (b->animOverlay) {
            Ovl_Remove(b->animOverlay);
        }

        for (i = 0; i < 4; ++i) {
            if (UnitId_IsValid(&b->attachedUnits[i])) {
                Unit_Destroy(UnitId_GetUnit(&b->attachedUnits[i]));
            }
        }

        if (type->flags & 0x400) {
            if (UnitId_IsValid(&b->attachedUnits[4])) {
                Unit_Destroy(UnitId_GetUnit(&b->attachedUnits[4]));
            }
        }

        if (b->builderUnit) {
            Unit_Destroy(b->builderUnit);
            b->builderUnit = 0;
        }

        Fog_RemoveBuildingCoverage(b);
        Seemap_ReleaseVisibility(&b->visibilityState);
        Ovl_RemoveOverlayEffect(type->overlayEffectName, b->tileX, b->tileY);

        if (freeSlot) {
            b->id = -1;
            b->nextGlobal = g_buildingFreeList;
            g_buildingFreeList = b;
        }
    } else {
        g_reportFile = DR_STR(g_buildLostReportFile, "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_reportLine = 3926;
        Game_Report(1, DR_STR(g_buildLostReportMsg, "Building lost in space"));
    }

    --g_buildingCount;
}
