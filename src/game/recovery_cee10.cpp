// LP64 override for src/recovery_cee10.cpp (Order_SetUnitTenacity).

#include "file_record.h"
#include "unit.h"

extern "C" {
void __fastcall provisional_sub_a0e40(SquadMember *unit);
void __fastcall Unit_SetTenacity(SquadMember *unit, unsigned int tenacity);
}

extern "C" void __fastcall Order_SetUnitTenacity(SquadMember *unit, const FileRecord *packet)
{
    if (unit->order == 0x12) {
        provisional_sub_a0e40(unit);
    }
    unit->queuedOrderType = 0;
    Unit_SetTenacity(unit, packet->payload[0]);
}
