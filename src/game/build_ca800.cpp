// Clean-room reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Target span: [0xca800, 0xcaab2) (690 bytes), queue symbol: sub_ca800
// Source unit: Build.c (Game_Assert at lines 788, 861; Game_Report at line 833)
// Semantic symbol: Build_CancelConstruction (@Build_CancelConstruction@4)
//
// Cancels an in-progress building construction (state 2 -> 12) or upgrade
// (state 7 -> 13): transitions state via the inlined Build_SetState helper,
// refreshes overlay settings and construction animation, and inverts the build
// progress timer so the reverse animation/refund runs for the elapsed fraction
// of the building type's buildTime.

#include "game_report.h"
#include "retail_strings.h"
#include "unit_id.h"

struct Overlay;

struct BuildingType {
#ifdef DR_PORT_LP64
    unsigned char unknown00[400]; // LP64: cancelBuildTime @ 400 (building_full.h)
    int buildTime;
    unsigned char unknown158[440 - 404];
    int maxHealth;                // LP64: maxHealth @ 440 (building_full.h)
#else
    unsigned char unknown00[0x154];
    int buildTime; // +0x154
    unsigned char unknown158[0x20];
    int maxHealth; // +0x178
#endif
};

struct Building {
    BuildingType *definition;  // +0x00
    Overlay *primaryOverlay;   // +0x04
    Overlay *secondaryOverlay; // +0x08
    Overlay *animOverlay;      // +0x0c
    Overlay *extraOverlay;     // +0x10
    Overlay *statusOverlay;    // +0x14
    UnitId attachedUnits[5];   // +0x18..+0x3f
    unsigned char unknown40[0x14];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_84_0[8];
#endif
    int state;                 // +0x54
    int buildDuration;         // +0x58
    int buildTimer;            // +0x5c
    unsigned char unknown60[0x08];
    int health;                // +0x68
    unsigned char unknown6c[0xa0];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_1[88];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_2[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_3[8];
#endif
    int statusOverride;        // +0x10c
};

extern "C" {

extern int g_healthLevelLow;
extern int g_healthLevelMedium;

// Externally bound retail .data string symbols (Build.c):
//   0x1fab3c: "b"
//   0x1fab40: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab64: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab88: "Unknown building order"
//   0x1faba0: "b"
//   0x1faba4: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildSetOrderAssertCond[];
extern const char g_buildSetOrderAssertFile[];
extern const char g_buildUnknownOrderFile[];
extern const char g_buildUnknownOrderMsg[];
extern const char g_buildSetTimerAssertCond[];
extern const char g_buildSetTimerAssertFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Unit_RefreshMotion(SquadMember *unit);
void __fastcall Ovl_SetSetting(Overlay *overlay, int setting);
int __fastcall Build_UpdateAnimation(Building *b, int animtype, int mode);
void __fastcall Build_UpdateStatusOverlay(Building *b);
void __fastcall Build_CancelBuildingOrders(Building *b);
void __fastcall Build_RefreshOverlayPalette(Building *b);

static inline void Build_SetState(Building *b, int order) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            788,
            g_buildSetOrderAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetOrderAssertCond,
            "b");
    }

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
    Build_RefreshOverlayPalette(b);

    for (int slot = 0; slot < 4; ++slot) {
        SquadMember *unit = UnitId_GetUnit(&b->attachedUnits[slot]);
        if (unit) {
            Unit_RefreshMotion(unit);
        }
    }
    SquadMember *unit = UnitId_GetUnit(&b->attachedUnits[4]);
    if (unit) {
        Unit_RefreshMotion(unit);
    }
}

static inline void Build_UpdateOverlaySettingInline(Building *building) {
    int maxHealth = building->definition->maxHealth;
    int health = building->health;
    int healthLevel;

    if (maxHealth > 0 && g_healthLevelMedium * maxHealth / 100 >= health) {
        healthLevel = (g_healthLevelLow * maxHealth / 100 >= health) ? 2 : 1;
    } else {
        healthLevel = 0;
    }

    int state = building->state;
    int setting;
    if (state == 2 || state == 12) {
        setting = 0;
    } else if (state == 7 || state == 13) {
        setting = 3;
    } else if (healthLevel == 2) {
        setting = 2;
    } else {
        setting = (state != 3) ? 1 : 0;
    }

    Ovl_SetSetting(building->primaryOverlay, setting);
    Ovl_SetSetting(building->secondaryOverlay, setting);
    if (building->extraOverlay) {
        Ovl_SetSetting(building->extraOverlay, setting);
    }
}

static inline void Build_SetTimer(Building *b, int duration) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            861,
            g_buildSetTimerAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetTimerAssertCond,
            "b");
    }
    b->buildTimer = duration;
    b->buildDuration = duration;
}

void __fastcall Build_CancelConstruction(Building *b) {
    if (b->state == 2 || b->state == 7) {
        if (b->state == 2) {
            Build_SetState(b, 12);
        } else {
            Build_SetState(b, 13);
        }
        Build_UpdateOverlaySettingInline(b);
        Build_UpdateAnimation(b, 0, 1);
        int buildTime = b->definition->buildTime;
        int remaining = buildTime - (b->buildTimer * buildTime) / b->buildDuration;
        Build_SetTimer(b, remaining);
    }
}

}  // extern "C"
