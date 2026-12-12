#pragma once

#include "dr_types.h"
#include <stddef.h>

#include "explosion.h"
#include "unit_id.h"
#include "unitlist.h"
#include "unitlist_layout.h"

// Additive full Building / BuildingType layout and provider declarations
// (Build.c, save types BUILDING=0x08 [0x290 B], BUILDINGTYPE=0x0a [0x2cc B],
// MINIBUILDING=0x11 [0x2c B], BUILDINGPACKAGE=0x09 [0x08 B]).
//
// Preserves include/building_id.h and include/unit_state.h untouched so
// existing pinned behavioral callers do not suffer VC4.2 symbol-table hash
// drift.

struct Overlay;

struct BuildingBitmapState {
    unsigned char raw[48];
};

struct BuildingIdSlot {
    void *building;
    int id;
};

struct OverviewArea {
    OverviewArea *prev;            // +0x00
    OverviewArea *next;            // +0x04
    OverviewArea *gridPrev;        // +0x08
    OverviewArea *gridNext;        // +0x0c
    BuildingIdSlot buildingId;     // +0x10
    int tileX;                     // +0x18
    int tileY;                     // +0x1c
    int width;                     // +0x20
    int height;                    // +0x24
    unsigned char team;            // +0x28
    unsigned char pendingAdd;      // +0x29
    unsigned char pendingRemove;   // +0x2a
    unsigned char active;          // +0x2b
};

struct BuildingPackage {
    int buildingTypeId;            // +0x00
    void *unitHead;                // +0x04
};

struct BuildingTurretDef {
    int pixelOffsetX;              // +0x00
    int pixelOffsetY;              // +0x04
    void *unitType;                // +0x08
};

struct BuildingResourceDef {
    int rateFlag;                  // +0x00
    int initialAmount;             // +0x04
    int unknown08[6];              // +0x08..+0x1f
};

struct BuildingType {
    int headerTag;                 // +0x00 (arm64: 0)
    void *buildEffects;            // +0x04 (arm64: 8)
    void *effects;                 // +0x08 (arm64: 16)
    char overlayEffectName[0x34];  // +0x0c (arm64: 24)
    dr_uptr primaryOverlayImage;   // +0x40 (arm64: 80)
    dr_uptr secondaryOverlayImage; // +0x44 (arm64: 88)
    dr_uptr extraOverlayImage;     // +0x48 (arm64: 96)
    dr_uptr destroyedOverlayImage; // +0x4c (arm64: 104)
    int actionIndicators[5];       // +0x50..+0x63 (arm64: 112)
    void *currentSprite;           // +0x64 (arm64: 136)
    int animations[8];             // +0x68..+0x87 (arm64: 144)
    char name[64];                 // +0x88..+0xc7 (arm64: 176)
    char description[64];          // +0xc8..+0x107 (arm64: 240)
    BuildingTurretDef turrets[4];  // +0x108 (arm64: 304, 4 * 16 = 64)
    void *associatedUnitType;      // +0x138 (arm64: 368)
    int defenseMask;               // +0x13c (arm64: 376)
    int powerProduced;             // +0x140 (arm64: 380)
    int powerConsumed;             // +0x144 (arm64: 384)
    int cost;                      // +0x148 (arm64: 388)
    int buildTime;                 // +0x14c (arm64: 392)
    int unknown150;                // +0x150 (arm64: 396)
    int cancelBuildTime;           // +0x154 (arm64: 400)
    int stealTime;                 // +0x158 (arm64: 404)
    int packTime;                  // +0x15c (arm64: 408)
    int unpackTime;                // +0x160 (arm64: 412)
    void *transportType;           // +0x164 (arm64: 416)
    int offTime;                   // +0x168 (arm64: 424)
    int onTime;                    // +0x16c (arm64: 428)
    int teleportRange;             // +0x170 (arm64: 432)
    int hitpointsArg2;             // +0x174 (arm64: 436)
    int maxHealth;                 // +0x178 (arm64: 440)
    int repairCostB;               // +0x17c (arm64: 444)
    int repairCostA;               // +0x180 (arm64: 448)
    BuildingResourceDef resources[5]; // +0x184 (arm64: 452, 5 * 32 = 160)
    unsigned int low224 : 16;      // +0x224 (arm64: 612)
    signed int width : 4;          // +0x224 bits 16..19
    signed int height : 4;         // +0x224 bits 20..23
    unsigned int high224 : 8;      // +0x224 bits 24..31
    signed int overlayOffsetX : 12; // +0x228 (arm64: 616)
    signed int overlayOffsetY : 12; // +0x228 bits 12..23
    unsigned int high228 : 8;      // +0x228 bits 24..31
    signed int assocOffsetX : 4;   // +0x22c (arm64: 620)
    signed int assocOffsetY : 4;   // +0x22c bits 4..7
    unsigned int high22c : 24;     // +0x22c bits 8..31
    int typeIndex;                 // +0x230 (arm64: 624)
    unsigned char visionRange;     // +0x234 (arm64: 628)
    unsigned char unknown235;      // +0x235 (arm64: 629)
    unsigned short req236;         // +0x236 (arm64: 630)
    unsigned short prereqId;       // +0x238 (arm64: 632)
    unsigned char unknown23a[0x27c - 0x23a]; // +0x23a..+0x27b (arm64: 634..699)
    unsigned int flags;            // +0x27c (arm64: 700)
    int forbiddenRange;            // +0x280 (arm64: 704)
    unsigned char unknown284[0x10]; // +0x284..+0x293 (arm64: 708..723)
    BuildingType *decoy;           // +0x294 (arm64: 728)
    BuildingType *original;        // +0x298 (arm64: 736)
    BuildingType *upgradesFrom;    // +0x29c (arm64: 744)
    BuildingType *upgradeType;     // +0x2a0 (arm64: 752)
    void *healthExplosions;        // +0x2a4 (arm64: 760)
    unsigned char deathSfx[0x10];  // +0x2a8..+0x2b7 (arm64: 768..783)
    void *teleportExplosion;       // +0x2b8 (arm64: 784)
    void *msgConstruct;            // +0x2bc (arm64: 792)
    void *msgCharged;              // +0x2c0 (arm64: 800)
    int interfaceA;                // +0x2c4 (arm64: 808)
    int interfaceB;                // +0x2c8 (arm64: 812)
};

struct BuildingResourceSlot {
    int timerState;                // +0x00
    int amount;                    // +0x04
};

struct Building {
    BuildingType *type;            // +0x00
    Overlay *primaryOverlay;       // +0x04
    Overlay *secondaryOverlay;     // +0x08
    Overlay *animOverlay;          // +0x0c
    Overlay *extraOverlay;         // +0x10
    Overlay *statusOverlay;        // +0x14
    UnitId attachedUnits[5];       // +0x18..+0x3f (0..3 turrets, 4 associated; LP64: 48..127)
    dr_uptr unknown40;             // +0x40 (constructingUnitType pointer, LP64: 128..135)
    int unknown44;                 // +0x44 (LP64: 136..139)
    int unknown48;                 // +0x48 (LP64: 140..143)
    int id;                        // +0x4c (LP64: 144..147)


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_1[4];
#endif
    int team;                      // +0x50

    int state;                     // +0x54
    int timerRemaining;            // +0x58
    int timerTotal;                // +0x5c
    int pendingHealth;             // +0x60
    int pendingCost;               // +0x64
    int health;                    // +0x68
    int healthDirty;               // +0x6c
    int tileX;                     // +0x70
    int tileY;                     // +0x74
    int rallyX;                    // +0x78
    int rallyY;                    // +0x7c
    int exitX;                     // +0x80
    int exitY;                     // +0x84
    int unknown88;                 // +0x88
    int unknown8c;                 // +0x8c
    void *builderUnit;             // +0x90 (also packagedUnits when packed)
    unsigned char visionRange;     // +0x94
    unsigned char unknown95[3];    // +0x95..+0x97
    UnitId teamUnits[9];           // +0x98 (9 * 8 = 0x48 -> +0xe0)
    BuildingResourceSlot resources[5]; // +0xe0 (5 * 8 = 0x28 -> +0x108)

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_264_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_264_3[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_264_4[8];
#endif
    int isPrimary;                 // +0x108
    int statusOverride;            // +0x10c
    int unknown110;                // +0x110
    unsigned int flags;            // +0x114
    UnitList unitList;             // +0x118 (0x0c -> +0x124)
    BuildingBitmapState visibilityState; // +0x124 (0x20 -> +0x144; LP64: 48B)
    union {
        struct {
            ExplosionId healthExplosionId;    // +0x144 (LP64: 16B)
            int healthExplosionTriggerHealth; // +0x14c (LP64: +4B)
        };
        unsigned char unknown144[0x18];       // +0x144..+0x153 (LP64: 24B)
    };
    Building *nextGlobal;          // +0x154 (also free-list next when freed)
    Building *prevTeam;            // +0x158
    Building *nextTeam;            // +0x15c
    Building *mapgridPrev;         // +0x160
    Building *mapgridNext;         // +0x164
    OverviewArea *overviewArea;    // +0x168 (arm64: 608)
    unsigned char unknown16c[520]; // +0x16c..+0x273 (includes 2*16*16=512B MapgridBuildingLinks on arm64)
    int upgradePaid;               // +0x274
    unsigned char unknown278[0x28c - 0x278];
    unsigned char unknown28c;      // +0x28c
    unsigned char unknown28d[3];   // +0x28d..+0x28f
};

DR_I386_SIZE_CHECK(DrOverviewAreaSizeCheck, sizeof(OverviewArea) == 0x2c);
DR_I386_SIZE_CHECK(DrBuildingPackageSizeCheck, sizeof(BuildingPackage) == 0x08);
DR_I386_SIZE_CHECK(DrBuildingTypeSizeCheck, sizeof(BuildingType) == 0x2cc);
DR_I386_SIZE_CHECK(DrBuildingSizeCheck, sizeof(Building) == 0x290);
DR_I386_SIZE_CHECK(DrBuildingNextGlobalOffsetCheck, offsetof(Building, nextGlobal) == 0x154);
DR_I386_SIZE_CHECK(DrBuildingUpgradePaidOffsetCheck, offsetof(Building, upgradePaid) == 0x274);
DR_I386_SIZE_CHECK(DrBuildingTypePrereqOffsetCheck, offsetof(BuildingType, prereqId) == 0x238);
DR_I386_SIZE_CHECK(DrBuildingTypeUpgradeOffsetCheck, offsetof(BuildingType, upgradeType) == 0x2a0);

extern "C" {
extern Building *g_buildingFreeList;         // RVA 0x1fa900
extern int g_buildingAllocatedCount;         // RVA 0x1fa904
extern int g_viewTeam;                       // RVA 0x34d664
extern int g_healthLevelLow;                 // RVA 0x34f298
extern int g_healthLevelMedium;              // RVA 0x34f29c

Building *__fastcall Build_StartConstruction(
    BuildingType *bt, int team, int tileX, int tileY);
void __fastcall Build_InitInstance(
    Building *b, BuildingType *bt, int team, int id, int tileX, int tileY, int immediate);
void __fastcall Build_StartUpgrade(Building *b);
void __fastcall Build_UpdateStatusOverlay(Building *b);
void __fastcall Build_SetOverlayPalette(Building *b, unsigned mode, unsigned palette);
void __fastcall Build_CancelBuildingOrders(Building *b);
int __fastcall Build_UpdateAnimation(Building *b, int animType, int mode);
void __fastcall Build_RefreshOverlayPalette(Building *b);

unsigned char __fastcall Prereq_IsEnabled(unsigned short prereqId, int team);
unsigned char __fastcall Prereq_IsAvailable(unsigned short prereqId, int team);
}
