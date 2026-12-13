// LP64 override for src/orders_build_footprint_check.cpp (Orders_ApplyAttackBuilding).
// Uses canonical LP64 FileRecord and SquadMember layouts.

#include "file_record.h"
#include "orders_payload_views.h"
#include "projectile.h"
#include "unit.h"
#include "unit_type.h"
#include "unitlist.h"
#include "unitlist_layout.h"

namespace {

struct AttackBuildingOrderPayload {
    int targetBuildingId;
    unsigned char attackMode;
};

struct UnitListIterator {
    unsigned int words[16];
};

} // namespace

extern "C" {

extern UnitList g_fileRecordLists2[9];

Building *__fastcall Resource_FindById(int buildingId);
void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, const UnitList *list);
SquadMember *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);
int __fastcall Build_FindNearestTargetTile(
    Building *building, SquadMember *unit, int *outX, int *outY);
void __fastcall Target_InitFromEntity(
    ProjectileTarget *target, int mode, SquadMember *unit, Building *building,
    int x, int y);
void __fastcall provisional_sub_a0e40(SquadMember *unit);
void __fastcall UnitAct_OrderPlayerAttack(
    SquadMember *unit, ProjectileTarget *target,
    int originX, int originY, int guardX, int guardY);

void __fastcall Orders_ApplyAttackBuilding(const FileRecord *command)
{
    int team = command->flags;
    const AttackBuildingOrderPayload *payload =
        &ORDERS_PAYLOAD(const AttackBuildingOrderPayload, command);
    int targetX;
    int targetY;
    alignas(8) unsigned char targetBuf[32] = {};
    ProjectileTarget *target = reinterpret_cast<ProjectileTarget *>(targetBuf);
    UnitListIterator iter;
    SquadMember *unit;
    Building *targetBuilding;

    targetBuilding = Resource_FindById(payload->targetBuildingId);
    if (!targetBuilding) {
        return;
    }

    provisional_sub_6b7d0(&iter, &g_fileRecordLists2[team]);

    while ((unit = provisional_Iterate_06b7e0(&iter)) != 0) {
        if (!Build_FindNearestTargetTile(targetBuilding, unit, &targetX, &targetY)) {
            continue;
        }

        Target_InitFromEntity(target, 3, 0, targetBuilding, targetX, targetY);

        if (unit->order == 0x12) {
            provisional_sub_a0e40(unit);
        }
        unit->queuedOrderType = 0;
        provisional_sub_a0e40(unit);

        if (payload->attackMode == 1 ||
            (payload->attackMode == 2 && unit->type->defaultAttackMode == 1)) {
            *reinterpret_cast<int *>(unit->unknownc8) = 0;
        } else {
            *reinterpret_cast<int *>(unit->unknownc8) = 2;
        }

        UnitAct_OrderPlayerAttack(unit, target, unit->x, unit->y, -1, -1);
    }
}

}
