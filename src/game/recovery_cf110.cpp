// LP64 override for src/recovery_cf110.cpp (Orders_UnloadGarrison, RVA 0xcf110).
// Uses canonical LP64 FileRecord (ORDERS_PAYLOAD).

#include "file_record.h"
#include "orders_payload_views.h"

struct GarrisonUnloadPayload {
    unsigned char unloadAll;
    unsigned char pad01[3];
    int buildingId;
};

extern "C" {
void *__fastcall Resource_FindById(int id);
void __fastcall Build_UnloadAllGarrisonUnits(void *build);
void __fastcall Build_UnloadFirstGarrisonUnit(void *build);

void __fastcall Orders_UnloadGarrison(const FileRecord *order) {
    const GarrisonUnloadPayload *p = &ORDERS_PAYLOAD(const GarrisonUnloadPayload, order);
    void *building = Resource_FindById(p->buildingId);
    if (building != 0) {
        if (p->unloadAll != 0) {
            Build_UnloadAllGarrisonUnits(building);
        } else {
            Build_UnloadFirstGarrisonUnit(building);
        }
    }
}
}
