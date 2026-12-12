// LP64 override for src/recovery_cecf0.cpp (OrderDispatch_HandleMoveToTile).
// Uses canonical LP64 FileRecord payload offset.

#include "file_record.h"
#include "orders_payload_views.h"

struct UnitObject;

struct MoveToTilePayload {
    unsigned char tileX;
    unsigned char tileY;
};

extern "C" void __fastcall UnitAct_SetMoveToTileOrder(
    UnitObject *unit,
    unsigned int tileY,
    unsigned int tileX);

extern "C" void __fastcall OrderDispatch_HandleMoveToTile(
    UnitObject *unit,
    const FileRecord *packet) {
    const MoveToTilePayload *payload = &ORDERS_PAYLOAD(const MoveToTilePayload, packet);
    UnitAct_SetMoveToTileOrder(unit, payload->tileY, payload->tileX);
}
