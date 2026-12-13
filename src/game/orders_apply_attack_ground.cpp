// LP64 override for src/orders_apply_attack_ground.cpp (Orders_ApplyAttackGround, RVA 0xce850).
// Uses canonical LP64 FileRecord, SquadMember, UnitType, and 32-byte TargetRecord buffer.

#include "file_record.h"
#include "orders_payload_views.h"
#include "projectile.h"
#include "unit.h"
#include "unit_type.h"

struct Building;

struct OrdersAttackGroundPayload {
    unsigned short x;
    unsigned short y;
    unsigned char mode;
};

extern "C" {
void __fastcall Target_InitFromEntity(
    ProjectileTarget *target,
    int mode,
    SquadMember *unit,
    Building *building,
    int x,
    int y);
void __fastcall provisional_sub_a0e40(SquadMember *unit);
void __fastcall UnitAct_OrderPlayerAttack(
    SquadMember *unit,
    ProjectileTarget *target,
    int originX,
    int originY,
    int guardX,
    int guardY);
}

extern "C" void __fastcall Orders_ApplyAttackGround(
    SquadMember *unit,
    const FileRecord *record) {
    alignas(8) unsigned char targetBuf[32] = {};
    ProjectileTarget *target = reinterpret_cast<ProjectileTarget *>(targetBuf);
    const OrdersAttackGroundPayload *payload =
        &ORDERS_PAYLOAD(const OrdersAttackGroundPayload, record);

    Target_InitFromEntity(target, 1, 0, 0, payload->x, payload->y);
    if (unit->order == 0x12) {
        provisional_sub_a0e40(unit);
    }
    unit->queuedOrderType = 0;
    provisional_sub_a0e40(unit);

    if (payload->mode == 1 ||
        (payload->mode == 2 && unit->type->defaultAttackMode == 1)) {
        *reinterpret_cast<int *>(unit->unknownc8) = 0;
    } else {
        *reinterpret_cast<int *>(unit->unknownc8) = 2;
    }

    UnitAct_OrderPlayerAttack(unit, target, unit->x, unit->y, -1, -1);
}
