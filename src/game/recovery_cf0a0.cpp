// LP64 override for src/recovery_cf0a0.cpp (UnitOrder_DispatchSabotage).

#include "file_record.h"
#include "orders_payload_views.h"

struct ResourceIdPayload {
    int resourceId;
};

extern "C" {
void *__fastcall Resource_FindById(int resourceId);
void __fastcall UnitAct_SetSabotageOrder(void *unit, void *target);
}

extern "C" void __fastcall UnitOrder_DispatchSabotage(void *unit, const FileRecord *packet) {
    const ResourceIdPayload *payload = &ORDERS_PAYLOAD(const ResourceIdPayload, packet);
    void *target = Resource_FindById(payload->resourceId);
    if (target != 0) {
        UnitAct_SetSabotageOrder(unit, target);
    }
}
