#include "squad.h"
#include "unit.h"

struct StrategyMap;

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
#include "game_report.h"
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_squadMoveCondition[] = "the_squad";
extern const char g_squadMoveSourceFile[] = "D:\\Dev\\Projects\\DarkReign\\squad.cpp";
void __fastcall Squad_MoveToTarget(StrategyMap *map, Squad *squad, SquadPartner *target);
}

Squad *__fastcall Squad_Create(SquadOwner *owner) {
    Squad *squad = static_cast<Squad *>(Game_Allocate(sizeof(Squad)));
    List_Init(&squad->members);
    squad->partner = 0;
    squad->centerX = -1;
    squad->centerY = -1;
    squad->totalWeight = 0;
    squad->flyerAttackWeight = 0;
    squad->groundAttackWeight = 0;
    squad->field30 = 0;
    squad->owner = owner;
    List_Prepend(&owner->squads, squad);
    return squad;
}

static inline void releaseSquad(Squad *&squad) {
    if (!squad) {
        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\squad.cpp";
        g_reportLine = 232;
        Game_Report(1, "AI  Squad_Delete tried to free a NULL squad");
        return;
    }
    List_RemoveFirst(&squad->owner->squads, squad);
    List_Clear(&squad->members);
    if (squad->partner)
        squad->partner->squad = 0;
    Game_FreeSlot(&squad);
}

void __fastcall SquadMatchEntry_Delete(SquadMatchEntry *entry) {
    // Selected entries can reach cleanup after the caller has cleared their squad.
    if (!entry->onSelectedList && !entry->squad->partner && entry->squad) {
        Squad *squad = entry->squad;
        releaseSquad(squad);
    }
    Game_FreeSlot(&entry);
}

void __fastcall Squad_Delete(Squad *squad) {
    releaseSquad(squad);
}

void __fastcall Squad_Attach(Squad *squad, SquadPartner *partner) {
    if (squad->partner && squad->partner->squad)
        squad->partner->squad->partner = 0;
    squad->partner = partner;
    partner->squad = squad;
}

void __fastcall Squad_UpdateCenter(Squad *squad) {
    int i;
    int sumX = 0, sumY = 0;
    squad->centerX = -1;
    squad->centerY = -1;
    if (squad->members.count == 0)
        return;

    for (i = 0; i < squad->members.count; ++i) {
        SquadMember *member = static_cast<SquadMember *>(List_At(&squad->members, i));
        sumX += member->x;
        sumY += member->y;
    }
    sumX /= squad->members.count;
    sumY /= squad->members.count;
    squad->centerX = static_cast<short>(sumX);
    squad->centerY = static_cast<short>(sumY);
}

static inline void assertMoveSquad(Squad *squad) {
    if (!squad)
        Game_Assert(655, g_squadMoveSourceFile, g_squadMoveCondition);
}


extern "C" void __fastcall Squad_MoveToPartner(StrategyMap *map, Squad *squad) {
    assertMoveSquad(squad);
    SquadPartner *target = squad->partner;
    if (target)
        Squad_MoveToTarget(map, squad, target);
}

#include "ai_match.h"

static inline void addMember(Squad *squad, SquadMember *member, int weight,
                             int canShootFlyers, int canShootGround) {
    squad->totalWeight += weight;
    if (canShootFlyers)
        squad->flyerAttackWeight += weight;
    if (canShootGround)
        squad->groundAttackWeight += weight;
    List_Prepend(&squad->members, member);
    member->squad = squad;
}

extern "C" void __fastcall Squad_AddMember(Squad *squad, SquadMember *member, SquadOwner *team) {
    int weight = SquadMember_Weight(member, team);
    int canShootFlyers = SquadMember_CanShootFlyers(member);
    int canShootGround = SquadMember_CanShootGround(member);
    addMember(squad, member, weight, canShootFlyers, canShootGround);
}

static inline void removeMember(
    Squad *squad, SquadMember *member, int weight, int canShootFlyers, int canShootGround) {
    squad->totalWeight -= weight;
    if (canShootFlyers)
        squad->flyerAttackWeight -= weight;
    if (canShootGround)
        squad->groundAttackWeight -= weight;
    List_RemoveFirst(&squad->members, member);
    if (member->squad == squad)
        member->squad = 0;
}

extern "C" void __fastcall Squad_RemoveMember(Squad *squad, SquadMember *member, SquadOwner *team);

extern "C" void __fastcall Squad_AddWeightedMember(
    Squad *squad, SquadMember *member, int weight, int canShootFlyers, int canShootGround) {
    addMember(squad, member, weight, canShootFlyers, canShootGround);
}

extern "C" void __fastcall Squad_RemoveWeightedMember(
    Squad *squad, SquadMember *member, int weight, int canShootFlyers, int canShootGround) {
    removeMember(squad, member, weight, canShootFlyers, canShootGround);
}

extern "C" int __fastcall Squad_TransferHead(
    SquadOwner *team, Squad *source, Squad *destination, int budget, int *count) {
    int total = 0;
    int done = 0;
    *count = 0;

    while (budget > 0 && !done) {
        int weight, canShootFlyers, canShootGround;
        SquadMember *member = static_cast<SquadMember *>(List_At(&source->members, 0));
        if (member) {
            weight = SquadMember_Weight(member, team);
            canShootFlyers = SquadMember_CanShootFlyers(member);
            canShootGround = SquadMember_CanShootGround(member);
            removeMember(source, member, weight, canShootFlyers, canShootGround);
            addMember(destination, member, weight, canShootFlyers, canShootGround);
            budget -= weight;
            total += weight;
            ++*count;
        } else {
            done = 1;
        }
    }
    return total;
}

extern "C" int __fastcall SquadMember_IsEligible(
    SquadMember *member, SquadPartner *target, int *canShootFlyers, int *canShootGround);

static inline int hasAirQuota(SquadPartner *target) {
    int desired = target->desiredAirWeight;
    int assigned = target->assignedAirWeight;
    return assigned < desired;
}

extern "C" int __fastcall Squad_TransferEligible(
    SquadOwner *team, Squad *source, Squad *destination, int budget, int *count,
    SquadPartner *target, int *airWeight, int *groundWeight) {
    int total = 0, done = 0, index = 0;
    *count = 0;
    *groundWeight = 0;
    *airWeight = 0;

    while (budget > 0 && !done) {
        SquadMember *member = static_cast<SquadMember *>(List_At(&source->members, index));
        if (member) {
            int canShootFlyers, canShootGround;
            if (SquadMember_IsEligible(member, target, &canShootFlyers, &canShootGround)) {
                int weight = SquadMember_Weight(member, team);
                removeMember(source, member, weight, canShootFlyers, canShootGround);
                addMember(destination, member, weight, canShootFlyers, canShootGround);
                budget -= weight;
                total += weight;
                int *bucket = canShootFlyers && hasAirQuota(target)
                    ? airWeight : groundWeight;
                *bucket += weight;
                ++*count;
            } else {
                ++index;
            }
        } else {
            done = 1;
        }
    }
    return total;
}
