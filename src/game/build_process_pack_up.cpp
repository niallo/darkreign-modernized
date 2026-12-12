#include "dr_types.h"
// Clean-room reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Target span: [0xc73d0, 0xc7544) (372 bytes)
// Queue symbol: @Build_ProcessPackUp@4
// Source unit: Build.c (Game_Assert at line 2621; Game_Error at line 2662).

#include <stddef.h>

#include "game_error.h"
#include "retail_strings.h"
#include "unit_type.h"
#include "unitlist_layout.h"

struct Unit;

struct BuildingPackage {
    int buildingTypeId;     // +0x00
    void *unitHead;         // +0x04
};

struct Unit {
    UnitType *type;                             // +0x00
    unsigned char unknown04[0xe0 - 0x04];       // +0x04..+0xdf



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_0[36];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_1[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_3[8];
#endif
    int health;                                 // +0xe0
    unsigned char unknownE4[0xf8 - 0xe4];       // +0xe4..+0xf7
    BuildingPackage *buildingPackage;           // +0xf8
};

struct UnitListNode {
    int id;                 // +0x00
    Unit *unit;             // +0x04
};

struct BuildingType {
#ifdef DR_PORT_LP64
    unsigned char unknown00[416];               // LP64: transportType at 416 (building_full.h)
#else
    unsigned char unknown00[0x164];             // +0x00..+0x163
#endif
    UnitType *transportType;                    // i386 +0x164, LP64 +416
    unsigned char unknown168[0x178 - 0x168];    // +0x168..+0x177 (16B -> LP64 +440)
    int maxHealth;                              // i386 +0x178, LP64 +440
    unsigned char unknown17c[0x22c - 0x17c];    // +0x17c..+0x22b (176B -> LP64 +620)
    signed int assocOffsetX : 4;                // i386 +0x22c, LP64 +620
    signed int assocOffsetY : 4;
    unsigned int high22c : 24;
    int typeIndex;                              // i386 +0x230, LP64 +624
    unsigned char unknown234[0x2cc - 0x234];
};

struct Building {
    BuildingType *type;                         // +0x00
    unsigned char unknown04[0x50 - 0x04];       // +0x04..+0x4f



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_0[68];
#endif
    int team;                                   // +0x50
    int state;                                  // +0x54
    int timerRemaining;                         // +0x58
    int timerTotal;                             // +0x5c
    int pendingHealth;                          // +0x60
    int pendingCost;                            // +0x64
    int health;                                 // +0x68
    int healthDirty;                            // +0x6c
    int tileX;                                  // +0x70
    int tileY;                                  // +0x74
    unsigned char unknown78[0x90 - 0x78];       // +0x78..+0x8f
    void *packagedUnits;                        // +0x90
    unsigned char unknown94[0x118 - 0x94];      // +0x94..+0x117

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_280_1[76];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_280_2[32];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_280_3[8];
#endif
    UnitList unitList;                          // +0x118
    unsigned char unknown124[0x290 - 0x124];    // +0x124..+0x28f
};

DR_I386_SIZE_CHECK(CheckBuildingPackageSize, sizeof(BuildingPackage) == 0x08);
DR_I386_SIZE_CHECK(CheckBuildingTypeSize, sizeof(BuildingType) == 0x2cc);
DR_I386_SIZE_CHECK(CheckBuildingSize, sizeof(Building) == 0x290);
DR_I386_SIZE_CHECK(CheckUnitPackageOffset, offsetof(Unit, buildingPackage) == 0xf8);

extern "C" {

// Externally bound Build.c diagnostic string literals (see retail_strings.h):
extern const char g_buildPackUpAssertTransportCond[];  // RVA 0x1fb28c: "b->buildingtype->transporttype"
extern const char retail_source_path_001fb2ac[];       // RVA 0x1fb2ac: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char retail_source_path_001fb2d0[];       // RVA 0x1fb2d0: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildPackUpAllocErrorName[];       // RVA 0x1fb2f4: "buildingpackage"

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_Allocate(unsigned size);
int __fastcall UnitInit_CanPlaceAtTile(UnitType *unitType, int tileX, int tileY);
Unit *__fastcall Unit_AtTile(int moveLevel, int tileX, int tileY);
int __fastcall Unit_TryLocalPath(Unit *unit, int flags);
Unit *__fastcall provisional_Unitinit_c_routine_at_0x730c0(
    UnitType *unitType, int team, int id, int tileX, int tileY);
void __fastcall Build_RemoveInstance(Building *b, int releaseOverlay);
int __fastcall UnitList_GetCount(const UnitList *list);
UnitListNode *__fastcall UnitList_GetFirst(UnitList *list);
void __fastcall Build_UnloadGarrisonUnit(Building *b, Unit *unit);

int __fastcall Build_ProcessPackUp(Building *b) {
    if (b->timerTotal <= 0) {
        if (!b->type->transportType) {
            DR_ASSERT_AT(
                2621,
                retail_source_path_001fb2ac,
                g_buildPackUpAssertTransportCond,
                "b->buildingtype->transporttype");
        }

        int spawnX = b->type->assocOffsetX + b->tileX;
        int spawnY = b->type->assocOffsetY + b->tileY;

        if (!UnitInit_CanPlaceAtTile(b->type->transportType, spawnX, spawnY)) {
            Unit *blocking = Unit_AtTile(b->type->transportType->moveLevel, spawnX, spawnY);
            if (blocking) {
                Unit_TryLocalPath(blocking, 0);
            }
            return 0;
        }

        Unit *transport = provisional_Unitinit_c_routine_at_0x730c0(
            b->type->transportType, b->team, -1, spawnX, spawnY);
        if (transport) {
            BuildingPackage *pkg = static_cast<BuildingPackage *>(Game_Allocate(sizeof(BuildingPackage)));
            if (!pkg) {
                g_errorFile = DR_STR(retail_source_path_001fb2d0, "D:\\Dev\\Projects\\DarkReign\\Build.c");
                g_errorLine = 2662;
                Game_Error(3, DR_STR(g_buildPackUpAllocErrorName, "buildingpackage"));
            }

            pkg->buildingTypeId = b->type->typeIndex;
            pkg->unitHead = b->packagedUnits;
            b->packagedUnits = 0;
            transport->buildingPackage = pkg;

            transport->health =
                (((b->health << 8) / b->type->maxHealth) * transport->type->maxHealth + 128) >> 8;

            Build_RemoveInstance(b, 1);
            return 1;
        }
        return 0;
    }

    if (UnitList_GetCount(&b->unitList) > 0) {
        UnitListNode *node = UnitList_GetFirst(&b->unitList);
        if (node) {
            Build_UnloadGarrisonUnit(b, node->unit);
            return 0;
        }
    } else {
        --b->timerTotal;
    }

    return 0;
}

}  // extern "C"
