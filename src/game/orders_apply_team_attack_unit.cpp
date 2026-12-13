// LP64 override for src/orders_apply_team_attack_unit.cpp.
// Uses canonical LP64 FileRecord and SquadMember layouts.

#include "file_record.h"
#include "orders_payload_views.h"
#include "projectile.h"
#include "unit.h"
#include "unitlist.h"
#include "unitlist_layout.h"

namespace {

struct AttackUnitPayload {
    int targetUnitId;
};

struct UnitListIterator {
    unsigned int words[16];
};

} // namespace

extern "C" {

extern UnitList g_fileRecordLists2[9];

SquadMember *__fastcall Unit_FindByIdAndTeam(int unitId, int team);
void __fastcall Target_InitFromEntity(
    ProjectileTarget *target, int mode, SquadMember *unit, void *building,
    int x, int y);
void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, const UnitList *list);
SquadMember *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);
void __fastcall provisional_sub_a0e40(SquadMember *unit);
void __fastcall UnitAct_OrderPlayerAttack(
    SquadMember *unit, ProjectileTarget *target,
    int originX, int originY, int guardX, int guardY);

void __fastcall Orders_ApplyTeamAttackUnit(
    SquadMember * /*unusedUnit*/,
    const FileRecord *command)
{
    int team = command->flags;
    const AttackUnitPayload *payload = &ORDERS_PAYLOAD(const AttackUnitPayload, command);
    ProjectileTarget target;
    UnitListIterator attackIter;
    UnitListIterator resetIter;
    SquadMember *unit;
    SquadMember *targetUnit;

    provisional_sub_6b7d0(&resetIter, &g_fileRecordLists2[team]);
    while ((unit = provisional_Iterate_06b7e0(&resetIter)) != 0) {
        if (unit->order == 0x12) {
            provisional_sub_a0e40(unit);
        }
        unit->queuedOrderType = 0;
    }

    targetUnit = Unit_FindByIdAndTeam(payload->targetUnitId, -1);
    if (!targetUnit) {
        return;
    }

    Target_InitFromEntity(&target, 2, targetUnit, 0, 0, 0);
    provisional_sub_6b7d0(&attackIter, &g_fileRecordLists2[team]);
    while ((unit = provisional_Iterate_06b7e0(&attackIter)) != 0) {
        *reinterpret_cast<int *>(unit->unknownc8) = 2;
        UnitAct_OrderPlayerAttack(unit, &target, unit->x, unit->y, -1, -1);
    }
}

} // extern "C"
