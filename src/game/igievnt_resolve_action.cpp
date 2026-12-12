#include "state_views.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE (D:\Dev\Projects\DarkReign\Igievnt.c)
// Target: RVA 0xaf6a0, size 3350 bytes ([0xaf6a0, 0xb03b6))
// Provisional queue symbol: provisional_sub_af6a0

#include "game_report.h"
#include "retail_strings.h"
#include "unitlist.h"

struct Building;
struct BuildingType;
struct Overlay;
struct OverlayType;
struct Unit;
struct UnitType;

struct UnitIdHandle {
    void *unit;
    int serial;
};

struct BuildIdHandle {
    void *building;
    int serial;
};

struct UnitListIterator {
    unsigned char opaque[0x40];
};

struct UnitType {
    unsigned char pad000[0x44];
    char name[1];                  // +0x44
    unsigned char pad045[0x157];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_412_0[16];
#endif
    int maxHealth;                 // +0x19c
    unsigned char pad1a0[0x0f];
    unsigned char isTransport;     // +0x1af
    unsigned char pad1b0[0xb34];
    unsigned int flags;            // +0xce4
    unsigned char padce8[0x1ac];
    UnitType *altMoveType;         // +0xe94
};

struct Unit {
    UnitType *type;                // +0x00
    int id;                        // +0x04
    int category;                  // +0x08
    int moveLayer;                 // +0x0c

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char team;            // +0x10
    unsigned char pad011[0x07];
    unsigned int stateFlags;       // +0x18
    unsigned char pad01c[0x08];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_1[4];
#endif
    unsigned char visibleToTeam[16]; // +0x24
    unsigned char pad034[0xac];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_2[28];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_5[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_7[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_9[8];
#endif
    int health;                    // +0xe0
    unsigned char pad0e4[0x18];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_252_3[4];
#endif
    UnitType *overrideMoveType;    // +0xfc
    unsigned char pad100[0x0c];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_14[4];
#endif
    int statusEffect;              // +0x10c
    unsigned char pad110[0x0c];
    int infiltratorCharge;         // +0x11c
    unsigned char pad120[0x08];
    int infiltratorState;          // +0x128
    unsigned char pad12c[0x3c];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_360_8[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_360_11[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_360_15[4];
#endif
    BuildIdHandle hostBuildId;     // +0x168
    unsigned char pad170[0x168];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_728_4[40];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_728_6[20];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_728_10[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_728_12[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_728_13[16];
#endif
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_fix3_728[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_728_16[8];
#endif
    int specialCooldown;           // +0x2d8
};

struct BuildingType {
    unsigned char pad000[0xc8];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_200_0[40]; // arm64: name (description) at 240
#endif
    char name[1];                  // +0xc8 (arm64: 240)
    unsigned char pad0c9[0xaf];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_376_1[24]; // arm64: maxHealth at 440
#endif
    int maxHealth;                 // +0x178 (arm64: 440)
    unsigned char pad17c[0x40];
    int buildClass;                // +0x1bc (arm64: 508)
    unsigned char pad1c0[0xb8];
    int rallyEnabled;              // +0x278 (arm64: 696)
    unsigned int flags;            // +0x27c (arm64: 700)
};

struct Building {
    BuildingType *type;            // +0x00
    unsigned char pad004[0x48];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_76_0[64];
#endif
    int id;                        // +0x4c

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_1[4];
#endif
    int team;                      // +0x50
    int state;                     // +0x54
    unsigned char pad058[0x10];
    int health;                    // +0x68
    unsigned char pad06c[0x2c];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_152_2[8];
#endif
    UnitIdHandle teamUnitIds[9];   // +0x98
};

struct Overlay {
#ifdef DR_PORT_LP64
    unsigned char pad000[120];
#else
    unsigned char pad000[0x4c];
#endif
    int typeIndex;                 // +0x4c (arm64: 120)
};

struct OverlayType {
#ifdef DR_PORT_LP64
    unsigned char raw[416];
#else
    unsigned char raw[0x180];
#endif
};

extern "C" {

// External callees
int __fastcall Team_GetRelationship(int teamA, int teamB);                      // RVA 0x1a20
unsigned char __fastcall Team_HasMutualRelationship(int teamA, int teamB, int rel); // RVA 0x1a80
int __fastcall Fog_IsTileExplored(int cellX, int cellY, int team);              // RVA 0x1cfc0
int __fastcall MapTile_IsVisible(int cellX, int cellY, int team);               // RVA 0x1d020
int __fastcall UnitId_IsValid(const UnitIdHandle *handle);                      // RVA 0x260a0
void __fastcall Game_Assert(int line, const char *file, const char *cond);      // RVA 0x28740
int __fastcall Unit_CanMorphInto(Unit *unit, UnitType *targetType);             // RVA 0x41ac0
int __fastcall Unit_CanDisguiseAsOverlay(Unit *unit, OverlayType *ovlType);     // RVA 0x41b10
Unit *__fastcall UnitList_FindById(UnitList *list, int unitId);                 // RVA 0x540a0
Building *__fastcall BuildId_Get(const BuildIdHandle *handle);                  // RVA 0x64160
void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, UnitList *list);  // RVA 0x6b7d0
Unit *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);                 // RVA 0x6b7e0
int __fastcall provisional_sub_6dcb0(UnitType *type, int cellX, int cellY); // RVA 0x6dcb0
int __fastcall Unit_CanTransportUnit(Unit *transport, Unit *passenger);         // RVA 0x6e410
int __fastcall Unit_GetTransportPassengerCount(Unit *transport);                // RVA 0x6e4a0
int __fastcall Unit_CanUseTransportBuildingType(Unit *unit, BuildingType *bt);  // RVA 0x6ed70
int __fastcall Unit_CanEngageUnit(Unit *attacker, Unit *target);                // RVA 0x6ff40
int __fastcall Unit_CanFireAtGround(Unit *attacker, int cellX, int cellY);      // RVA 0x6fff0
int __fastcall Unit_CanFireAtBuilding(Unit *attacker, Building *target);        // RVA 0x70050
unsigned char __fastcall Unit_CanEnterBuilding(Unit *unit, Building *build);    // RVA 0x706c0
Overlay *__fastcall Ovl_FindAtPoint(int pixelX, int pixelY);                    // RVA 0x76a70
int __fastcall Build_IsAvailable(Building *build);                              // RVA 0xc3900
int __fastcall Building_GetUpgradeLevel(Building *build);                         // RVA 0xc9d70

// External data
extern unsigned char g_buildingStateCanInteract[20][14];                              // RVA 0x317940
extern OverlayType g_overlayTypes[];                                            // RVA 0x319260
extern int g_igiActionMode;                                                     // RVA 0x343ce4
extern UnitList g_igiSelectedUnits;                                             // RVA 0x343cfc
extern Unit *g_igiSelectedUnit;                                                 // RVA 0x343d80
extern Building *g_igiSelectedBuilding;                                         // RVA 0x343d84
extern void *g_igiSelectionCommonType;                                          // RVA 0x343d94
extern int g_viewTeam;                                                          // RVA 0x34d664
extern unsigned char g_tacticsDefaultMove;                                      // RVA 0x34f2a0
extern unsigned char g_tacticsDefaultFire;                                      // RVA 0x34f2a1

// External retail string symbols
extern const char retail_source_path_001f86a8[];                                // RVA 0x1f86a8
extern const char retail_source_path_001f9098[];                                // RVA 0x1f9098
extern const char retail_source_path_001f90d4[];                                // RVA 0x1f90d4
extern const char retail_source_path_001f910c[];                                // RVA 0x1f910c
extern const char retail_source_path_001f9148[];                                // RVA 0x1f9148
extern const char retail_source_path_001f9184[];                                // RVA 0x1f9184
extern const char g_igiAssertCondActionUnit[];                                        // RVA 0x1f86a4
extern const char g_igiMsgActUnitInvalidId[];                                   // RVA 0x1f90bc
extern const char g_igiMsgSelUnitInvalidId[];                                   // RVA 0x1f90f8
extern const char g_igiMsgActBuildInvalidId[];                                  // RVA 0x1f9130
extern const char g_igiMsgSelBuildInvalidId[];                                  // RVA 0x1f916c
extern const char g_igiMsgUnknownActionMode[];                                  // RVA 0x1f91a8

int __fastcall IgiEvent_ResolveAction(
    Unit *actUnit,
    Building *actBuild,
    int trailActive,
    int cellX,
    int cellY,
    unsigned int keyFlags)
{
    int actionMode = g_igiActionMode;
    Unit *selUnit = g_igiSelectedUnit;
    Building *selBuild = g_igiSelectedBuilding;

    if (actUnit != 0 && actUnit->id == -1) {
        g_reportFile = DR_STR(retail_source_path_001f9098, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
        g_reportLine = 2381;
        Game_Report(1, DR_STR(g_igiMsgActUnitInvalidId, "actunit id is -1 [%s]"), actUnit->type->name);
        actUnit = 0;
    }

    if (selUnit != 0 && selUnit->id == -1) {
        g_reportFile = DR_STR(retail_source_path_001f90d4, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
        g_reportLine = 2385;
        Game_Report(1, DR_STR(g_igiMsgSelUnitInvalidId, "sunit id is -1 [%s]"), selUnit->type->name);
        selUnit = 0;
    }

    if (actBuild != 0 && actBuild->id == -1) {
        g_reportFile = DR_STR(retail_source_path_001f910c, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
        g_reportLine = 2389;
        Game_Report(1, DR_STR(g_igiMsgActBuildInvalidId, "actbuild id is -1 [%s]"), actBuild->type->name);
        actBuild = 0;
    }

    if (selBuild != 0 && selBuild->id == -1) {
        g_reportFile = DR_STR(retail_source_path_001f9148, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
        g_reportLine = 2393;
        Game_Report(1, DR_STR(g_igiMsgSelBuildInvalidId, "sbuild id is -1 [%s]"), selBuild->type->name);
        selBuild = 0;
    }

    int action = 0;

    if (actionMode == 0) {
        if (trailActive != 0) {
            action = 0x28;
        } else if (actUnit != 0 && actUnit->visibleToTeam[g_viewTeam] != 0) {
            if ((int)actUnit->team == g_viewTeam) {
                if (selUnit != 0 &&
                    selUnit != actUnit &&
                    (selUnit->type->flags & 0x04000000) != 0 &&
                    actUnit->type->maxHealth > actUnit->health &&
                    UnitList_GetCount(&g_igiSelectedUnits) == 1 &&
                    Unit_CanEngageUnit(selUnit, actUnit) != 0) {
                    action = (actUnit->type->flags & 0x400) != 0 ? 0x17 : 0x16;
                } else if (actUnit->type->isTransport != 0) {
                    UnitListIterator iter;
                    provisional_sub_6b7d0(&iter, &g_igiSelectedUnits);
                    Unit *u;
                    while ((u = provisional_Iterate_06b7e0(&iter)) != 0) {
                        if (u != actUnit &&
                            (actUnit->type->flags & 1) == 0 &&
                            actUnit->moveLayer == u->moveLayer &&
                            Unit_CanTransportUnit(actUnit, u) != 0) {
                            action = 7;
                        }
                    }
                    if (action != 7 && Unit_GetTransportPassengerCount(actUnit) > 0) {
                        if ((unsigned long)actUnit == 0) {
                            DR_ASSERT_AT(391, retail_source_path_001f86a8, g_igiAssertCondActionUnit, "u");
                        }
                        if (UnitList_FindById(&g_igiSelectedUnits, actUnit->id) != 0) {
                            Building *host = BuildId_Get(&actUnit->hostBuildId);
                            if (host == 0 ||
                                (host->type->flags & 0x400) == 0 ||
                                g_buildingStateAllowsUpdate[host->state] != 0) {
                                action = 8;
                            }
                        }
                    }
                } else if (selUnit != 0) {
                    if ((selUnit->type->flags & 0x200) != 0 &&
                        (actUnit->type->flags & 0x400) != 0 &&
                        UnitList_GetCount(&g_igiSelectedUnits) == 1) {
                        action = 0x19;
                    }
                }
            } else if (selUnit != 0) {
                if (g_igiSelectionCommonType != 0 &&
                    (selUnit->type->flags & 0x04000000) != 0 &&
                    Team_HasMutualRelationship(g_viewTeam, (int)actUnit->team, 4) != 0 &&
                    (actUnit->type->maxHealth > actUnit->health || actUnit->statusEffect != 0) &&
                    UnitList_GetCount(&g_igiSelectedUnits) == 1 &&
                    Unit_CanEngageUnit(selUnit, actUnit) != 0) {
                    action = (actUnit->type->flags & 0x400) != 0 ? 0x17 : 0x16;
                } else if ((keyFlags & 4) != 0) {
                    action = 4;
                } else if (g_tacticsDefaultFire != 0) {
                    int rel = Team_GetRelationship(g_viewTeam, (int)actUnit->team);
                    if (rel == 1) {
                        action = 4;
                    } else if (rel == 2) {
                        action = 0x2c;
                    }
                }
            }
        } else if (actBuild != 0) {
            if ((keyFlags & 3) != 0 &&
                actBuild->team == g_viewTeam &&
                (actBuild->type->flags & 0x40) != 0 &&
                g_buildingStateAllowRepair[actBuild->state] != 0) {
                action = 0x24;
            } else if (selUnit != 0) {
                if (Team_GetRelationship((int)selUnit->team, actBuild->team) != 1 &&
                    Unit_CanUseTransportBuildingType(selUnit, actBuild->type) != 0 &&
                    g_buildingStateCanInteract[0][actBuild->state] != 0) {
                    action = 0x18;
                } else if (Team_GetRelationship(g_viewTeam, actBuild->team) == 4) {
                    if (actBuild->team == g_viewTeam &&
                        selUnit->moveLayer == 1 &&
                        Unit_CanEnterBuilding(selUnit, actBuild) != 0 &&
                        g_buildingStateAllowFriendlyEnter[actBuild->state] != 0) {
                        action = 9;
                    } else {
                        unsigned int selFlags = selUnit->type->flags;
                        if ((selFlags & 0x400) != 0 &&
                            (actBuild->type->flags & 0x80) != 0 &&
                            g_buildingStateAllowRearm[actBuild->state] != 0) {
                            action = 0x14;
                        } else if ((selFlags & 0x400) == 0 &&
                            (actBuild->type->flags & 0x08) != 0 &&
                            g_buildingStateAllowRearm[actBuild->state] != 0) {
                            action = 0x13;
                        } else if (selUnit->category == 0 &&
                            (actBuild->type->flags & 0x20) != 0 &&
                            (selFlags & 0x00400000) == 0 &&
                            g_buildingStateAllowHeal[actBuild->state] != 0) {
                            action = 0x15;
                        } else if (selUnit->category != 0 &&
                            (actBuild->type->flags & 0x10) != 0 &&
                            (selFlags & 0x00400000) == 0 &&
                            g_buildingStateAllowHeal[actBuild->state] != 0) {
                            action = 0x15;
                        }
                    }
                } else if (g_tacticsDefaultFire != 0) {
                    int rel = Team_GetRelationship(g_viewTeam, actBuild->team);
                    if (rel == 1) {
                        action = 4;
                    } else if (rel == 2) {
                        action = 0x2c;
                    }
                }
            } else if (actBuild == selBuild) {
                if (actBuild->team == g_viewTeam) {
                    if (Building_GetUpgradeLevel(actBuild) > 0 &&
                        g_buildingStateCanUnload[actBuild->state] != 0) {
                        action = 0x21;
                    } else if (actBuild->type->rallyEnabled != 0 &&
                        g_buildingStateAllowSpyDetect[actBuild->state] != 0) {
                        for (int i = 0; i < 9; ++i) {
                            if (UnitId_IsValid(&actBuild->teamUnitIds[i]) != 0) {
                                action = 0x23;
                                break;
                            }
                        }
                    }
                } else {
                    if (UnitId_IsValid(&selBuild->teamUnitIds[g_viewTeam]) != 0 &&
                        g_buildingStateAllowSpyExit[actBuild->state] != 0) {
                        action = 0x22;
                    }
                }
            }
        } else {
            if (selBuild != 0 &&
                (selBuild->type->flags & 0x200) != 0 &&
                selBuild->team == g_viewTeam &&
                Build_IsAvailable(selBuild) != 0 &&
                Building_GetUpgradeLevel(selBuild) > 0) {
                if (g_buildingStateAllowDeploy[selBuild->state] != 0 &&
                    Fog_IsTileExplored(cellX & 0xffff, cellY & 0xffff, g_viewTeam) != 0) {
                    action = 0x1f;
                } else {
                    action = 0x20;
                }
            } else if (selUnit != 0 && selUnit->category != 2 && g_tacticsDefaultMove != 0) {
                action = 1;
            }
        }
    } else {
        switch (actionMode) {
        case 1:
            action = 1;
            break;
        case 2:
            action = 3;
            break;
        case 3:
        case 4:
            action = 4;
            break;
        case 5:
            action = 6;
            break;
        case 6:
            action = (trailActive != 0) ? 0x28 : 0x29;
            break;
        case 7:
            action = (trailActive != 0) ? 0x28 : 0x2a;
            break;
        case 8:
            action = (trailActive != 0) ? 0x28 : 0x2b;
            break;
        case 9:
            action = 0x1e;
            break;
        case 10:
            action = 0x10;
            if (selUnit != 0) {
                if ((selUnit->type->flags & 4) != 0 &&
                    actUnit != 0 &&
                    Unit_CanMorphInto(selUnit, actUnit->type) != 0) {
                    action = 0x0e;
                }
                if (action == 0x10 && (selUnit->type->flags & 2) != 0) {
                    int tx = cellX & 0xffff;
                    int ty = cellY & 0xffff;
                    if (MapTile_IsVisible(tx, ty, g_viewTeam) != 0) {
                        Overlay *ovl = Ovl_FindAtPoint(tx * 24, ty * 24);
                        if (ovl != 0 &&
                            Unit_CanDisguiseAsOverlay(selUnit, &g_overlayTypes[ovl->typeIndex]) != 0) {
                            action = 0x0f;
                        }
                    }
                }
            }
            break;
        case 11:
            action = 0x1b;
            break;
        case 12:
            action = 0x1c;
            break;
        case 13:
            action = 0x1d;
            break;
        case 14:
            action = 0x26;
            break;
        case 15:
            action = 0x27;
            break;
        case 16:
            action = 0x2d;
            break;
        default:
            g_reportFile = DR_STR(retail_source_path_001f9184, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
            g_reportLine = 2791;
            Game_Report(2, DR_STR(g_igiMsgUnknownActionMode, "Unknown action mode"));
            return 0;
        }
    }

    if (selUnit != 0 &&
        g_igiSelectionCommonType != 0 &&
        (selUnit->type->flags & 0x10) != 0) {
        if (actBuild != 0) {
            if (selUnit->infiltratorCharge > 0 &&
                actBuild->team == g_viewTeam &&
                actBuild->type->rallyEnabled == 1 &&
                g_buildingStateAllowInfiltrate[actBuild->state] != 0) {
                action = 0x12;
            } else if (action == 4) {
                if (actBuild->team != g_viewTeam &&
                    Team_GetRelationship(actBuild->team, g_viewTeam) == 1 &&
                    Team_GetRelationship(g_viewTeam, actBuild->team) == 1 &&
                    UnitId_IsValid(&actBuild->teamUnitIds[g_viewTeam]) == 0 &&
                    actBuild->type->rallyEnabled != 0 &&
                    g_buildingStateAllowEnemyEnter[actBuild->state] != 0 &&
                    selUnit->infiltratorState == 0) {
                    action = 0x11;
                }
            }
        }
    } else if (actBuild != 0 &&
        selUnit != 0 &&
        g_igiSelectionCommonType != 0 &&
        (selUnit->type->flags & 0x80) != 0 &&
        action == 4) {
        if (((actBuild->type->maxHealth + 1) >> 1) < actBuild->health) {
            action = 0x0b;
        } else {
            action = 0x05;
        }
    } else if (actBuild != 0 &&
        selUnit != 0 &&
        g_igiSelectionCommonType != 0 &&
        (selUnit->type->flags & 0x20) != 0 &&
        selUnit->specialCooldown == 0 &&
        actBuild->state == 0 &&
        actBuild->type->buildClass == 2 &&
        action == 4) {
        action = 0x0c;
    } else if (actBuild != 0 &&
        selUnit != 0 &&
        g_igiSelectionCommonType != 0 &&
        (selUnit->type->flags & 0x40) != 0 &&
        (actBuild->state == 0 || actBuild->state == 6 || actBuild->state == 7) &&
        (actBuild->type->flags & 0x800) != 0 &&
        action == 4) {
        action = 0x0d;
    }

    switch (action) {
    case 0:
        if (actUnit != 0 && (int)actUnit->team == g_viewTeam) {
            return 0x1a;
        }
        if (actBuild != 0) {
            return 0x25;
        }
        return 0;

    case 1:
    case 3: {
        int origAction = action;
        int tx = cellX & 0xffff;
        int ty = cellY & 0xffff;
        action = 2;
        if (MapTile_IsVisible(tx, ty, g_viewTeam) != 0) {
            if (selUnit != 0) {
                UnitListIterator iter;
                provisional_sub_6b7d0(&iter, &g_igiSelectedUnits);
                Unit *u;
                while ((u = provisional_Iterate_06b7e0(&iter)) != 0 && action == 2) {
                    if (provisional_sub_6dcb0(u->type, tx, ty) == 0 ||
                        ((u->type->flags & 0x2000) != 0 &&
                         provisional_sub_6dcb0(u->type->altMoveType, tx, ty) == 0) ||
                        (u->overrideMoveType != 0 &&
                         provisional_sub_6dcb0(u->overrideMoveType, tx, ty) == 0)) {
                        Building *host = BuildId_Get(&u->hostBuildId);
                        if (host == 0 ||
                            (host->type->flags & 0x400) == 0 ||
                            g_buildingStateAllowsUpdate[host->state] != 0) {
                            action = origAction;
                        }
                    }
                }
            }
        } else {
            if (selUnit != 0) {
                UnitListIterator iter;
                provisional_sub_6b7d0(&iter, &g_igiSelectedUnits);
                Unit *u;
                while ((u = provisional_Iterate_06b7e0(&iter)) != 0 && action == 2) {
                    Building *host = BuildId_Get(&u->hostBuildId);
                    if (host == 0 ||
                        (host->type->flags & 0x400) == 0 ||
                        g_buildingStateAllowsUpdate[host->state] != 0) {
                        action = origAction;
                    }
                }
            }
        }
        return action;
    }

    case 2:
        return 2;

    case 4:
        if (selUnit != 0) {
            action = 5;
            if (actUnit != 0 && (actUnit->stateFlags & 8) == 0) {
                UnitListIterator iter;
                provisional_sub_6b7d0(&iter, &g_igiSelectedUnits);
                Unit *u;
                while ((u = provisional_Iterate_06b7e0(&iter)) != 0) {
                    if (Unit_CanEngageUnit(u, actUnit) != 0) {
                        return 4;
                    }
                }
            } else if (actBuild != 0) {
                UnitListIterator iter;
                provisional_sub_6b7d0(&iter, &g_igiSelectedUnits);
                Unit *u;
                while ((u = provisional_Iterate_06b7e0(&iter)) != 0) {
                    if (Unit_CanFireAtBuilding(u, actBuild) != 0) {
                        return 4;
                    }
                }
            } else {
                int tx = cellX & 0xffff;
                int ty = cellY & 0xffff;
                if (MapTile_IsVisible(tx, ty, g_viewTeam) != 0) {
                    UnitListIterator iter;
                    provisional_sub_6b7d0(&iter, &g_igiSelectedUnits);
                    Unit *u;
                    while ((u = provisional_Iterate_06b7e0(&iter)) != 0) {
                        if (Unit_CanFireAtGround(u, tx, ty) != 0) {
                            return 4;
                        }
                    }
                }
            }
        }
        return action;

    default:
        return action;
    }
}

} // extern "C"
