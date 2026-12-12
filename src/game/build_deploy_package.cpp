#include "dr_types.h"
// Clean-room reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Target span: [0xc7050, 0xc73c2) (882 bytes)
// Queue symbol: @Build_DeployPackage@12
// Source unit: Build.c (Game_Assert at lines 2584-2585; inlined helpers at
//   lines 1694, 1671, 419, 833, 6453, 861).

#include <stddef.h>
#include <string.h>

#include "game_error.h"
#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_id.h"
#include "unit_type.h"

struct Overlay;
struct DeployUnit;

struct BuildingPackage {
    int buildingTypeId;     // +0x00
    DeployUnit *unitHead;   // +0x04
};

struct DeployUnit {
    UnitType *type;                             // +0x00 (LP64: 0)
#ifdef DR_PORT_LP64
    unsigned char unknown04[24 - 8];            // LP64: 8..23
#else
    unsigned char unknown04[0x10 - 0x04];       // +0x04..+0x0f
#endif
    unsigned char teamIndex;                    // i386 +0x10, LP64: 24
#ifdef DR_PORT_LP64
    unsigned char unknown11[296 - 25];          // LP64: 25..295
#else
    unsigned char unknown11[0xe0 - 0x11];       // +0x11..+0xdf
#endif
    int health;                                 // i386 +0xe0, LP64: 296
    unsigned char unknownE4[0xf8 - 0xe4];       // i386 +0xe4..+0xf7, LP64: 300..319
    BuildingPackage *buildingPackage;           // i386 +0xf8, LP64: 320
};

struct BuildingType {
#ifdef DR_PORT_LP64
    unsigned char unknown00[412];               // LP64: unpackTime at 412 (building_full.h)
#else
    unsigned char unknown00[0x160];             // +0x00..+0x15f
#endif
    int unpackTime;                             // i386 +0x160, LP64: 412
#ifdef DR_PORT_LP64
    unsigned char unknown164[440 - 416];        // LP64: 416..439
#else
    unsigned char unknown164[0x178 - 0x164];    // +0x164..+0x177
#endif
    int maxHealth;                              // i386 +0x178, LP64: 440
#ifdef DR_PORT_LP64
    unsigned char unknown17c[816 - 444];        // LP64: sizeof(BuildingType) == 816
#else
    unsigned char unknown17c[0x2cc - 0x17c];    // +0x17c..+0x2cb
#endif
};

struct Building {
    BuildingType *definition;                   // LP64: 0
    Overlay *overlays[3];                       // LP64: 8, 16, 24
    Overlay *extraOverlay;                      // LP64: 32
    Overlay *statusOverlay;                     // LP64: 40
    UnitId attached[5];                         // LP64: 48..127 (5 * 16 = 80)
#ifdef DR_PORT_LP64
    unsigned char unknown40[152 - 128];         // LP64: 128..151
#else
    unsigned char unknown40[0x50 - 0x40];
#endif
    int team;                                   // LP64: 152
    int state;                                  // LP64: 156
    int stateTimer;                             // LP64: 160
    int stateTimerMax;                          // LP64: 164
    int health;                                 // LP64: 168 (pendingHealth)
#ifdef DR_PORT_LP64
    unsigned char unknown64[216 - 172];         // LP64: 172..215
#else
    unsigned char unknown64[0x90 - 0x64];
#endif
    DeployUnit *packagedUnits;                  // LP64: 216 (builderUnit)
#ifdef DR_PORT_LP64
    unsigned char unknown94[460 - 224];         // LP64: 224..459
#else
    unsigned char unknown94[0x10c - 0x94];
#endif
    int statusOverride;                         // LP64: 460
#ifdef DR_PORT_LP64
    unsigned char unknown110[568 - 464];        // LP64: 464..567
#else
    unsigned char unknown110[0x154 - 0x110];
#endif
    Building *nextBuilding;                     // LP64: 568 (nextGlobal)
#ifdef DR_PORT_LP64
    unsigned char unknown158[1168 - 576];       // LP64: sizeof(Building) == 1168
#else
    unsigned char unknown158[0x290 - 0x158];
#endif
};

DR_I386_SIZE_CHECK(CheckBuildingTypeSize, sizeof(BuildingType) == 0x2cc);
DR_I386_SIZE_CHECK(CheckBuildingSize, sizeof(Building) == 0x290);
DR_I386_SIZE_CHECK(CheckBuildingNextOffset, offsetof(Building, nextBuilding) == 0x154);
DR_I386_SIZE_CHECK(CheckUnitPackageOffset, offsetof(DeployUnit, buildingPackage) == 0xf8);

extern "C" {

extern BuildingType *g_gridBuildingTypes;   // RVA 0x31793c
extern int g_viewTeam;                      // RVA 0x34d664
extern Building *g_buildingFreeList;        // RVA 0x1fa900
extern int g_buildingAllocatedCount;        // RVA 0x1fa904

// Externally bound Build.c diagnostic string literals (see retail_strings.h):
extern const char g_buildDeployAssertUnitCond[];     // RVA 0x1fb22c: "u"
extern const char g_buildDeployAssertUnitFile[];     // RVA 0x1fb230: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildDeployAssertPackageCond[];  // RVA 0x1fb254: "u->building_package"
extern const char g_buildDeployAssertPackageFile[];  // RVA 0x1fb268: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildCreateAssertTypeCond[];     // RVA 0x1faec0: "bt"
extern const char g_buildCreateAssertTypeFile[];     // RVA 0x1faec4: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildAllocTypeAssertCond[];      // RVA 0x1fae98: "bt"
extern const char g_buildAllocTypeAssertFile[];      // RVA 0x1fae9c: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildAllocErrorFile[];           // RVA 0x1faa00: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildAllocErrorName[];           // RVA 0x1faa24: "building"
extern const char g_buildUnknownOrderFile[];          // RVA 0x1fab64: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildUnknownOrderMsg[];           // RVA 0x1fab88: "Unknown building order"
extern const char g_buildRefreshAssertCond[];     // RVA 0x1fba48: "b"
extern const char g_buildRefreshAssertFile[];     // RVA 0x1fba4c: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildSetTimerAssertCond[];          // RVA 0x1faba0: "b"
extern const char g_buildSetTimerAssertFile[];          // RVA 0x1faba4: "D:\\Dev\\Projects\\DarkReign\\Build.c"

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_AllocateZeroed(unsigned count, unsigned size);
void __fastcall Build_InitInstance(
    Building *b,
    BuildingType *bt,
    int team,
    int id,
    int tileX,
    int tileY,
    int flags);
void __fastcall Build_UpdateStatusOverlay(Building *b);
void __fastcall Build_CancelBuildingOrders(Building *b);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned state, unsigned palette);
void __fastcall Unit_RefreshMotion(SquadMember *unit);

}  // extern "C"

static inline Building *Build_AllocRecord() {
    Building *b;
    if (g_buildingFreeList) {
        b = g_buildingFreeList;
        g_buildingFreeList = b->nextBuilding;
        memset(b, 0, sizeof(Building));
    } else {
        b = static_cast<Building *>(Game_AllocateZeroed(1, sizeof(Building)));
        if (!b) {
            g_errorFile = DR_STR(g_buildAllocErrorFile, "D:\\Dev\\Projects\\DarkReign\\Build.c");
            g_errorLine = 419;
            Game_Error(3, DR_STR(g_buildAllocErrorName, "building"));
        }
        ++g_buildingAllocatedCount;
    }
    return b;
}

static inline Building *Build_CreateInternal(
    BuildingType *bt,
    int team,
    int id,
    int tileX,
    int tileY,
    int flags) {
    if (!bt) {
        DR_ASSERT_FILE_AT(
            1671,
            g_buildAllocTypeAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildAllocTypeAssertCond,
            "bt");
    }
    Building *b = Build_AllocRecord();
    Build_InitInstance(b, bt, team, id, tileX, tileY, flags);
    return b;
}

static inline Building *Build_Create(BuildingType *bt, int team, int tileX, int tileY, int flags) {
    if (!bt) {
        DR_ASSERT_FILE_AT(
            1694,
            g_buildCreateAssertTypeFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildCreateAssertTypeCond,
            "bt");
    }
    return Build_CreateInternal(bt, team, -1, tileX, tileY, flags);
}

static inline void Build_SetOrder(Building *b, int order) {
    switch (order) {
    case 0:
    case 1:
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        if (b->statusOverride) {
            b->statusOverride = 0;
            Build_UpdateStatusOverlay(b);
        }
        Build_CancelBuildingOrders(b);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    default:
        g_reportFile = DR_STR(g_buildUnknownOrderFile, "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_reportLine = 833;
        Game_Report(1, DR_STR(g_buildUnknownOrderMsg, "Unknown building order"));
        break;
    }
    b->state = order;
    Build_UpdateStatusOverlay(b);
}

static inline void Build_RefreshOverlays(Building *b, unsigned state, unsigned palette) {
    Ovl_SetPaletteMode(b->overlays[0], state, palette);
    Ovl_SetPaletteMode(b->overlays[1], state, palette);
    if (b->overlays[2]) {
        Ovl_SetPaletteMode(b->overlays[2], state, palette);
    }
    if (b->statusOverlay) {
        Ovl_SetPaletteMode(b->statusOverlay, state, palette);
    }
}

static inline void Build_UpdateTeamAppearance(Building *b) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            6453,
            g_buildRefreshAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildRefreshAssertCond,
            "b");
    }
    if (Team_HasMutualRelationship(b->team, g_viewTeam, 4)) {
        switch (b->state) {
        case 9:
        case 10:
            Build_RefreshOverlays(b, 1, 10);
            break;
        default:
            Build_RefreshOverlays(b, 0, g_teamData[b->team].palette);
            break;
        }
    } else {
        Build_RefreshOverlays(b, 0, g_teamData[b->team].palette);
    }

    UnitId *attached = b->attached;
    for (int slot = 0; slot < 4; ++slot) {
        SquadMember *unit = UnitId_GetUnit(&attached[slot]);
        if (unit) {
            Unit_RefreshMotion(unit);
        }
    }
    SquadMember *unit = UnitId_GetUnit(&b->attached[4]);
    if (unit) {
        Unit_RefreshMotion(unit);
    }
}

static inline void Build_SetStateTimer(Building *b, int duration) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            861,
            g_buildSetTimerAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetTimerAssertCond,
            "b");
    }
    b->stateTimerMax = duration;
    b->stateTimer = duration;
}

extern "C" Building *__fastcall Build_DeployPackage(DeployUnit *u, int tileX, int tileY) {
    if (!u) {
        DR_ASSERT_FILE_AT(
            2584,
            g_buildDeployAssertUnitFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildDeployAssertUnitCond,
            "u");
    }
    if (!u->buildingPackage) {
        DR_ASSERT_FILE_AT(
            2585,
            g_buildDeployAssertPackageFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildDeployAssertPackageCond,
            "u->building_package");
    }

    int team = u->teamIndex;
    BuildingType *bt = &g_gridBuildingTypes[u->buildingPackage->buildingTypeId];
    Building *b = Build_Create(bt, team, tileX, tileY, 0);
    if (b) {
        Build_SetOrder(b, 5);
        Build_UpdateTeamAppearance(b);
        Build_SetStateTimer(b, b->definition->unpackTime);
        b->health = (((u->health << 8) / u->type->maxHealth) * b->definition->maxHealth + 128) >> 8;
        b->packagedUnits = u->buildingPackage->unitHead;
        u->buildingPackage->unitHead = 0;
    }
    return b;
}
