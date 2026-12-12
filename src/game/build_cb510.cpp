// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xcb510, 0xcb876) (870 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Build.c (Game_Assert at line 5070,
// plus inlined Build.c helpers at lines 518, 788/833, 861, and 6453).
// Queue provenance: sub_cb510. Semantic name: Build_TogglePower.

#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit.h"
#include "unit_id.h"
#include "unit_type.h"

struct Overlay;

struct BuildingPowerDefinition {
#ifdef DR_PORT_LP64
    unsigned char unknown00[424];   // BuildingType::offTime on LP64
#else
    unsigned char unknown00[0x168];
#endif
    int offTime;                    // i386 +0x168, LP64 +424
    int onTime;                     // i386 +0x16c, LP64 +428
    unsigned char unknown170[0x1d8 - 0x170];
    int powerNeed;                  // i386 +0x1d8, LP64 +536 (resources[2].unknown08[3])
    int unknown1dc;                 // i386 +0x1dc, LP64 +540
    int powerSupply;                // i386 +0x1e0, LP64 +544 (resources[2].unknown08[5])
};

struct BuildingPowerView {
    BuildingPowerDefinition *definition; // +0x00
    Overlay *groundOverlay;              // +0x04
    Overlay *baseOverlay;                // +0x08
    Overlay *animOverlay;                // +0x0c
    unsigned char unknown10[0x04];       // +0x10
    Overlay *statusOverlay;              // +0x14
    UnitId attachedUnits[4];             // +0x18..+0x37
    UnitId primaryUnit;                  // +0x38..+0x3f
    unsigned char unknown40[0x10];       // +0x40..+0x4f



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_0[8];
#endif
    int team;                            // +0x50
    int state;                           // +0x54
    int stateTimer;                      // +0x58
    int stateTimerMax;                   // +0x5c
    unsigned char unknown60[0xac];       // +0x60..+0x10b

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_1[88];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_2[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_3[8];
#endif
    int statusOverride;                  // +0x10c
};

extern "C" {

extern int g_viewTeam;

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Build_UpdateStatusOverlay(BuildingPowerView *b);
void __fastcall Build_SetOverlayPalette(BuildingPowerView *b, unsigned mode, unsigned palette);
void __fastcall Build_CancelBuildingOrders(BuildingPowerView *b);
void __fastcall Build_RefreshOverlayPalette(BuildingPowerView *b);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned mode, unsigned palette);
void __fastcall Unit_RefreshMotion(SquadMember *unit);
void __fastcall provisional_Unitact_c_routine_at_0xa1fa0(SquadMember *unit);

// Externally bound retail .data string symbols:
//   0x1fb6dc: "b"
//   0x1fb6e0: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1faba0: "b"
//   0x1faba4: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab3c: "b"
//   0x1fab40: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab64: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab88: "Unknown building order"
//   0x1fba48: "b"
//   0x1fba4c: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1faa30: "b"
//   0x1faa34: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildTogglePowerAssertCond[];
extern const char g_buildTogglePowerAssertFile[];
extern const char g_buildSetTimerAssertCond[];
extern const char g_buildSetTimerAssertFile[];
extern const char g_buildSetOrderAssertCond[];
extern const char g_buildSetOrderAssertFile[];
extern const char g_buildUnknownOrderFile[];
extern const char g_buildUnknownOrderMsg[];
extern const char g_buildRefreshAssertCond[];
extern const char g_buildRefreshAssertFile[];
extern const char g_buildGetStateAssertCond[];
extern const char g_buildGetStateAssertFile[];

static inline void Build_SetTimerInline(BuildingPowerView *b, int duration) {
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

static inline void Build_SetOrderInline(BuildingPowerView *b, int order) {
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
}

static inline void Build_RefreshOverlayPaletteInline(BuildingPowerView *b) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            6453,
            g_buildRefreshAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildRefreshAssertCond,
            "b");
    }

    if (Team_HasMutualRelationship(b->team, g_viewTeam, 4)) {
        if (b->state == 9 || b->state == 10) {
            Ovl_SetPaletteMode(b->groundOverlay, 1, 10);
            Ovl_SetPaletteMode(b->baseOverlay, 1, 10);
            if (b->animOverlay) {
                Ovl_SetPaletteMode(b->animOverlay, 1, 10);
            }
            if (b->statusOverlay) {
                Ovl_SetPaletteMode(b->statusOverlay, 1, 10);
            }
        } else {
            Build_SetOverlayPalette(b, 0, g_teamData[b->team].palette);
        }
    } else {
        Build_SetOverlayPalette(b, 0, g_teamData[b->team].palette);
    }
}

static inline int Build_IsIdleInline(BuildingPowerView *b) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            518,
            g_buildGetStateAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildGetStateAssertCond,
            "b");
    }
    return b->state == 0;
}

int __fastcall Build_TogglePower(BuildingPowerView *b) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            5070,
            g_buildTogglePowerAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildTogglePowerAssertCond,
            "b");
    }

    if (b->state == 9) {
        Build_SetTimerInline(b, b->definition->onTime);
        Build_SetOrderInline(b, 10);
        Build_RefreshOverlayPaletteInline(b);

        for (int slot = 0; slot < 4; ++slot) {
            SquadMember *unit = UnitId_GetUnit(&b->attachedUnits[slot]);
            if (unit) {
                Unit_RefreshMotion(unit);
            }
        }
        SquadMember *primary = UnitId_GetUnit(&b->primaryUnit);
        if (primary) {
            Unit_RefreshMotion(primary);
        }
        return 1;
    }

    if (Build_IsIdleInline(b)) {
        if (!b->definition->powerNeed || b->definition->powerSupply > b->definition->powerNeed) {
            return 0;
        }

        Build_SetTimerInline(b, b->definition->offTime);
        Build_SetOrderInline(b, 11);
        Build_RefreshOverlayPalette(b);

        for (int slot = 0; slot < 4; ++slot) {
            SquadMember *unit = UnitId_GetUnit(&b->attachedUnits[slot]);
            if (unit) {
                Unit_RefreshMotion(unit);
            }
        }
        SquadMember *primary = UnitId_GetUnit(&b->primaryUnit);
        if (primary) {
            Unit_RefreshMotion(primary);
        }
        SquadMember *primaryCheck = UnitId_GetUnit(&b->primaryUnit);
        if (primaryCheck && (primaryCheck->type->flags & 0x1000)) {
            provisional_Unitact_c_routine_at_0xa1fa0(primaryCheck);
        }
        return 1;
    }

    return 0;
}

}  // extern "C"
