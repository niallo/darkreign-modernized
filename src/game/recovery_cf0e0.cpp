// LP64 override for src/recovery_cf0e0.cpp (Orders_ApplyUnitOrderMode8).

#include "file_record.h"
#include "orders_payload_views.h"

struct OrderTargetIdPayload {
    int targetId;
};

extern "C" {
void *__fastcall Resource_FindById(int id);
void __fastcall UnitAct_SetOrderMode8(void *unit, void *arg);
}

extern "C" void __fastcall Orders_ApplyUnitOrderMode8(void *unit, const FileRecord *packet)
{
    const OrderTargetIdPayload *payload = &ORDERS_PAYLOAD(const OrderTargetIdPayload, packet);
    if (payload->targetId == -1) {
        UnitAct_SetOrderMode8(unit, 0);
        return;
    }
    void *target = Resource_FindById(payload->targetId);
    if (target != 0) {
        UnitAct_SetOrderMode8(unit, target);
    }
}
