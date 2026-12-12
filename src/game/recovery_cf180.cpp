#include "state_views.h"
// LP64 override for src/recovery_cf180.cpp (Orders_ApplyTemporalGate, RVA 0xcf180).
// Uses canonical LP64 FileRecord (ORDERS_PAYLOAD) and Building (building_full.h).

#include "building_full.h"
#include "file_record.h"
#include "orders_payload_views.h"

struct TemporalGatePayload {
    int buildingId;
    unsigned short targetX;
    unsigned short targetY;
};

extern "C" {
Building *__fastcall Resource_FindById(int buildingId);
void __fastcall Build_TriggerTemporalGate(Building *building, unsigned int targetX, unsigned int targetY);

void __fastcall Orders_ApplyTemporalGate(const FileRecord *order) {
    const TemporalGatePayload *p = &ORDERS_PAYLOAD(const TemporalGatePayload, order);
    Building *building = Resource_FindById(p->buildingId);
    if (building != 0 && g_buildingStateAllowDeploy[building->state] != 0) {
        Build_TriggerTemporalGate(building, p->targetX, p->targetY);
    }
}
}
