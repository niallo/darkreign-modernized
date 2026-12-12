// LP64 override for src/recovery_ced60.cpp (Order_MorphUnit).

#include "file_record.h"
#include "orders_payload_views.h"

struct MorphPayload {
    unsigned char targetTypeId;
    unsigned char morphFlags;
};

extern "C" {
void *__fastcall Units_GetUnitType(unsigned int typeId);
void __fastcall UnitAct_OrderMorph(void *unit, void *targetType, unsigned int morphFlags);
}

extern "C" void __fastcall Order_MorphUnit(void *unit, const FileRecord *packet)
{
    const MorphPayload *payload = &ORDERS_PAYLOAD(const MorphPayload, packet);
    Units_GetUnitType(payload->targetTypeId);
    UnitAct_OrderMorph(unit, Units_GetUnitType(payload->targetTypeId), payload->morphFlags);
}
