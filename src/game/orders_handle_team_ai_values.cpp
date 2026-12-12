// LP64 override for src/orders_handle_team_ai_values.cpp.

#include "file_record.h"
#include "orders_payload_views.h"

namespace {

struct OrdersTeamAiValuesPayload {
    int aiValue1;
    int aiValue2;
    int aiValue0;
};

} // namespace

extern "C" {

void __fastcall provisional_Team_c_routine_at_0x1eb0(int team, int value);
void __fastcall provisional_Team_c_routine_at_0x1f00(int team, int value);
void __fastcall provisional_Team_001f50(int team, int value);

void __fastcall Orders_HandleTeamAiValues(const FileRecord *command) {
    int team = command->flags;
    const OrdersTeamAiValuesPayload *payload =
        &ORDERS_PAYLOAD(const OrdersTeamAiValuesPayload, command);
    if (payload->aiValue1 != 3) {
        provisional_Team_c_routine_at_0x1eb0(team, payload->aiValue1);
    }
    if (payload->aiValue0 != 3) {
        provisional_Team_001f50(team, payload->aiValue0);
    }
    if (payload->aiValue2 != 3) {
        provisional_Team_c_routine_at_0x1f00(team, payload->aiValue2);
    }
}

} // extern "C"
