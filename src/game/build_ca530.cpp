// Clean-room reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Target span: [0xca530, 0xca7fa) (714 bytes), queue symbol: sub_ca530
// Source unit: Build.c (Game_Assert lines 518, 788, 6453, 861; Game_Report line 833)
// Semantic symbol: Build_StartDeconstruct (@Build_StartDeconstruct@4)
//
// Starts deconstructing an idle (state 0) or paused/cloaked (state 9) building:
// transfers auto-production primary status if enabled, transitions state to 3
// (deconstructing) while cancelling active production, refreshes team-relation
// overlays and attached unit motion, updates overlay health/state settings,
// resets the animation to slot 0, initializes the deconstruction countdown
// timer from the building definition, and plays MSG_SFXDECONSTRUCT for the
// local viewer team.

#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_id.h"

struct Overlay;

struct DeconstructBuildingType {
#ifdef DR_PORT_LP64
    unsigned char unknown00[400];   // LP64: cancelBuildTime at 400 (building_full.h)
#else
    unsigned char unknown00[0x154];
#endif
    int deconstructTime;            // i386 +0x154, LP64 +400
#ifdef DR_PORT_LP64
    unsigned char unknown158[440 - 404];
#else
    unsigned char unknown158[0x20];
#endif
    int maxHealth;                  // i386 +0x178, LP64 +440
};

struct DeconstructBuilding {
    DeconstructBuildingType *definition; // +0x00
    Overlay *primaryOverlay;             // +0x04
    Overlay *secondaryOverlay;           // +0x08
    Overlay *animOverlay;                // +0x0c
    Overlay *extraOverlay;               // +0x10
    Overlay *statusOverlay;              // +0x14
    UnitId attachedUnits[5];             // +0x18..+0x3f
    unsigned char unknown40[0x10];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_0[8];
#endif
    int team;                            // +0x50
    int state;                           // +0x54
    int timerRemaining;                  // +0x58
    int timerMax;                        // +0x5c
    unsigned char unknown60[0x08];
    int health;                          // +0x68
    int unknown6c;                       // +0x6c
    int tileX;                           // +0x70
    int tileY;                           // +0x74
    unsigned char unknown78[0x90];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_264_1[88];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_264_2[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_264_3[8];
#endif
    int isPrimary;                       // +0x108
    int statusOverride;                  // +0x10c
};

extern "C" {

extern unsigned char g_apEnabledFlag;
extern int g_viewTeam;
extern int g_healthLevelLow;
extern int g_healthLevelMedium;
extern void *g_deconstructEffect;

extern const char g_buildGetStateAssertCond[];
extern const char g_buildGetStateAssertFile[];
extern const char g_buildSetOrderAssertCond[];
extern const char g_buildSetOrderAssertFile[];
extern const char g_buildUnknownOrderFile[];
extern const char g_buildUnknownOrderMsg[];
extern const char g_buildRefreshAssertCond[];
extern const char g_buildRefreshAssertFile[];
extern const char g_buildSetTimerAssertCond[];
extern const char g_buildSetTimerAssertFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
DeconstructBuilding *__fastcall Ap_FindReplacementPrimary(DeconstructBuilding *building);
void __fastcall Ap_TransferPrimaryBuilding(DeconstructBuilding *oldPrimary, DeconstructBuilding *newPrimary);
void __fastcall Build_UpdateStatusOverlay(DeconstructBuilding *building);
void __fastcall Build_CancelBuildingOrders(DeconstructBuilding *building);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned mode, unsigned palette);
void __fastcall Build_SetOverlayPalette(DeconstructBuilding *building, unsigned mode, unsigned palette);
void __fastcall Unit_RefreshMotion(SquadMember *unit);
void __fastcall Ovl_SetSetting(Overlay *overlay, int setting);
int __fastcall Build_UpdateAnimation(DeconstructBuilding *building, int animType, int mode);
void __fastcall Effect_PlayAt(void *effectId, int tileX, int tileY);

static inline void Build_SetStateInline(DeconstructBuilding *b, int newState) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            788,
            g_buildSetOrderAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetOrderAssertCond,
            "b");
    }

    switch (newState) {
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

    b->state = newState;
    Build_UpdateStatusOverlay(b);
}

static inline void Build_RefreshVisualsInline(DeconstructBuilding *b) {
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
            Ovl_SetPaletteMode(b->primaryOverlay, 1, 10);
            Ovl_SetPaletteMode(b->secondaryOverlay, 1, 10);
            if (b->animOverlay) {
                Ovl_SetPaletteMode(b->animOverlay, 1, 10);
            }
            if (b->statusOverlay) {
                Ovl_SetPaletteMode(b->statusOverlay, 1, 10);
            }
            break;
        default:
            Build_SetOverlayPalette(b, 0, g_teamData[b->team].palette);
            break;
        }
    } else {
        Build_SetOverlayPalette(b, 0, g_teamData[b->team].palette);
    }

    UnitId *attached = b->attachedUnits;
    for (int slot = 0; slot < 4; ++slot) {
        SquadMember *unit = UnitId_GetUnit(&attached[slot]);
        if (unit) {
            Unit_RefreshMotion(unit);
        }
    }
    SquadMember *unit = UnitId_GetUnit(&b->attachedUnits[4]);
    if (unit) {
        Unit_RefreshMotion(unit);
    }
}

static inline void Build_UpdateOverlaySettingInline(DeconstructBuilding *b) {
    int health = b->health;
    int maxHealth = b->definition->maxHealth;
    int healthLevel;

    if (maxHealth > 0 && g_healthLevelMedium * maxHealth / 100 >= health) {
        healthLevel = (g_healthLevelLow * maxHealth / 100 >= health) ? 2 : 1;
    } else {
        healthLevel = 0;
    }

    int state = b->state;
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

    Ovl_SetSetting(b->primaryOverlay, setting);
    Ovl_SetSetting(b->secondaryOverlay, setting);
    if (b->extraOverlay) {
        Ovl_SetSetting(b->extraOverlay, setting);
    }
}

static inline void Build_SetTimerInline(DeconstructBuilding *b, int duration) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            861,
            g_buildSetTimerAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetTimerAssertCond,
            "b");
    }
    b->timerMax = duration;
    b->timerRemaining = duration;
}

void __fastcall Build_StartDeconstruct(DeconstructBuilding *b) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            518,
            g_buildGetStateAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildGetStateAssertCond,
            "b");
    }

    if (b->state != 0 && b->state != 9) {
        return;
    }

    if (g_apEnabledFlag && b->isPrimary) {
        DeconstructBuilding *replacement = Ap_FindReplacementPrimary(b);
        if (replacement) {
            Ap_TransferPrimaryBuilding(b, replacement);
        }
    }

    Build_SetStateInline(b, 3);
    Build_RefreshVisualsInline(b);
    Build_UpdateOverlaySettingInline(b);
    Build_UpdateAnimation(b, 0, 1);
    Build_SetTimerInline(b, b->definition->deconstructTime);

    if (b->team == g_viewTeam) {
        Effect_PlayAt(g_deconstructEffect, b->tileX, b->tileY);
    }
}

}  // extern "C"
