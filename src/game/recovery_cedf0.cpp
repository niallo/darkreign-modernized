// LP64 override for src/recovery_cedf0.cpp (OrderDispatch_HandleHarvestResource).
// Uses canonical LP64 FileRecord payload offset.

#include "file_record.h"
#include "orders_payload_views.h"

struct UnitObject;
struct ResourceNode;

struct HarvestResourcePayload {
    unsigned int resourceId;
};

extern "C" ResourceNode *__fastcall Resource_FindById(unsigned int resourceId);
extern "C" void __fastcall Unit_StartEnterBuildingOrder(
    UnitObject *unit,
    ResourceNode *resource);

extern "C" void __fastcall OrderDispatch_HandleHarvestResource(
    UnitObject *unit,
    const FileRecord *packet) {
    const HarvestResourcePayload *payload = &ORDERS_PAYLOAD(const HarvestResourcePayload, packet);
    ResourceNode *resource = Resource_FindById(payload->resourceId);
    if (resource != 0) {
        Unit_StartEnterBuildingOrder(unit, resource);
    }
}
