#include "state_views.h"
// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xc6ad0, 0xc6de6) (790 bytes).
// Source unit: Build.c (inlines Build_SetOrder at line 788/833 and
// Build_RefreshBuildingPalette at line 6453).
// Queue provenance: sub_c6ad0. Semantic name: Build_ProcessRepair.

#include "retail_strings.h"
#include "team_data.h"
#include "unit_id.h"

struct Overlay;

struct BuildingRepairDefinition {
#ifdef DR_PORT_LP64
    unsigned char unknown00[440];
#else
    unsigned char unknown00[0x178];
#endif
    int maxHealth;
    int repairCost;
    int repairRate;
};

struct BuildingRepairView {
    BuildingRepairDefinition *definition;
    Overlay *overlays[3];
    unsigned char unknown10[0x04];
    Overlay *statusOverlay;
    UnitId attachedUnits[5];
    unsigned char unknown40[0x10];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_0[8];
#endif
    int team;
    int state;
    unsigned char unknown58[0x10];
    int health;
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
    int isRepairing;
};

extern "C" {

extern int g_viewTeam;
extern const char *g_reportFile;
extern int g_reportLine;

extern const char g_buildSetOrderAssertCond[];
extern const char g_buildSetOrderAssertFile[];
extern const char g_buildUnknownOrderFile[];
extern const char g_buildUnknownOrderMsg[];
extern const char g_buildRefreshAssertCond[];
extern const char g_buildRefreshAssertFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __cdecl Game_Report(int level, const char *format, ...);
void __fastcall provisional_Team_c_routine_at_0x1ca0(int team, int delta);
int __fastcall Ai_GetRepairCredits(int team);
void __fastcall Ai_SpendRepairCredits(int team, int credits);
void __fastcall Build_UpdateStatusOverlay(BuildingRepairView *b);
void __fastcall Build_SetHealth(BuildingRepairView *b, int health);
void __fastcall Build_CancelBuildingOrders(BuildingRepairView *b);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned state, unsigned palette);
void __fastcall Unit_RefreshMotion(SquadMember *unit);

}  // extern "C"

static inline void refreshBuildingOverlays(
    BuildingRepairView *b,
    unsigned mode,
    unsigned palette) {
    Ovl_SetPaletteMode(b->overlays[0], mode, palette);
    Ovl_SetPaletteMode(b->overlays[1], mode, palette);
    if (b->overlays[2])
        Ovl_SetPaletteMode(b->overlays[2], mode, palette);
    if (b->statusOverlay)
        Ovl_SetPaletteMode(b->statusOverlay, mode, palette);
}

static inline void Build_RefreshBuildingPalette(BuildingRepairView *b) {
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
            refreshBuildingOverlays(b, 1, 10);
            break;
        default:
            refreshBuildingOverlays(b, 0, g_teamData[b->team].palette);
            break;
        }
    } else {
        refreshBuildingOverlays(b, 0, g_teamData[b->team].palette);
    }

    UnitId *attached = b->attachedUnits;
    for (int slot = 0; slot < 4; ++slot) {
        SquadMember *unit = UnitId_GetUnit(&attached[slot]);
        if (unit)
            Unit_RefreshMotion(unit);
    }
    SquadMember *unit = UnitId_GetUnit(&b->attachedUnits[4]);
    if (unit)
        Unit_RefreshMotion(unit);
}

static inline void Build_SetOrder(BuildingRepairView *b, int order) {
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
        if (b->isRepairing) {
            b->isRepairing = 0;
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
        g_reportFile = DR_STR(
            g_buildUnknownOrderFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_reportLine = 833;
        Game_Report(
            1,
            DR_STR(g_buildUnknownOrderMsg, "Unknown building order"));
        break;
    }

    b->state = order;
    Build_UpdateStatusOverlay(b);
    Build_RefreshBuildingPalette(b);
}

extern "C" void __fastcall Build_ProcessRepair(BuildingRepairView *b) {
    if (!b->isRepairing)
        return;
    if (!g_buildOrderCanRepair[b->state])
        return;
    if (Ai_GetRepairCredits(b->team) <= 0)
        return;

    BuildingRepairDefinition *def = b->definition;
    int missingHealth = def->maxHealth - b->health;
    if (missingHealth > 0 && def->repairRate > 0) {
        int repairAmount;
        int repairCost;
        if (def->repairRate < missingHealth) {
            repairAmount = def->repairRate;
            repairCost = def->repairCost;
        } else {
            repairAmount = missingHealth;
            repairCost = (def->repairCost * missingHealth) / def->repairRate;
        }

        if (Ai_GetRepairCredits(b->team) >= repairCost) {
            provisional_Team_c_routine_at_0x1ca0(b->team, -repairCost);
            Ai_SpendRepairCredits(b->team, repairCost);
            Build_SetHealth(b, b->health + repairAmount);
        } else {
            int available = Ai_GetRepairCredits(b->team);
            provisional_Team_c_routine_at_0x1ca0(b->team, -available);
            Ai_SpendRepairCredits(b->team, available);
            int costPerHpFixed = (b->definition->repairCost << 8) / b->definition->repairRate;
            if (costPerHpFixed > 0) {
                Build_SetHealth(b, b->health + ((available / costPerHpFixed) >> 8));
            }
        }
    } else {
        b->isRepairing = 0;
        Build_UpdateStatusOverlay(b);
    }

    if (b->state == 8 && b->health > b->definition->maxHealth / 3) {
        Build_SetOrder(b, 0);
    }
}
