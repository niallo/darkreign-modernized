// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x791b0, 0x79233) (131 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Provisional queue symbol: provisional_sub_791b0.
// Semantic name: AiTeam_NotifyUnderAttack (@AiTeam_NotifyUnderAttack@8).
//
// Caller at 0x4c9f3a passes (teamIndex = [esi+0x50], attacker = ebx).
// If the AI team entry in aibuildWeightCreditTeams[teamIndex] exists and is
// enabled (active != 0 at +0x04), alerts the AI threat tracker at the attacker's
// tile (0x7b6d0) and commands all friendly units within an 8-tile radius box
// around (attacker->x, attacker->y) to respond to the attack via
// UnitAct_RespondToAttack(unit, attacker, 0).

#include "unit.h"

struct AiTeamState {
    int unknown00;  // +0x00
    int active;     // +0x04
};

struct UnitAreaIterator {
    unsigned storage[16];
};

extern "C" {
extern AiTeamState **creditTeams; // RVA 0x1eb7e8

void __fastcall provisional_sub_7b6d0(int teamIndex, int x, int y, int alertKind, int targetX, int targetY);
void __fastcall UnitAreaIterator_Start(
    UnitAreaIterator *iterator,
    int teamIndex,
    int relationshipMask,
    int filterFlags,
    int minX,
    int minY,
    int maxX,
    int maxY);
SquadMember *__fastcall UnitAreaIterator_Next(UnitAreaIterator *iterator);
void __fastcall UnitAct_RespondToAttack(SquadMember *unit, SquadMember *attacker, int flags);
}

extern "C" void __fastcall AiTeam_NotifyUnderAttack(int teamIndex, SquadMember *attacker) {
    AiTeamState *team = creditTeams[teamIndex];
    if (team != 0 && team->active != 0) {
        provisional_sub_7b6d0(teamIndex, attacker->x, attacker->y, 1, attacker->x, attacker->y);

        UnitAreaIterator iterator;
        UnitAreaIterator_Start(
            &iterator,
            teamIndex,
            0,
            6,
            attacker->x - 8,
            attacker->y - 8,
            attacker->x + 8,
            attacker->y + 8);

        SquadMember *unit;
        while ((unit = UnitAreaIterator_Next(&iterator)) != 0) {
            UnitAct_RespondToAttack(unit, attacker, 0);
        }
    }
}
