// LP64 override for src/recovery_ceed0.cpp (Build_HandleStartUnitProductionOrder, RVA 0xceed0).
// Uses canonical LP64 FileRecord (ORDERS_PAYLOAD) and Building (building_full.h).

#include "building_full.h"
#include "file_record.h"
#include "orders_payload_views.h"

struct BuildStartUnitPayload {
    unsigned char unitTypeIndex;
    unsigned char pad01[3];
    int buildingId;
};

struct UnitTypeRecord;

extern "C" {
extern int g_viewTeam;
Building *__fastcall Resource_FindById(int id);
UnitTypeRecord *__fastcall Units_GetUnitType(int index);
void __fastcall Build_StartUnitProduction(Building *building, UnitTypeRecord *ut);

void __fastcall Build_HandleStartUnitProductionOrder(const FileRecord *order) {
    const BuildStartUnitPayload *p = &ORDERS_PAYLOAD(const BuildStartUnitPayload, order);
    Building *building = Resource_FindById(p->buildingId);
    UnitTypeRecord *unitType = Units_GetUnitType(p->unitTypeIndex);
    if (building != 0 && unitType != 0) {
        if (building->team == g_viewTeam) {
            building->unknown28c = 0;
        }
        Build_StartUnitProduction(building, unitType);
    }
}
}
