// LP64 override for src/recovery_cee70.cpp (OrderDispatch_HandleSetAlert).

#include "file_record.h"
#include "unit.h"

extern "C" void __fastcall provisional_sub_a0e40(SquadMember *unit);
extern "C" void __fastcall Unit_SetAlertMode(SquadMember *unit, unsigned int modeValue);

extern "C" void __fastcall OrderDispatch_HandleSetAlert(
    SquadMember *unit,
    const FileRecord *packet) {
    if (unit->order == 0x12) {
        provisional_sub_a0e40(unit);
    }
    unit->queuedOrderType = 0;
    Unit_SetAlertMode(unit, packet->payload[0]);
}
