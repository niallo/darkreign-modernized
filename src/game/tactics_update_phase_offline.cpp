// LP64 override for src/tactics_update_phase_offline.cpp (Tactics_UpdatePhaseOffline, RVA 0x10d60).
// Uses canonical LP64 UnitType (unit_type.h), BuildingType (building_full.h), and TeamData (team_data_full.h).

#include "building_full.h"
#include "team_data_full.h"
#include "unit_type.h"

static inline BuildingType *unitTypePhaseBuilding(const UnitType *ut) {
    return *reinterpret_cast<BuildingType *const *>(ut->unknownce8 + (0xf50 - 0xce8));
}

extern "C" {
extern unsigned int g_tacticsDisplayCycle;
extern int g_viewTeam;
extern unsigned char g_tacticsPhaseSearchPending;
extern unsigned char g_tacticsHasPhaseUnitType;
extern unsigned char g_tacticsPhaseOnline;
extern UnitType *g_tacticsPhaseUnitType;

extern void *g_msgPhaseOffline;
extern void *g_msgPhaseOnline;
extern void *g_msgPowerCritical;
extern void *g_msgLowPower;

int __fastcall Units_UnitTypeCount();
UnitType *__fastcall Units_GetUnitType(int index);
int __fastcall Prereq_GetSlotValue(unsigned short prereqId, int team);
void __fastcall Gamemsg_Play(void *msg);

void __fastcall Tactics_UpdatePhaseOffline() {
    if (g_tacticsDisplayCycle % 100 != 0) {
        return;
    }

    if (g_tacticsPhaseSearchPending) {
        int unitTypeCount = Units_UnitTypeCount();
        for (int i = 0; i < unitTypeCount; i++) {
            if (g_tacticsHasPhaseUnitType) {
                break;
            }
            g_tacticsPhaseUnitType = Units_GetUnitType(i);
            if ((g_tacticsPhaseUnitType->flags & 0x20000000u) &&
                g_teamData[g_viewTeam].side == g_tacticsPhaseUnitType->unknownfa0[0]) {
                g_tacticsHasPhaseUnitType = 1;
            }
        }
        g_tacticsPhaseSearchPending = 0;
    }

    if (g_tacticsHasPhaseUnitType && g_tacticsPhaseUnitType) {
        BuildingType *phaseBt = unitTypePhaseBuilding(g_tacticsPhaseUnitType);
        if (phaseBt) {
            if (Prereq_GetSlotValue(phaseBt->prereqId, g_viewTeam) <= 0 &&
                g_tacticsPhaseOnline) {
                g_tacticsPhaseOnline = 0;
                Gamemsg_Play(g_msgPhaseOffline);
            } else if (Prereq_GetSlotValue(phaseBt->prereqId, g_viewTeam) > 0 &&
                       !g_tacticsPhaseOnline) {
                g_tacticsPhaseOnline = 1;
                Gamemsg_Play(g_msgPhaseOnline);
            }
        }
    }

    if (g_teamData[g_viewTeam].powerSupply < (g_teamData[g_viewTeam].powerDemand / 100) * 70) {
        Gamemsg_Play(g_msgPowerCritical);
    } else if (g_teamData[g_viewTeam].powerSupply < g_teamData[g_viewTeam].powerDemand) {
        Gamemsg_Play(g_msgLowPower);
    }
}
}
