// LP64 override for src/orders_transfer_unit_team.cpp (Orders_TransferUnitTeam, RVA 0xced10).
// Uses canonical LP64 FileRecord, SquadMember, UnitType, and g_teamData.

#include "file_record.h"
#include "orders_payload_views.h"
#include "team_data_full.h"
#include "unit.h"
#include "unit_type.h"

struct TeamTransferOrderPayload {
    unsigned char targetTeam;
};

extern "C" {
void __fastcall ChangeUnitTeam(SquadMember *unit, int team); // RVA 0x6d3a0

void __fastcall Orders_TransferUnitTeam(
    SquadMember *unit,
    const FileRecord *command) {
    const TeamTransferOrderPayload *payload =
        &ORDERS_PAYLOAD(const TeamTransferOrderPayload, command);
    UnitType *type = unit->type;
    unsigned int extFlags = *reinterpret_cast<const unsigned int *>(type->unknownce8);
    unsigned char side = type->unknownfa0[0];
    if (side > 3 || (extFlags & 1)) {
        if (!g_teamData[payload->targetTeam].expansionPermission) {
            return;
        }
    }
    ChangeUnitTeam(unit, payload->targetTeam);
}
}
