// LP64 override for src/recovery_ce830.cpp (Unit_FaceOrderTarget).

#include "file_record.h"
#include "orders_payload_views.h"

struct Unit;
struct OrderTargetPayload {
    unsigned char pad00[2];
    unsigned short targetX;
    unsigned short targetY;
};

extern "C" void __fastcall Unit_FacePosition(Unit *unit, int targetX, int targetY);

extern "C" void __fastcall Unit_FaceOrderTarget(Unit *unit, const FileRecord *order) {
    const OrderTargetPayload *payload = &ORDERS_PAYLOAD(const OrderTargetPayload, order);
    Unit_FacePosition(unit, payload->targetX, payload->targetY);
}
