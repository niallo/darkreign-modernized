// Clean-room preservation reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Target span: [0xc47a0, 0xc4e6e) (1742 bytes), queue symbol: sub_c47a0
// Source unit: Build.c (Game_Assert at lines 788, 1146, 6453; Game_Report at lines 833, 1247, 1277)
//
// Completes construction of a building: initializes per-resource slots, updates
// team resource limits/values, applies pending health and cost, sets building
// order to idle (0), refreshes team/view overlay palettes and attached unit
// motion, spawns any associated unit and up to 4 turret sub-units, registers
// prerequisites and team building count, releases the builder unit if flagged,
// updates tactics/primary-building/AP state, and updates building animation and
// health/state overlay settings.

#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_id.h"

namespace BuildCompleteViews {

struct Overlay;
struct EffectType;
struct UnitType;

struct BuildIdSlot {
    void *building;
    int id;
};

struct UnitTypeView {
    unsigned char unknown00[416];
    EffectType *createdEffect;  // arm64: 416 (i386 +0x190)
    unsigned char unknown194[3316 - 424];
    unsigned int flags;         // arm64: 3316 (i386 +0xce4)
};

struct UnitView {
    UnitTypeView *type;         // 0
    unsigned char unknown04[24 - 8];
    unsigned char teamIndex;    // arm64: 24
    unsigned char unknown11[400 - 25];
    int tileX;                  // arm64: 400
    int tileY;                  // arm64: 404
    int pixelX;                 // arm64: 408
    int pixelY;                 // arm64: 412
    unsigned char unknown13c[464 - 416];
    BuildIdSlot associatedBuilding;  // arm64: 464
    unsigned char unknownPad[8];     // -> 488
    BuildIdSlot parentBuilding;      // arm64: 488
};

struct TurretDef {
    int pixelOffsetX;           // +0x00
    int pixelOffsetY;           // +0x04
    UnitType *unitType;         // +0x08
};

struct BuildingResourceDef {
    int rateFlag;               // +0x00 (BuildingType +0x184 + i*0x20)
    int initialAmount;          // +0x04 (BuildingType +0x188 + i*0x20)
    int unknown08[6];           // +0x08..+0x1f
};

struct BuildingTypeView {
    unsigned char unknown00[240];
    char name[64];                  // arm64: 240 (description)
    TurretDef turrets[4];           // arm64: 304 (4 * 16 = 64 -> 368)
    UnitType *associatedUnitType;   // arm64: 368
    unsigned char unknown13c[440 - 376];
    int maxHealth;                  // arm64: 440
    unsigned char unknown17c[0x08];
    BuildingResourceDef resources[5];  // arm64: 452 (5 * 32 = 160 -> 612)
    unsigned char unknown224[0x08];
    signed int assocOffsetX : 4;    // arm64: 620
    signed int assocOffsetY : 4;
    unsigned int high22c : 24;
    unsigned char unknown230[632 - 624];
    unsigned short prereqId;        // arm64: 632
    unsigned char unknown23a[700 - 634];
    unsigned int flags;             // arm64: 700
};

struct BuildingResourceSlot {
    int timerState;
    int amount;
};

struct BuildingView {
    BuildingTypeView *type;
    Overlay *primaryOverlay;
    Overlay *secondaryOverlay;
    Overlay *animOverlay;
    Overlay *extraOverlay;
    Overlay *statusOverlay;
    UnitId turretUnits[4];
    UnitId associatedUnit;
    unsigned char unknown40[0x0c];
    unsigned char _dr_lp64_pad_id[4];
    int id;                         // arm64: 144
    unsigned char _dr_lp64_pad_team[4];
    int team;                       // arm64: 152
    int state;                      // arm64: 156
    unsigned char unknown58[0x08];
    int pendingHealth;              // arm64: 168
    int pendingCost;                // arm64: 172
    int health;                     // arm64: 176
    int healthDirty;                // arm64: 180
    int tileX;                      // arm64: 184
    int tileY;                      // arm64: 188
    unsigned char unknown78[0x18];
    UnitView *builderUnit;          // arm64: 216
    unsigned char unknown94[376 - 224];
    BuildingResourceSlot resources[5];  // arm64: 376..415
    unsigned char _dr_lp64_pad_isPrimary[40];
    int isPrimary;                  // arm64: 456
    int statusOverride;             // arm64: 460
    int unknown110;                 // arm64: 464
    unsigned int flags;             // arm64: 468
};

extern "C" {

extern void *g_drUnitMsgConstruct[200];
extern int g_viewTeam;
extern unsigned char g_apEnabledFlag;
extern int g_healthLevelLow;
extern int g_healthLevelMedium;

// Externally bound retail .data string symbols (Build.c):
//   0x1fade4: "b"
//   0x1fade8: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab3c: "b"
//   0x1fab40: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab64: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab88: "Unknown building order"
//   0x1fba48: "b"
//   0x1fba4c: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fae0c: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fae30: "No room for associate unit of [%s]"
//   0x1fae54: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fae78: "Associate unit wasn't created"
extern const char g_buildSetHealthAssertCond[];
extern const char g_buildSetHealthAssertFile[];
extern const char g_buildSetOrderAssertCond[];
extern const char g_buildSetOrderAssertFile[];
extern const char g_buildUnknownOrderFile[];
extern const char g_buildUnknownOrderMsg[];
extern const char g_buildRefreshAssertCond[];
extern const char g_buildRefreshAssertFile[];
extern const char g_buildNoRoomReportFile[];
extern const char g_buildNoRoomFmt[];
extern const char g_buildNoAssocReportFile[];
extern const char g_buildNoAssocMsg[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall UpdateBuilding(BuildingView *building, int dir);
void __fastcall provisional_Team_c_routine_at_0x1ca0(int team, int amount);
void __fastcall provisional_Team_c_routine_at_0x1da0(int team);
void __fastcall provisional_sub_11180(int team, int delta);
void __fastcall Ai_SpendBuildingCredits(int team, BuildingView *building, int credits);
void __fastcall Ai_RegisterUnitParticipation(UnitView *unit);
void __fastcall Ai_ClearUnitBuilding(UnitView *unit);
void __fastcall Build_UpdateStatusOverlay(BuildingView *building);
void __fastcall Build_CancelBuildingOrders(BuildingView *building);
int __fastcall Build_UpdateAnimation(BuildingView *building, int animType, int mode);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned mode, unsigned palette);
void __fastcall Ovl_SetSetting(Overlay *overlay, int setting);
void __fastcall Unit_RefreshMotion(SquadMember *unit);
int __fastcall UnitInit_CanPlaceAtTile(UnitType *unitType, int tileX, int tileY);
UnitView *__fastcall provisional_Unitinit_c_routine_at_0x730c0(UnitType *unitType, int team, int id, int tileX, int tileY);
UnitView *__fastcall provisional_Unitinit_c_routine_at_0x72860(UnitType *unitType, int team, int id);
int __fastcall provisional_sub_6d5f0(UnitView *unit, int x, int y, int *outX, int *outY, int radius);
void __fastcall Unit_SetTilePosition(UnitView *unit, int x, int y);
void __fastcall Unit_RefreshPartPositions(UnitView *unit);
void __fastcall Unit_AddToTile(UnitView *unit);
void __fastcall provisional_sub_64070(BuildIdSlot *slot, BuildingView *building);
void __fastcall provisional_Unitact_c_routine_at_0xa1fa0(UnitView *unit);
int __fastcall provisional_Unitmisc_c_routine_at_0x6eef0(UnitView *unit, BuildingView *building);
void __fastcall Effect_PlayAt(EffectType *effect, int tileX, int tileY);
void __fastcall Prereq_AddUnit(unsigned short prereqId, unsigned char team);
int __fastcall provisional_701b0(UnitView *unit, int tileX, int tileY);
void __fastcall Ap_AssignPrimaryBuilding(BuildingView *building, int param2, int param3);
void __fastcall IgiDisp_RefreshPrimaryBuilding(int team, int prereqId);
void __fastcall Ap_BuildCandidateList(BuildingView *building);

}  // extern "C"

static inline void Build_SetHealthInline(BuildingView *b, int newHealth) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            1146,
            g_buildSetHealthAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetHealthAssertCond,
            "b");
    }
    int maxHealth = b->type->maxHealth;
    if (maxHealth < newHealth) {
        newHealth = maxHealth;
    }
    if (newHealth < 0) {
        newHealth = 0;
    }
    b->health = newHealth;
    b->healthDirty = -1;
}

static inline void Build_SetOrderInline(BuildingView *b, int order) {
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

static inline void Build_ApplyOverlayPalette(BuildingView *b, unsigned mode, unsigned palette) {
    Ovl_SetPaletteMode(b->primaryOverlay, mode, palette);
    Ovl_SetPaletteMode(b->secondaryOverlay, mode, palette);
    if (b->animOverlay) {
        Ovl_SetPaletteMode(b->animOverlay, mode, palette);
    }
    if (b->statusOverlay) {
        Ovl_SetPaletteMode(b->statusOverlay, mode, palette);
    }
}

static inline void Build_RefreshPaletteAndUnitsInline(BuildingView *b) {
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
            Build_ApplyOverlayPalette(b, 1, 10);
            break;
        default:
            Build_ApplyOverlayPalette(b, 0, g_teamData[b->team].palette);
            break;
        }
    } else {
        Build_ApplyOverlayPalette(b, 0, g_teamData[b->team].palette);
    }

    for (int i = 0; i < 4; ++i) {
        SquadMember *unit = UnitId_GetUnit(&b->turretUnits[i]);
        if (unit) {
            Unit_RefreshMotion(unit);
        }
    }
    SquadMember *assoc = UnitId_GetUnit(&b->associatedUnit);
    if (assoc) {
        Unit_RefreshMotion(assoc);
    }
}

static inline void Build_UpdateOverlaySettingInline(BuildingView *b) {
    int maxHealth = b->type->maxHealth;
    int health = b->health;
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

extern "C" void __fastcall Build_CompleteConstruction(BuildingView *b) {
    int nextUnitId = b->id + 1;
    BuildingTypeView *def = b->type;

    b->flags |= 1;

    for (int i = 0; i < 5; ++i) {
        if (def->resources[i].rateFlag > 0) {
            b->resources[i].timerState = -1;
        }
        b->resources[i].amount = def->resources[i].initialAmount;
    }

    UpdateBuilding(b, 1);

    if (b->pendingHealth > 0) {
        Build_SetHealthInline(b, b->health + b->pendingHealth);
        b->pendingHealth = 0;
    }

    if (b->pendingCost > 0) {
        provisional_Team_c_routine_at_0x1ca0(b->team, -b->pendingCost);
        Ai_SpendBuildingCredits(b->team, b, b->pendingCost);
        b->pendingCost = 0;
    }

    Build_SetOrderInline(b, 0);
    Build_RefreshPaletteAndUnitsInline(b);

    if (def->associatedUnitType != 0) {
        UnitView *unit;
        if (UnitInit_CanPlaceAtTile(
                def->associatedUnitType,
                b->tileX + def->assocOffsetX,
                b->tileY + def->assocOffsetY)) {
            unit = provisional_Unitinit_c_routine_at_0x730c0(
                def->associatedUnitType,
                b->team,
                nextUnitId++,
                b->tileX + def->assocOffsetX,
                b->tileY + def->assocOffsetY);
        } else {
            unit = provisional_Unitinit_c_routine_at_0x72860(def->associatedUnitType, b->team, nextUnitId++);
            int outX, outY;
            if (provisional_sub_6d5f0(
                    unit,
                    b->tileX + def->assocOffsetX,
                    b->tileY + def->assocOffsetY,
                    &outX,
                    &outY,
                    30)) {
                Unit_SetTilePosition(unit, outX, outY);
                Unit_AddToTile(unit);
            } else {
                g_reportFile = DR_STR(g_buildNoRoomReportFile, "D:\\Dev\\Projects\\DarkReign\\Build.c");
                g_reportLine = 1247;
                Game_Report(
                    1,
                    DR_STR(g_buildNoRoomFmt, "No room for associate unit of [%s]"),
                    b->type->name);
            }
        }

        if (unit) {
            Ai_RegisterUnitParticipation(unit);
            UnitId_Set(&b->associatedUnit, reinterpret_cast<SquadMember *>(unit));
            provisional_sub_64070(&unit->associatedBuilding, b);
            if (unit->type->flags & 0x1000) {
                provisional_Unitact_c_routine_at_0xa1fa0(unit);
            } else {
                provisional_Unitmisc_c_routine_at_0x6eef0(unit, b);
            }
            {
                int uIdx = *reinterpret_cast<int *>(unit->type);
                EffectType *msg = (uIdx >= 0 && uIdx < 200)
                    ? reinterpret_cast<EffectType *>(g_drUnitMsgConstruct[uIdx])
                    : 0;
                if ((int)unit->teamIndex == g_viewTeam && msg != 0) {
                    Effect_PlayAt(msg, unit->tileX, unit->tileY);
                }
            }
        } else {
            g_reportFile = DR_STR(g_buildNoAssocReportFile, "D:\\Dev\\Projects\\DarkReign\\Build.c");
            g_reportLine = 1277;
            Game_Report(1, DR_STR(g_buildNoAssocMsg, "Associate unit wasn't created"));
        }
    }

    for (int t = 0; t < 4; ++t) {
        if (def->turrets[t].unitType != 0) {
            if (UnitInit_CanPlaceAtTile(
                    def->turrets[t].unitType,
                    b->tileX + def->turrets[t].pixelOffsetX / 24,
                    b->tileY + def->turrets[t].pixelOffsetY / 24)) {
                UnitView *turret = provisional_Unitinit_c_routine_at_0x730c0(
                    def->turrets[t].unitType,
                    b->team,
                    nextUnitId++,
                    b->tileX + def->turrets[t].pixelOffsetX / 24,
                    b->tileY + def->turrets[t].pixelOffsetY / 24);
                if (turret) {
                    turret->pixelX = b->tileX * 24 + def->turrets[t].pixelOffsetX - 12;
                    turret->pixelY = b->tileY * 24 + def->turrets[t].pixelOffsetY - 12;
                    Unit_RefreshPartPositions(turret);
                    provisional_sub_64070(&turret->parentBuilding, b);
                    UnitId_Set(&b->turretUnits[t], reinterpret_cast<SquadMember *>(turret));
                }
            }
        }
    }

    Prereq_AddUnit(def->prereqId, static_cast<unsigned char>(b->team));
    provisional_Team_c_routine_at_0x1da0(b->team);

    if (b->builderUnit != 0 && (def->flags & 0x1000)) {
        if (provisional_701b0(
                b->builderUnit,
                b->tileX + def->assocOffsetX,
                b->tileY + def->assocOffsetY)) {
            Ai_ClearUnitBuilding(b->builderUnit);
            Ai_RegisterUnitParticipation(b->builderUnit);
        }
        b->builderUnit = 0;
    }

    if (def->flags & 0x800) {
        provisional_sub_11180(b->team, 1);
    }

    if (b->type->flags & 0x40) {
        if (g_apEnabledFlag) {
            Ap_AssignPrimaryBuilding(b, 0, 0);
        } else {
            IgiDisp_RefreshPrimaryBuilding(b->team, b->type->prereqId);
            b->isPrimary = 1;
        }
    }

    if (g_apEnabledFlag) {
        Ap_BuildCandidateList(b);
    }

    Build_UpdateAnimation(b, 1, 1);
    Build_UpdateOverlaySettingInline(b);
}

}  // namespace BuildCompleteViews
