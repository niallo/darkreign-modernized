// GOG 2.1.0.46 DKREIGN.EXE RVA 0xcfbb0, 71 retail bytes ([0xcfbb0, 0xcfbf7)).
// Original function name unknown (queue provenance: provisional_sub_cfbb0).
// Orders.c handler (called from order dispatch at RVA 0xd0fd5) that looks up a
// building by ID, verifies team ownership against the order's team byte, and
// updates the building's rally and exit coordinates.

#include "building_full.h"
#include "file_record.h"

struct OrdersBuildingRallyPayload {
    int buildingId;            // FileRecord +0x08
    unsigned short tileX;      // FileRecord +0x0c
    unsigned short tileY;      // FileRecord +0x0e
};

extern "C" {

Building *__fastcall Resource_FindById(int buildingId);  // RVA 0xcb4e0

void __fastcall Orders_SetBuildingRallyPoint(FileRecord *order) {
    Building *building = Resource_FindById(
        reinterpret_cast<OrdersBuildingRallyPayload *>(order->payload)->buildingId);
    if (building && building->team == order->flags) {
        OrdersBuildingRallyPayload *payload =
            reinterpret_cast<OrdersBuildingRallyPayload *>(order->payload);
        building->rallyX = payload->tileX;
        building->rallyY = payload->tileY;
        building->exitX = payload->tileX;
        building->exitY = payload->tileY;
    }
}

}  // extern "C"
