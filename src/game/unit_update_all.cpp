#include "state_views.h"
// LP64 override for src/unit_update_all.cpp (Unit_UpdateAll).
// Uses canonical SquadMember (unit_full.h), UnitType (unit_type.h), TeamData (team_data.h),
// and g_drTeamArtilleryList[9] for 64-bit LP64 alignment and offsets.

#include "win32_shims/windows.h"

#include "building_id.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_full.h"
#include "unit_part.h"
#include "unit_type.h"
#include "unitlist.h"
#include "unitlist_layout.h"

struct UnitTeamIterator {
    unsigned int storage[16];
};

static inline int &unitLifespanTimer(SquadMember *u) { return *reinterpret_cast<int *>(u->unknowne4 + 4); }
static inline int &unitRechargeTimer(SquadMember *u) { return *reinterpret_cast<int *>(u->unknowne4 + 8); }
static inline unsigned int &unitLastDamagedTick(SquadMember *u) { return *reinterpret_cast<unsigned int *>(u->unknowne4 + 12); }
static inline float &unitRegenAccumulator(SquadMember *u) { return *reinterpret_cast<float *>(u->unknowne4 + 16); }
// Keep the phase and flash fields at their native offsets (352 and 372).
// The two words starting at unknown104 belong to conversion and disguise.
static inline int &unitPhaseDamageState(SquadMember *u) { return *reinterpret_cast<int *>(u->unknown104 + 12); }
static inline int &unitDamageFlashTimer(SquadMember *u) { return *reinterpret_cast<int *>(u->unknown104 + 0x20); }
static inline UnitList *unitContainedUnits(SquadMember *u) {
    return reinterpret_cast<UnitList *>(reinterpret_cast<unsigned char *>(u) + 792); // safe LP64 slot inside 1024B alloc
}
static inline SquadMember *unitNextOffMap(SquadMember *u) {
    return *reinterpret_cast<SquadMember **>(reinterpret_cast<unsigned char *>(u) + 736);
}
static inline int &unitPeriodicUpdateCounter(SquadMember *u) {
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(u) + 824);
}
static inline int &unitSecondaryCooldownTimer(SquadMember *u) {
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(u) + 828);
}

extern "C" void *g_drUnitMsgCharged[200];

static inline void *unitTypeReadyMessage(UnitType *t) {
    if (!t || t->index < 0 || t->index >= 200) return 0;
    return g_drUnitMsgCharged[t->index];
}
static inline int unitTypePeriodicInterval(UnitType *t) {
    return *reinterpret_cast<int *>(t->unknownce8 + (0xd38 - 0xce8));
}
static inline int unitTypeRegenDelay(UnitType *t) {
    // tfunit_91030.cpp: selfHealParam is at LP64 offset 3464 (unknownce8 @ 3320 + 144).
    return *reinterpret_cast<int *>(t->unknownce8 + 144);
}
static inline float unitTypeRegenRate(UnitType *t) {
    // tfunit_91030.cpp: selfHealRate is at LP64 offset 3468 (unknownce8 @ 3320 + 148).
    return *reinterpret_cast<float *>(t->unknownce8 + 148);
}
static inline int unitTypeHasLifespan(UnitType *t) {
    // tfunit_91030.cpp: isDecoy is at LP64 offset 3512 (unknownce8 @ 3320 + 192).
    return *reinterpret_cast<int *>(t->unknownce8 + 192);
}

extern "C" {
extern UnitList g_drTeamArtilleryList[9];
extern int g_viewTeam;                                                                  // RVA 0x34d664
extern unsigned int g_gameTick;                                                         // RVA 0x3275bc
extern void *g_msgUnitDestroyed;                                                        // RVA 0x31838c

extern const char g_unitprocProfileOnMapLabel[];                                        // RVA 0x1c94c8
extern const char g_unitprocProfileOffMapLabel[];                                       // RVA 0x1c94d4
extern const char g_unitprocProfileArtilleryLabel[];                                    // RVA 0x1c94e4

void __cdecl Monochrome_ReportProfile(int slot, const char *label, unsigned int ticks); // RVA 0x32e70
int __fastcall Ai_IsTeamActive(int team);                                               // RVA 0x76150
void __fastcall UnitList_Reset(UnitList *list);                                         // RVA 0x53a40
void __fastcall provisional_ListInsert(UnitList *list, SquadMember *unit, int id, int team);   // RVA 0x53c10
void __fastcall UnitTeamIterator_StartAll(UnitTeamIterator *iterator);                  // RVA 0x6b570
SquadMember *__fastcall UnitTeamIterator_Next(UnitTeamIterator *iterator);              // RVA 0x6b6f0
void __fastcall provisional_Unitmisc_c_routine_at_0x6e5c0(SquadMember *unit);                            // RVA 0x6e5c0
void __fastcall Effect_PlayAt(void *msg, int x, int y);                                // RVA 0x639c0
void __fastcall Gamemsg_Play(void *msg);                                                // RVA 0x63940
void __fastcall Unit_Destroy(SquadMember *unit);                                        // RVA 0x735e0
void __fastcall Unitproc_ApplyTileDamage(SquadMember *unit);                            // RVA 0x180d0
void __fastcall Unit_UpdateTeamVisibility(SquadMember *unit);                           // RVA 0x17dc0
int __fastcall UnitAct_ProcessOrder(SquadMember *unit);                                 // RVA 0xa5160
void __fastcall UnitMove_Update(SquadMember *unit);                                     // RVA 0x424a0
void __fastcall notifyOwner(SquadMember *unit, int health);                 // RVA 0x6e7d0
void __fastcall Unitmisc_RestorePartsCounters(SquadMember *unit, int amount);           // RVA 0x6ed40
int __fastcall provisional_sub_64100(BuildId *buildId);                                       // RVA 0x64100
int __fastcall buildingRate(Building *building);                                        // RVA 0xcae20
void __fastcall Unitproc_ApplyShredderDamage(SquadMember *unit);                        // RVA 0x17ea0
void __fastcall Unitproc_ApplyPhaseDamage(SquadMember *unit);                           // RVA 0x17f50
void __fastcall provisional_sub_18000(SquadMember *unit);                           // RVA 0x18000
void __fastcall provisional_Unitact_c_routine_at_0xa1fa0(SquadMember *unit);                          // RVA 0xa1fa0
void __fastcall Unitproc_UpdateFogCoverage(SquadMember *unit);                          // RVA 0x16e30
void __fastcall provisional_Unitproc_c_routine_at_0x17400(SquadMember *unit);                    // RVA 0x17400
void __fastcall Unitproc_UpdateProvokedState(SquadMember *unit);                        // RVA 0x175b0
void __fastcall UnitPart_Update(UnitPart *part);                                        // RVA 0x68ea0
void __fastcall Unit_UpdateShadowDisplay(SquadMember *unit);                            // RVA 0x736d0
void __fastcall UnitAct_UpdateOrder(SquadMember *unit);                                 // RVA 0xa70d0
void __fastcall Unitproc_ProcessArtillery(void);                                        // RVA 0x176b0
}

extern "C" void __fastcall Unit_UpdateAll(void) {
    UnitTeamIterator iterator;
    LARGE_INTEGER onMapEnd;
    unsigned int artilleryElapsed;
    LARGE_INTEGER sectionStart;
    LARGE_INTEGER artilleryEnd;
    LARGE_INTEGER artilleryStart;
    LARGE_INTEGER offMapStart;
    SquadMember *unit;
    int team;

    QueryPerformanceCounter(&artilleryStart);
    for (team = 0; team < 9; ++team) {
        if (Ai_IsTeamActive(team)) {
            UnitList_Reset(&g_drTeamArtilleryList[team]);
        }
    }
    QueryPerformanceCounter(&artilleryEnd);
    artilleryElapsed = artilleryEnd.LowPart - artilleryStart.LowPart;

    QueryPerformanceCounter(&sectionStart);
    UnitTeamIterator_StartAll(&iterator);
    while ((unit = UnitTeamIterator_Next(&iterator)) != 0) {
        if (unit->health <= 0) {
            provisional_Unitmisc_c_routine_at_0x6e5c0(unit);
            if ((int)unit->teamIndex == g_viewTeam) {
                Effect_PlayAt(g_msgUnitDestroyed, unit->x, unit->y);
            }
            Unit_Destroy(unit);
            continue;
        }

        Unitproc_ApplyTileDamage(unit);
        if (unitDamageFlashTimer(unit) != 0) {
            unitDamageFlashTimer(unit)--;
        }
        if (unitSecondaryCooldownTimer(unit) != 0) {
            unitSecondaryCooldownTimer(unit)--;
        }

        Unit_UpdateTeamVisibility(unit);
        if (!UnitAct_ProcessOrder(unit)) {
            continue;
        }

        UnitMove_Update(unit);

        if (unit->order == 0 && (unit->type->flags & 0x08000000) &&
            Ai_IsTeamActive(unit->teamIndex)) {
            provisional_ListInsert(&g_drTeamArtilleryList[unit->teamIndex],
                            unit, unit->id, unit->teamIndex);
        }

        if (unitTypeHasLifespan(unit->type) == 1) {
            if (unitLifespanTimer(unit) == 0) {
                notifyOwner(unit, 0);
            }
            unitLifespanTimer(unit)--;
        }

        if ((unit->type->flags & 0x00400000) && (unit->flags & 0x20)) {
            if (unitRechargeTimer(unit) < 0) {
                Unitmisc_RestorePartsCounters(unit, 100);
                unit->flags &= ~0x20;
                if ((int)unit->teamIndex == g_viewTeam && unitTypeReadyMessage(unit->type) != 0) {
                    Gamemsg_Play(unitTypeReadyMessage(unit->type));
                }
            }
            if (provisional_sub_64100(&unit->destinationBuilding)) {
                unitRechargeTimer(unit) -= buildingRate(BuildId_Get(&unit->destinationBuilding));
            } else {
                unitRechargeTimer(unit) -= 100;
            }
        }

        if (unit->type->flags & 0x00010000) {
            Unitproc_ApplyShredderDamage(unit);
        }

        if (unitPhaseDamageState(unit) != 0) {
            Unitproc_ApplyPhaseDamage(unit);
        }

        if (unit->specialMode == 1) {
            provisional_sub_18000(unit);
        }

        if ((unit->type->flags & 0x00001000) && unit->order != 12 &&
            UnitList_GetCount(unitContainedUnits(unit)) == 0) {
            provisional_Unitact_c_routine_at_0xa1fa0(unit);
        }

        if ((unit->type->flags & 0x01000000) && unit->health != unit->type->maxHealth &&
            (int)(g_gameTick - unitLastDamagedTick(unit)) > unitTypeRegenDelay(unit->type)) {
            unitRegenAccumulator(unit) += unitTypeRegenRate(unit->type);
            int healAmount = (int)unitRegenAccumulator(unit);
            if (healAmount > 0) {
                notifyOwner(unit, unit->health + healAmount);
                unitRegenAccumulator(unit) -= (float)healAmount;
            }
        }

        if ((unit->type->flags & 0x002c0000) && (unit->flags & 0x2)) {
            if (--unitPeriodicUpdateCounter(unit) == 0) {
                unitPeriodicUpdateCounter(unit) = unitTypePeriodicInterval(unit->type);
                if (unit->type->flags & 0x00040000) {
                    Unitproc_UpdateFogCoverage(unit);
                }
                if (unit->type->flags & 0x00080000) {
                    provisional_Unitproc_c_routine_at_0x17400(unit);
                }
                if (unit->type->flags & 0x00200000) {
                    Unitproc_UpdateProvokedState(unit);
                }
            }
        }

        Building *destBuilding = BuildId_Get(&unit->destinationBuilding);
        if (destBuilding != 0 && g_buildingStateAllowsUpdate[destBuilding->state] == 0) {
            continue;
        }

        for (UnitPart *part = unit->parts; part != 0; part = part->next) {
            UnitPart_Update(part);
        }

        Unit_UpdateShadowDisplay(unit);
    }

    QueryPerformanceCounter(&onMapEnd);
    Monochrome_ReportProfile(8, DR_STR(g_unitprocProfileOnMapLabel, "\xb3 On Map"),
                             onMapEnd.LowPart - sectionStart.LowPart);

    QueryPerformanceCounter(&offMapStart);
    for (team = 0; team < 9; ++team) {
        SquadMember *offMapUnit = *reinterpret_cast<SquadMember **>(g_teamData[team].unknownE0);
        for (; offMapUnit != 0; offMapUnit = unitNextOffMap(offMapUnit)) {
            UnitAct_UpdateOrder(offMapUnit);
        }
    }
    QueryPerformanceCounter(&sectionStart);
    Monochrome_ReportProfile(9, DR_STR(g_unitprocProfileOffMapLabel, "\xc0 Off Map"),
                             sectionStart.LowPart - offMapStart.LowPart);

    QueryPerformanceCounter(&artilleryStart);
    Unitproc_ProcessArtillery();
    QueryPerformanceCounter(&artilleryEnd);
    Monochrome_ReportProfile(7, DR_STR(g_unitprocProfileArtilleryLabel, "\xda Artillery"),
                             (artilleryEnd.LowPart - artilleryStart.LowPart) + artilleryElapsed);
}
