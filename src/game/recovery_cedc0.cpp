// LP64 override for src/recovery_cedc0.cpp (OrderDispatch_HandleBoardTransport).

#include "file_record.h"
#include "orders_payload_views.h"

struct UnitObject;

struct BoardTransportPayload {
    unsigned int targetUnitId;
};

extern "C" UnitObject *__fastcall Unit_FindByIdAndTeam(
    unsigned int unitId,
    unsigned int teamId);
extern "C" void __fastcall UnitAct_SetBoardTransportOrder(
    UnitObject *unit,
    UnitObject *transport);

extern "C" void __fastcall OrderDispatch_HandleBoardTransport(
    UnitObject *unit,
    const FileRecord *packet) {
    const BoardTransportPayload *payload = &ORDERS_PAYLOAD(const BoardTransportPayload, packet);
    UnitObject *transport = Unit_FindByIdAndTeam(payload->targetUnitId, packet->flags);
    if (transport != 0) {
        UnitAct_SetBoardTransportOrder(unit, transport);
    }
}
