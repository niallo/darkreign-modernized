#include "squad.h"
#include "unit.h"
#include "unit_type.h"

#include "ai_match.h"

extern "C" void __fastcall Squad_RemoveMember(Squad *squad, SquadMember *member, SquadOwner *team) {
    int weight = SquadMember_Weight(member, team);
    int canShootFlyers = SquadMember_CanShootFlyers(member);
    int canShootGround = SquadMember_CanShootGround(member);
    squad->totalWeight -= weight;
    if (canShootFlyers)
        squad->flyerAttackWeight -= weight;
    if (canShootGround)
        squad->groundAttackWeight -= weight;
    List_RemoveFirst(&squad->members, member);
    if (member->squad == squad)
        member->squad = 0;
}
