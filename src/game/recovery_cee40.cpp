// LP64 override for src/recovery_cee40.cpp (OrderDispatch_HandleSetStance).

#include "file_record.h"
#include "unit.h"

extern "C" void __fastcall provisional_sub_a0e40(SquadMember *unit);
extern "C" void __fastcall Unit_SetStanceMode(SquadMember *unit, unsigned int modeValue);

extern "C" void __fastcall OrderDispatch_HandleSetStance(
    SquadMember *unit,
    const FileRecord *packet) {
    if (unit->order == 0x12) {
        provisional_sub_a0e40(unit);
    }
    unit->queuedOrderType = 0;
    Unit_SetStanceMode(unit, packet->payload[0]);
}
