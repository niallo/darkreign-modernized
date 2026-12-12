#include "dr_types.h"
// Clean-room preservation reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Target span: [0xc4f40, 0xc5479) (1337 bytes), queue symbol: @Build_InitInstance@28
// Source unit: Build.c (Game_Assert at lines 861 and 4855)
//
// Initializes a newly allocated building instance: computes initial vision
// range, updates team power production/consumption/ratio, creates primary,
// secondary, and optional extra overlays, assigns or reserves the building ID,
// computes clamped rally/exit coordinates, clears unit/timer/flag state,
// applies the building's overlay terrain effect, links the building into the
// global, per-team, and mapgrid lists, initializes seemap visibility and fog
// coverage, allocates and registers the overview-area ("minib") node, clears
// per-team unit slots, reserves IDs for associated/turret units, and either
// immediately completes construction or initializes the construction timer
// and animation.

#include "retail_strings.h"
#include "unit_id.h"
#include "unitlist.h"
#include "unitlist_layout.h"

struct BitmapState {
    unsigned char raw[48];
};

// C++ linkage matches retail ?Seemap_InitializeVisibility@@YIXPAUBitmapState@@@Z (RVA 0x57270).
void __fastcall Seemap_InitializeVisibility(BitmapState *state);

namespace BuildInitViews {

struct Overlay;
struct Building;

struct BuildIdSlot {
    void *building;
    int id;
};

struct OverviewArea {
    OverviewArea *prev;            // +0x00
    OverviewArea *next;            // +0x04
    OverviewArea *gridPrev;        // +0x08
    OverviewArea *gridNext;        // +0x0c
    BuildIdSlot buildingId;        // +0x10
    int tileX;                     // +0x18
    int tileY;                     // +0x1c
    int width;                     // +0x20
    int height;                    // +0x24
    unsigned char team;            // +0x28
    unsigned char pendingAdd;      // +0x29
    unsigned char pendingRemove;   // +0x2a
    unsigned char active;          // +0x2b
};

struct TurretDef {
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
    int headerTag;                 // 0
    void *buildEffects;            // 8
    void *effects;                 // 16
    char overlayEffectName[0x34];  // 24
    dr_uptr primaryOverlayImage;   // 80
    dr_uptr secondaryOverlayImage; // 88
    dr_uptr extraOverlayImage;     // 96
    dr_uptr destroyedOverlayImage; // 104
    unsigned char unknown50[304 - 112];
    TurretDef turrets[4];          // 304 (4 * 16 = 64 -> 368)
    void *associatedUnitType;      // 368
    int unknown13c;                // 376
    int powerProduced;             // 380
    int powerConsumed;             // 384
    int unknown148;                // 388
    int buildTime;                 // 392
    unsigned char unknown150[440 - 396];
    int maxHealth;                 // 440
    unsigned char unknown17c[0x08];
    BuildingResourceDef resources[5]; // 452 (5 * 32 = 160 -> 612)
    unsigned int low224 : 16;      // 612
    signed int width : 4;
    signed int height : 4;
    unsigned int high224 : 8;
    signed int overlayOffsetX : 12; // 616
    signed int overlayOffsetY : 12;
    unsigned int high228 : 8;
    signed int assocOffsetX : 4;   // 620
    signed int assocOffsetY : 4;
    unsigned int high22c : 24;
    int unknown230;                // 624
    unsigned char visionRange;     // 628
    unsigned char unknown235[700 - 629];
    unsigned int flags;            // 700
    unsigned char unknown280[816 - 704];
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
    UnitId turretUnits[4];         // +0x18 (4 * 8 = 0x20 -> +0x38)
    UnitId associatedUnit;         // +0x38
    dr_uptr unknown40;             // +0x40 (LP64: 128..135)
    int unknown44;                 // +0x44 (LP64: 136..139)
    int unknown48;                 // +0x48 (LP64: 140..143)
    int id;                        // +0x4c (LP64: 144..147)
    unsigned char _dr_lp64_align_80[4];
    int team;                      // +0x50
    int state;                     // +0x54
    int timerTotal;                // +0x58
    int timerRemaining;            // +0x5c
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
    void *builderUnit;             // +0x90
    unsigned char visionRange;     // +0x94
    unsigned char unknown95[3];    // +0x95..+0x97
    UnitId teamUnits[9];           // +0x98 (9 * 8 = 0x48 -> +0xe0)
    BuildingResourceSlot resources[5]; // +0xe0 (5 * 8 = 0x28 -> +0x108)
    unsigned char _dr_lp64_align_264[40];
    int isPrimary;                 // +0x108
    int statusOverride;            // +0x10c
    int unknown110;                // +0x110
    unsigned int flags;            // +0x114
    UnitList unitList;             // +0x118 (0x0c -> +0x124)
    BitmapState visibilityState;   // +0x124 (48B)
    unsigned char unknown144[0x10]; // +0x144..+0x153
    unsigned char _dr_lp64_align_340[8];
    Building *nextGlobal;          // +0x154
    Building *prevTeam;            // +0x158
    Building *nextTeam;            // +0x15c
    Building *mapgridPrev;         // +0x160
    Building *mapgridNext;         // +0x164
    OverviewArea *overviewArea;    // +0x168
    unsigned char unknown16c[0x28c - 0x16c];
    unsigned char unknown28c;      // +0x28c
};

struct TeamView {
    unsigned char unknown00[0xd0];
    int powerProduced;             // +0xd0 (TeamData.valueD0)
    int powerConsumed;             // +0xd4 (TeamData.valueD4)
    int unknownD8;                 // +0xd8 (TeamData.valueD8)
    int powerRatio;                // +0xdc (TeamData.valueDC)
    unsigned char unknownE0[48];   // 6 unitListHeads
    Building *buildingListHead;    // +0xe0 + 48
    unsigned char unknownFC[16];   // pad + unitCount -> total 72 (0x48)
    int side;
    unsigned char unknown110[4];
    unsigned palette;
    unsigned paletteRamp;
    unsigned char unknown11c[4];
    void *globalTrailPtrs[60];
    unsigned char unknown210[0x64];
};

DR_I386_SIZE_CHECK(OverviewAreaSizeCheck, sizeof(OverviewArea) == 0x2c);
DR_I386_SIZE_CHECK(TeamViewSizeCheck, sizeof(TeamView) == 0x274);

extern "C" {

extern int g_mapWidth;                         // RVA 0x1e5a7c
extern int g_mapHeight;                        // RVA 0x1e5a80
extern OverviewArea *g_overviewAreaListHead;   // RVA 0x1fa914
extern OverviewArea *g_overviewAreaFreeList;   // RVA 0x1fa918
extern int g_buildingCount;                    // RVA 0x317920 (legacy binding _data_317920)
extern Building *g_buildingList;               // RVA 0x31792c
extern unsigned char g_mapEditorActive;        // RVA 0x34f171 (legacy binding _slot_34f171)
extern TeamView g_teamData[9];                 // RVA 0x3611a0

// Externally bound retail .data string symbols (Build.c):
//   0x1fb66c: "minib"
//   0x1fb674: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1faba0: "b"
//   0x1faba4: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildMinibAssertCond[];
extern const char g_buildMinibAssertFile[];
extern const char g_buildSetTimerAssertCond[];
extern const char g_buildSetTimerAssertFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_Allocate(unsigned int size);
void __fastcall UnitId_Clear(UnitId *uid);
void __fastcall provisional_sub_64070(BuildIdSlot *slot, Building *building);
int __fastcall Part_AllocateId(void);
int __fastcall Part_ReserveId(int id);                         // RVA 0x6c190 (legacy @provisional_6c190@4)
Overlay *__fastcall Ovl_CreateAtTile(int type, int id, unsigned palette, int layer,
                                     dr_uptr image, int offsetX, int offsetY,
                                     int tileX, int tileY);
void __fastcall Ovl_SetSetting(Overlay *overlay, int setting);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned mode, unsigned palette);
int __fastcall Ovl_ApplyOverlayEffect(const char *name, int tileX, int tileY);
void __fastcall AddBuildingAt(Building *building, int tileX, int tileY);
void __fastcall Fog_RemoveBuildingCoverage(Building *building);
void __fastcall Fog_AddBuildingCoverage(Building *building);
void __fastcall provisional_insert_1e0d0(OverviewArea *area); // RVA 0x1e0d0 (legacy @provisional_insert_1e0d0@4)
void __fastcall Build_CompleteConstruction(Building *building);
int __fastcall Build_UpdateAnimation(Building *building, int animType, int mode);

}  // extern "C"

static inline void Build_SetTimerInline(Building *b, int duration) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            861,
            g_buildSetTimerAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetTimerAssertCond,
            "b");
    }
    b->timerRemaining = duration;
    b->timerTotal = duration;
}

extern "C" void __fastcall Build_InitInstance(
    Building *b,
    BuildingType *type,
    int team,
    int id,
    int tileX,
    int tileY,
    int instantComplete)
{
    int offsetX = type->overlayOffsetX;
    int offsetY = type->overlayOffsetY;

    if (!instantComplete && (type->flags & 0x1000)) {
        int range = type->width / 2;
        if (range <= 3) {
            range = 3;
        }
        b->visionRange = (unsigned char)range;
    } else {
        b->visionRange = type->visionRange;
    }

    g_teamData[team].powerProduced += type->powerProduced;
    g_teamData[team].powerConsumed += type->powerConsumed;
    if (g_teamData[team].powerConsumed != 0) {
        g_teamData[team].powerRatio =
            (g_teamData[team].powerProduced * 100) / g_teamData[team].powerConsumed;
    } else {
        g_teamData[team].powerRatio = 0;
    }

    b->primaryOverlay = Ovl_CreateAtTile(
        -1, -1, g_teamData[team].palette, 1,
        type->primaryOverlayImage, offsetX, offsetY, tileX, tileY);
    Ovl_SetSetting(b->primaryOverlay, 0);

    b->secondaryOverlay = Ovl_CreateAtTile(
        -1, -1, g_teamData[team].palette, 3,
        type->secondaryOverlayImage, offsetX, offsetY, tileX, tileY);
    Ovl_SetSetting(b->secondaryOverlay, 0);

    b->extraOverlay = 0;
    if (type->extraOverlayImage) {
        b->extraOverlay = Ovl_CreateAtTile(
            -1, -1, g_teamData[team].palette, 3,
            type->extraOverlayImage, offsetX, offsetY, tileX, tileY);
        Ovl_SetSetting(b->extraOverlay, 0);
        if (b->extraOverlay) {
            Ovl_SetPaletteMode(b->extraOverlay, 2, 0x30);
        }
    }

    b->animOverlay = 0;
    b->statusOverlay = 0;
    b->unknown48 = -1;
    b->unknown44 = -1;

    if (id == -1) {
        b->id = Part_AllocateId();
    } else {
        Part_ReserveId(id);
        b->id = id;
    }

    b->type = type;
    b->team = team;
    b->tileX = tileX;
    b->state = 2;
    b->tileY = tileY;

    b->rallyX = tileX + type->assocOffsetX;
    if (b->rallyX >= g_mapWidth) {
        b->rallyX = tileX;
    }
    if (b->rallyX < 1) {
        b->rallyX = 1;
    }

    b->rallyY = tileY + type->assocOffsetY + 3;
    if (b->rallyY >= g_mapHeight) {
        b->rallyY = tileY - 3;
    }
    if (b->rallyY < 1) {
        b->rallyY = 1;
    }

    b->exitX = tileX + type->assocOffsetX + 5;
    if (b->exitX >= g_mapWidth) {
        b->exitX = tileX - 5;
    }
    if (b->exitX < 1) {
        b->exitX = 1;
    }

    b->exitY = tileY + type->assocOffsetY;
    if (b->exitY >= g_mapHeight) {
        b->exitY = tileY;
    }
    if (b->exitY < 1) {
        b->exitY = 1;
    }

    b->builderUnit = 0;
    b->flags &= ~1u;
    b->isPrimary = 0;
    b->flags &= ~4u;
    b->statusOverride = 0;
    b->unknown110 = 0;
    b->timerRemaining = 0;
    b->unknown88 = -1;
    b->unknown8c = -1;
    b->timerTotal = 0;
    UnitId_Clear(&b->associatedUnit);

    b->health = 0;
    b->pendingHealth = type->maxHealth;
    b->flags &= ~8u;
    b->pendingCost = 0;
    b->unknown28c = 0;
    UnitList_Init(&b->unitList);

    b->healthDirty = -1;
    Ovl_ApplyOverlayEffect(type->overlayEffectName, tileX, tileY);

    if (!(type->flags & 0x100) && !g_mapEditorActive) {
        for (int i = 0; i < 5; ++i) {
            if (type->resources[i].rateFlag > 0) {
                break;
            }
        }
    }

    b->nextGlobal = g_buildingList;
    g_buildingList = b;

    b->prevTeam = 0;
    b->nextTeam = g_teamData[team].buildingListHead;
    g_teamData[team].buildingListHead = b;
    if (b->nextTeam) {
        b->nextTeam->prevTeam = b;
    }

    b->mapgridNext = 0;
    b->mapgridPrev = 0;
    AddBuildingAt(b, b->tileX, b->tileY);

    Seemap_InitializeVisibility(&b->visibilityState);
    Fog_RemoveBuildingCoverage(b);
    Fog_AddBuildingCoverage(b);

    OverviewArea *minib;
    if (g_overviewAreaFreeList) {
        minib = g_overviewAreaFreeList;
        g_overviewAreaFreeList = minib->next;
        if (g_overviewAreaFreeList) {
            g_overviewAreaFreeList->prev = 0;
        }
    } else {
        minib = (OverviewArea *)Game_Allocate(sizeof(OverviewArea));
        if (!minib) {
            DR_ASSERT_FILE_AT(
                4855,
                g_buildMinibAssertFile,
                "D:\\Dev\\Projects\\DarkReign\\Build.c",
                g_buildMinibAssertCond,
                "minib");
        }
    }

    provisional_sub_64070(&minib->buildingId, b);
    minib->tileX = b->tileX;
    minib->tileY = b->tileY;
    minib->width = b->type->width;
    minib->height = b->type->height;
    minib->team = (unsigned char)b->team;
    minib->pendingAdd = 1;
    minib->pendingRemove = 0;
    minib->active = 0;

    minib->prev = 0;
    OverviewArea *oldHead = g_overviewAreaListHead;
    minib->next = oldHead;
    if (oldHead) {
        oldHead->prev = minib;
    }
    g_overviewAreaListHead = minib;
    provisional_insert_1e0d0(minib);

    b->overviewArea = minib;
    ++g_buildingCount;

    for (int i = 0; i < 9; ++i) {
        UnitId_Clear(&b->teamUnits[i]);
    }

    int extraIds = 0;
    if (b->type->associatedUnitType) {
        extraIds = 1;
    }
    for (int t = 0; t < 4; ++t) {
        if (b->type->turrets[t].unitType) {
            ++extraIds;
        }
    }
    Part_ReserveId(b->id + extraIds);

    if (instantComplete) {
        Build_CompleteConstruction(b);
    } else {
        Build_SetTimerInline(b, type->buildTime);
        Build_UpdateAnimation(b, 0, 1);
    }
}

}  // namespace BuildInitViews
