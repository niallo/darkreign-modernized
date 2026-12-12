// Port LP64 override for src/unitproc_retraining.cpp.
// Uses canonical LP64 SquadMember (unit_state.h) with retrainDelay @ 932,
// retrainTeam @ 936 (matching unitinit_728f0.cpp), and LP64 TargetRecord
// inside order union @ offsetof(SquadMember, destinationX) (128).
#include <stddef.h>
#include "unit_state.h"
#include "unit_type.h"

struct RetrainTeamIterator {
    alignas(8) unsigned storage[32];
};

struct OrderTargetUnitView {
    int kind;
    int _pad;
    SquadMember *target;
    int targetId;
};

static_assert(offsetof(SquadMember, order) == 112, "SquadMember::order LP64");
static_assert(offsetof(SquadMember, destinationX) == 128, "SquadMember::destinationX LP64");

extern "C" {
extern const char retail_source_path_001c9848[], g_unitprocRetrainedFormat[];
extern const char *g_reportFile;
extern int g_reportLine;
void __cdecl Game_Report(int, const char *, ...);
int __fastcall Team_GetMutualRelationship(int team, int otherTeam);
int __fastcall Provoke_HasTeamTriggerAtPos(int mask, int team, int x, int y);
int __fastcall Provoke_FindRelatedTeamTriggerAtPos(int mask, int team, int relationship, int x, int y);
void __fastcall Ai_RemoveUnitFromSpecialForces(SquadMember *unit);
void __fastcall AI_UnitRemove(SquadMember *unit);
void __fastcall ChangeUnitTeam(SquadMember *unit, int team);
void __fastcall UnitTeamIterator_StartAll(RetrainTeamIterator *iterator);
SquadMember *__fastcall UnitTeamIterator_Next(RetrainTeamIterator *iterator);
void __fastcall provisional_sub_a0e40(SquadMember *unit);
}

static inline int &retrainDelayField(SquadMember *unit) {
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(unit) + 932);
}

static inline int &retrainTeamField(SquadMember *unit) {
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(unit) + 936);
}

static inline OrderTargetUnitView *orderTargetOf(SquadMember *unit) {
    return reinterpret_cast<OrderTargetUnitView *>(&unit->destinationX);
}

static inline int retrainDelay(UnitType *type) {
    return *reinterpret_cast<int *>(type->unknownce8 + (0xd10 - 0xce8));
}

extern "C" int __fastcall provisional_Unitproc_c_routine_at_0x16fa0(
    SquadMember *unit, int mask, int relationship) {
    if (retrainTeamField(unit) != 9) {
        if (Team_GetMutualRelationship(unit->teamIndex, retrainTeamField(unit)) == relationship) {
            if (Provoke_HasTeamTriggerAtPos(mask, retrainTeamField(unit), unit->x, unit->y)) {
                if (--retrainDelayField(unit) == 0) {
                    g_reportFile = retail_source_path_001c9848;
                    g_reportLine = 484;
                    Game_Report(0x100, g_unitprocRetrainedFormat, unit->type->symbol, unit->id,
                                unit->teamIndex, retrainTeamField(unit));
                    Ai_RemoveUnitFromSpecialForces(unit);
                    AI_UnitRemove(unit);
                    ChangeUnitTeam(unit, retrainTeamField(unit));
                    retrainTeamField(unit) = 9;
                    RetrainTeamIterator iterator;
                    UnitTeamIterator_StartAll(&iterator);
                    SquadMember *other;
                    while ((other = UnitTeamIterator_Next(&iterator)) != 0) {
                        OrderTargetUnitView *ord = orderTargetOf(other);
                        if (other->order == 1 && ord->kind == 2 &&
                            ord->target == unit && ord->targetId == unit->id &&
                            Team_GetMutualRelationship(other->teamIndex, unit->teamIndex) == 4)
                            provisional_sub_a0e40(other);
                    }
                }
                return 1;
            }
            retrainTeamField(unit) = 9;
        }
    }
    int team = Provoke_FindRelatedTeamTriggerAtPos(mask, unit->teamIndex, relationship, unit->x, unit->y);
    if (team != -1) {
        retrainTeamField(unit) = team;
        retrainDelayField(unit) = retrainDelay(unit->type);
        return 1;
    }
    return 0;
}
