#include <stddef.h>
#include <string.h>
#include "aibuild_team_lp64.h"
#include "dr_types.h"
#include "linklist.h"
#include "retail_strings.h"

extern "C" {

// ---------------------------------------------------------------------------
// External retail functions and globals (reusing existing bindings/claims)
// ---------------------------------------------------------------------------

// Unit 1 (0x3c3e0): _dr_dup_Grid_ReloadBuildingSprites
void __fastcall Textfile_ReloadSprite(void *sprite); // RVA 0x4b60

struct GridBuildingTypeRecord {
    unsigned char pad00[0x40];
    void *spritePrimary;   // +0x40
    void *spriteSecondary; // +0x44
    void *spriteOptional;  // +0x48
    void *spriteExtra;     // +0x4c
    unsigned char pad50[0x2cc - 0x50];
};

extern int g_gridBuildingTypeCount;                   // RVA 0x31791c
extern GridBuildingTypeRecord *g_gridBuildingTypes;   // RVA 0x31793c
extern unsigned char g_gridReloadProgressContext[];   // RVA 0x1d3dec

// Unit 2 (0x405b0): Mlstring_FreeAllTables
void __fastcall Game_FreeSlot(void **slot); // RVA 0x262e0

struct MlstringTable {
    unsigned char pad00[0x08];
    void *entries;      // +0x08
    void *textBuffer;   // +0x0c
    MlstringTable *next;// +0x10
};

extern MlstringTable *g_mlstringTables; // RVA 0x21a668

// Unit 3 (0x4a6c0): AiBuild_ReportUnassignedCommandCenters
void __cdecl Game_Report(int flags, const char *fmt, ...); // RVA 0x61c90

extern const char *g_reportFile; // RVA 0x327608
extern int g_reportLine;         // RVA 0x32772c
extern char g_aibuildUnassignedCCTeamFmt[]; // RVA 0x1d7630
extern char g_aibuildUnassignedCCItemFmt[]; // RVA 0x1d7670
extern char g_aibuildSourcePathA[];         // RVA 0x1d760c (retail_source_path_001d760c)
extern char g_aibuildSourcePathB[];         // RVA 0x1d764c (retail_source_path_001d764c)

struct AiBuildQueueEntry {
    int typeId;   // +0x00
    int x;        // +0x04
    int y;        // +0x08
    int paramA;   // +0x0c
    dr_iptr paramB; // +0x10 (8B on LP64, matching AibuildRequest::sourceNodes)
    int paramC;   // +0x14 (LP64: +0x18)
};

struct AiBuildTeam {
    int teamId;                         // +0x000
    unsigned char pad004[AITEAM_LP64_UNASSIGNED_CCS - 4];
    LinkList unassignedCCList;          // +0x288 (LP64: 648)
    unsigned char pad294[AITEAM_LP64_REQUEST_COUNT - (AITEAM_LP64_UNASSIGNED_CCS + sizeof(LinkList))];
    int buildQueueCount;                // +0x2f4 (LP64: 856)
    int buildQueuePad;                  // +0x2f8 (LP64: 860)
    AiBuildQueueEntry buildQueue[40];   // +0x2fc (LP64: 864, stride 32)
};
#ifdef DR_PORT_LP64
static_assert(sizeof(AiBuildQueueEntry) == 32, "LP64 AiBuildQueueEntry size");
static_assert(offsetof(AiBuildTeam, unassignedCCList) == AITEAM_LP64_UNASSIGNED_CCS, "LP64 unassignedCCList");
static_assert(offsetof(AiBuildTeam, buildQueueCount) == AITEAM_LP64_REQUEST_COUNT, "LP64 buildQueueCount");
static_assert(offsetof(AiBuildTeam, buildQueue) == AITEAM_LP64_REQUESTS, "LP64 buildQueue");
#endif

// Unit 4 (0x4af30): Aibuild_UnassignTransportsForBuildingThunk
void __fastcall Aibuild_UnassignTransportsForBuilding(void *building); // RVA 0x4ac00

// Units 5 & 6 (0x4af40, 0x4af70): AIBuild_ClearReservations, _dr_dup_AIBuild_ReserveArea
struct BuildReservationRect {
    short minX;
    short minY;
    short maxX;
    short maxY;
};

extern unsigned char g_buildReservationUsed[10][32];       // RVA 0x21ab88
extern BuildReservationRect g_buildReservations[10][32];   // RVA 0x21acd0

// Unit 8 (0x506d0): WeaponType_Find
struct WeaponRecord {
    char name[1]; // +0x00 NUL-terminated weapon name
};

extern int weaponCount;                 // RVA 0x1d9624
WeaponRecord *weaponRecords[128] = {};   // RVA 0x21b5d0

// ---------------------------------------------------------------------------
// Unit 1: RVA 0x3c3e0 (108 B), retail symbol @meterrain_helper_04@4
// ---------------------------------------------------------------------------
void __fastcall _dr_dup_Grid_ReloadBuildingSprites(void (__fastcall *progressCallback)(void *)) {
    int i;
    for (i = 0; i < g_gridBuildingTypeCount; ++i) {
        Textfile_ReloadSprite(g_gridBuildingTypes[i].spriteSecondary);
        Textfile_ReloadSprite(g_gridBuildingTypes[i].spritePrimary);
        Textfile_ReloadSprite(g_gridBuildingTypes[i].spriteExtra);
        if (g_gridBuildingTypes[i].spriteOptional != 0) {
            Textfile_ReloadSprite(g_gridBuildingTypes[i].spriteOptional);
        }
        if (progressCallback != 0) {
            progressCallback(g_gridReloadProgressContext);
        }
    }
}

// ---------------------------------------------------------------------------
// Unit 2: RVA 0x405b0 (91 B), retail symbol @provisional_sub_405b0@0
// ---------------------------------------------------------------------------
void __fastcall Mlstring_FreeAllTables(void) {
    while (g_mlstringTables != 0) {
        MlstringTable *table = g_mlstringTables;
        g_mlstringTables = table->next;
        if (table->entries != 0) {
            Game_FreeSlot(&table->entries);
        }
        if (table->textBuffer != 0) {
            Game_FreeSlot(&table->textBuffer);
        }
        Game_FreeSlot((void **)&table);
    }
}

// ---------------------------------------------------------------------------
// Unit 3: RVA 0x4a6c0 (122 B), retail symbol provisional_sub_4a6c0
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Unit 4: RVA 0x4af30 (5 B), retail symbol @Aibuild_UnassignTransportsForBuildingThunk@4
// ---------------------------------------------------------------------------
void __fastcall Aibuild_UnassignTransportsForBuildingThunk(void *building) {
    Aibuild_UnassignTransportsForBuilding(building);
}

// ---------------------------------------------------------------------------
// Unit 5: RVA 0x4af40 (22 B), retail symbol @AIBuild_ClearReservations@4
// ---------------------------------------------------------------------------
void __fastcall AIBuild_ClearReservations(int teamIndex) {
    memset(g_buildReservationUsed[teamIndex], 0, 32);
}

// ---------------------------------------------------------------------------
// Unit 6: RVA 0x4af70 (128 B), retail symbol @_dr_dup_AIBuild_ReserveArea@20
// ---------------------------------------------------------------------------
int __fastcall _dr_dup_AIBuild_ReserveArea(int teamIndex, int minX, int minY, int maxX, int maxY) {
    int slot = 0;
    while (slot < 32 && g_buildReservationUsed[teamIndex][slot] != 0) {
        ++slot;
    }
    if (slot >= 32) {
        return -1;
    }
    g_buildReservations[teamIndex][slot].minX = (short)minX;
    g_buildReservations[teamIndex][slot].minY = (short)minY;
    g_buildReservationUsed[teamIndex][slot] = 1;
    g_buildReservations[teamIndex][slot].maxX = (short)maxX;
    g_buildReservations[teamIndex][slot].maxY = (short)maxY;
    return slot;
}

// ---------------------------------------------------------------------------
// Unit 7: RVA 0x4b5e0 (88 B), retail symbol @sub_4b5e0@28
// ---------------------------------------------------------------------------
void __fastcall AIBuild_AddBuildQueueEntry(
    AiBuildTeam *team,
    int x,
    int y,
    int typeId,
    int paramA,
    int paramB,
    int paramC
) {
    int idx = team->buildQueueCount;
    if (idx == 40) {
        return;
    }
    team->buildQueue[idx].x = x;
    team->buildQueue[idx].y = y;
    team->buildQueue[idx].typeId = typeId;
    team->buildQueue[idx].paramA = paramA;
    team->buildQueue[idx].paramB = paramB;
    team->buildQueue[idx].paramC = paramC;
    team->buildQueueCount++;
}

// ---------------------------------------------------------------------------
// Unit 8: RVA 0x506d0 (93 B), retail symbol @WeaponType_Find@4
// ---------------------------------------------------------------------------
WeaponRecord * __fastcall WeaponType_Find(const char *name) {
    int i;
    for (i = 0; i < weaponCount; ++i) {
        if (strcmp(name, weaponRecords[i]->name) == 0) {
            return weaponRecords[i];
        }
    }
    return 0;
}

} // extern "C"
