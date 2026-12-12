// LP64 override for src/recovery_cec90.cpp (Order_AppendTrailWaypoint, RVA 0xcec90).
// Uses canonical LP64 FileRecord (payload at +16) and SquadMember::trail (pointer at +96).

#include "file_record.h"
#include "orders_payload_views.h"
#include "unit.h"

struct TrailWaypointOrderPayload {
    unsigned char trailIndex;
    unsigned char pad;
    unsigned short tileX;
    unsigned short tileY;
    unsigned short flags;
};

extern "C" {
void __fastcall provisional_Trail_AppendWaypoint(
    struct Trail *trail,
    unsigned int trailIndex,
    unsigned int tileX,
    unsigned int tileY,
    unsigned int flags);
}

extern "C" void __fastcall Order_AppendTrailWaypoint(
    SquadMember *unit,
    const FileRecord *record) {
    const TrailWaypointOrderPayload *payload =
        &ORDERS_PAYLOAD(const TrailWaypointOrderPayload, record);
    provisional_Trail_AppendWaypoint(
        unit->trail,
        payload->trailIndex,
        payload->tileX,
        payload->tileY,
        payload->flags);
}
