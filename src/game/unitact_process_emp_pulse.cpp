// GOG 2.1.0.46 DKREIGN.EXE RVA [0xa6d10,0xa70c5).
// Previously queued as provisional_sub_a6d10. Descriptive name, not original.
// Local typed layout extensions are in candidate_layout.h; shared-header
// promotion requires parent adoption. No source-owned strings in this body.
#include "emp_pulse.h"

extern "C" {
int __fastcall provisional_Unitmisc_c_routine_at_0x70500(EmpUnit *unit); // RVA 0x70500
int __fastcall Explosion_Create(ExplosionId *, ExplosionType *, UnitPart *, int, int, int, int, int, Sprite *);
void __fastcall BuildTeamIterator_Start(EmpBuildIterator *, int, int);
EmpBuilding *__fastcall BuildTeamIterator_Next(EmpBuildIterator *);
EmpBuilding *__fastcall BuildId_Get(EmpBuildId *);
void __fastcall provisional_sub_a0d50(EmpUnit *); // RVA 0xa0d50
int __fastcall Unit_IsStopped(EmpUnit *);
int __fastcall Build_FindNearestFootprintTile(EmpBuildingType *, int, int, EmpUnit *, int, int, int, int, int *, int *);
unsigned __fastcall PathRequest_NextId();
void __fastcall Unit_RequestMove(EmpUnit *, int, int, unsigned);
void __fastcall Unit_StartPartOperation(EmpUnit *, int, int); // RVA 0x704a0
void __fastcall IgiEvent_PlayPositionalSound(EmpSoundSlot *, int, int, int); // RVA 0xab5c0
int __fastcall Gamemsg_Play(void *); // RVA 0x63940
int __fastcall Effect_PlayAt(void *, int, int); // RVA 0x639c0
void __fastcall notifyOwner(EmpUnit *, int); // RVA 0x6e7d0
extern EmpTeamData g_teamData[9]; // same storage as g_teamData; local extended view
extern int g_viewTeam; // RVA 0x34d664
extern void *g_empDetectedMessage; // RVA 0x3183ec
extern void *g_empEnemyCommsDisruptedMessage; // RVA 0x3183f0
}

// Packed signed four-bit footprint dimensions. Pinned VC4.2 arithmetic shift
// and two's-complement 32-bit integer arithmetic reproduce the retail idiom.
static inline int footprintWidth(unsigned footprint) {
    return (int)(footprint << 12) >> 28;
}
static inline int footprintHeight(unsigned footprint) {
    return (int)(footprint << 8) >> 28;
}
static inline int absoluteDistance(int distance) {
    return distance < 0 ? -distance : distance;
}

extern "C" void __fastcall UnitAct_ProcessEmpPulse(EmpUnit *unit) {
    if (unit->affectedTeam != -1) {
        if (!provisional_Unitmisc_c_routine_at_0x70500(unit))
            return;
        ExplosionId explosion;
        Explosion_Create(&explosion, unit->type->empExplosion, 0,
                         unit->teamIndex, 0, 0, unit->effectX, unit->effectY, 0);
        int affected[9] = {0};
        if (unit->affectedTeam >= 0 && !g_teamData[unit->affectedTeam].empRefireDelay)
            affected[unit->affectedTeam] = 1;
        for (int team = 0; team < 9; ++team) {
            if (unit->teamIndex == team || g_teamData[team].empRefireDelay)
                continue;
            EmpBuildIterator iterator;
            BuildTeamIterator_Start(&iterator, team, 0);
            while (!affected[team]) {
                EmpBuilding *building = BuildTeamIterator_Next(&iterator);
                if (!building)
                    break;
                if (!(building->type->flags & 0x800))
                    continue;
                int halfWidth = footprintWidth(building->type->footprint) / 2;
                int distanceX = absoluteDistance(halfWidth - unit->x + building->x);
                int range = unit->type->empRange;
                if (range < distanceX)
                    continue;
                int halfHeight = footprintHeight(building->type->footprint) / 2;
                int distanceY = absoluteDistance(halfHeight - unit->y + building->y);
                if (range >= distanceY)
                    affected[team] = 1;
            }
        }
        int anyAffected = 0;
        for (int targetTeam = 0; targetTeam < 9; ++targetTeam) {
            if (affected[targetTeam]) {
                g_teamData[targetTeam].empDisableTime = unit->type->empDisableTime;
                g_teamData[targetTeam].empBlastDelay = unit->type->empBlastDelay;
                g_teamData[targetTeam].empRefireDelay = unit->type->empRefireDelay;
                anyAffected = 1;
            }
        }
        Effect_PlayAt(g_empDetectedMessage, unit->x, unit->y);
        if (unit->teamIndex == g_viewTeam && anyAffected)
            Gamemsg_Play(g_empEnemyCommsDisruptedMessage);
        notifyOwner(unit, 0);
        return;
    }

    // The null-handle branch leaves a dead retail EDI load from an uninitialized
    // stack slot. No path dereferences that value: targetPresent gates all uses.
    int targetPresent = unit->target.building != 0;
    EmpBuilding *target;
    if (targetPresent) {
        target = BuildId_Get(&unit->target);
        if (!target) {
            provisional_sub_a0d50(unit);
            return;
        }
        unsigned footprint = target->type->footprint;
        int halfWidth = footprintWidth(footprint) / 2;
        int distanceX = absoluteDistance(halfWidth - unit->x + target->x);
        int range = unit->type->empRange;
        if (range < distanceX ||
            range < absoluteDistance(footprintHeight(footprint) / 2 - unit->y + target->y)) {
            if (!Unit_IsStopped(unit))
                return;
            if (unit->approachRetries <= 5) {
                int approachX, approachY;
                if (Build_FindNearestFootprintTile(target->type, target->x, target->y,
                        unit, unit->x, unit->y, 1, -1, &approachX, &approachY)) {
                    unsigned request = PathRequest_NextId();
                    Unit_RequestMove(unit, approachX, approachY, request);
                    ++unit->approachRetries;
                    return;
                }
            }
            provisional_sub_a0d50(unit);
            return;
        }
    }
    unit->affectedTeam = targetPresent ? target->team : -2;
    Unit_StartPartOperation(unit, unit->type->empAnimSection, 2);
    IgiEvent_PlayPositionalSound(&unit->type->empSound, unit->x, unit->y, unit->id);
}
