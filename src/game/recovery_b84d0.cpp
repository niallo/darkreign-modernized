// GOG 2.1.0.46 DKREIGN.EXE RVA [0xb84c0, 0xb85e8) (296 bytes).
// Queue target span was [0xb84d0, 0xb85e8) (280 bytes), which omits the 16-byte
// prologue at 0xb84c0..0xb84cf (confirmed by callback registration `mov edx, 0x4b84c0`
// at RVA 0xbe512 and `lea esp, [esp+0]` alignment padding at 0xb84b8..0xb84bf).
// Provisional queue symbol: provisional_sub_b84d0 (Igievnt.c routine at 0xb84c0).
// Semantic name: IgiEvent_GiveUnits (@IgiEvent_GiveUnits@4).

#include <stdio.h>
#include "retail_strings.h"

enum {
    IGI_ZONE_GIVE_UNITS_BTN = 0x47,
    TEAM_REL_ALLY = 4
};

struct IgiAllianceSlot {
    int active;
    int team;
    int reserved;
};

extern "C" {
// Claimed / bound functions
int __fastcall IgiEvnt_HandleButtonEvent(int zoneId, int event, int arg);
int __fastcall UnitList_GetCount(void *unitList);
const char *__fastcall Text_LookUp(const char *key, int flags, const char *fallback);
const char *__fastcall provisional_sub_23d0(int team);
unsigned char __fastcall Team_HasMutualRelationship(int teamA, int teamB, int relation);

// Claimed at 0xd3fa0 as @provisional_Orders_c_routine_at_0xd3fa0@12 (semantic alias Orders_GiveUnits)
void __fastcall provisional_Orders_c_routine_at_0xd3fa0(int fromTeam, void *unitList, int toTeam);

// Bound globals
extern unsigned char g_mpCratesDisabled;
extern void *g_igiSelectedUnit;
extern int g_igiAllianceSelectedRow;
extern IgiAllianceSlot g_igiAllianceSlots[];
extern unsigned char g_igiSelectedUnits[];
extern int g_viewTeam;

// Unbound string literals (pending binding review)
extern char g_igiGiveUnitsFallback[]; // 0x1f9cb4: "Give %s %d units"
extern char g_igiGiveUnitsKey[];      // 0x1f9cc8: "IGI_GIVEUNITS"
extern char g_igiGiveUnitFallback[];  // 0x1f9cd8: "Give %s %d unit"
extern char g_igiGiveUnitKey[];       // 0x1f9ce8: "IGI_GIVEUNIT"
}

static inline void __fastcall IgiEvent_ExecuteGiveUnits(void)
{
    if (!g_mpCratesDisabled &&
        g_igiSelectedUnit &&
        g_igiAllianceSelectedRow != -1 &&
        g_igiAllianceSlots[g_igiAllianceSelectedRow].active) {
        provisional_Orders_c_routine_at_0xd3fa0(
            g_viewTeam,
            g_igiSelectedUnits,
            g_igiAllianceSlots[g_igiAllianceSelectedRow].team);
    }
}

extern "C" void __fastcall IgiEvent_GiveUnits(int event)
{
    char promptBuffer[256];

    if (IgiEvnt_HandleButtonEvent(IGI_ZONE_GIVE_UNITS_BTN, event, 0) != 1) {
        return;
    }

    if (g_mpCratesDisabled) {
        return;
    }

    if (g_igiSelectedUnit &&
        g_igiAllianceSelectedRow != -1 &&
        g_igiAllianceSlots[g_igiAllianceSelectedRow].active) {
        const char *fmt;
        if (UnitList_GetCount(g_igiSelectedUnits) > 1) {
            fmt = Text_LookUp(
                DR_STR(g_igiGiveUnitsKey, "IGI_GIVEUNITS"),
                1,
                DR_STR(g_igiGiveUnitsFallback, "Give %s %d units"));
        } else {
            fmt = Text_LookUp(
                DR_STR(g_igiGiveUnitKey, "IGI_GIVEUNIT"),
                1,
                DR_STR(g_igiGiveUnitFallback, "Give %s %d unit"));
        }

        sprintf(
            promptBuffer,
            fmt,
            provisional_sub_23d0(g_igiAllianceSlots[g_igiAllianceSelectedRow].team),
            UnitList_GetCount(g_igiSelectedUnits));

        if (Team_HasMutualRelationship(
                g_viewTeam,
                g_igiAllianceSlots[g_igiAllianceSelectedRow].team,
                TEAM_REL_ALLY)) {
            IgiEvent_ExecuteGiveUnits();
        }
    }
}
