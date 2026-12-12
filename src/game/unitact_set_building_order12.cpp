#include "unit.h"
#include "building_id.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall provisional_sub_64100(BuildId *ref);
void __fastcall Unit_StopMotion(SquadMember *unit);
extern unsigned g_gameTick;
extern const char provisional_condition_1f6478[];
extern const char provisional_path_1f647c[];
}

// Provisional identity; the embedded reference is observed at unit + 0x168.
// Its ownership within SquadMember's unknown region remains unestablished.
extern "C" void __fastcall provisional_Unitact_c_routine_at_0xa1fa0(SquadMember *unit) {
    if (!unit)
        Game_Assert(1164, provisional_path_1f647c, provisional_condition_1f6478);
    #ifdef DR_PORT_LP64
    if (provisional_sub_64100(reinterpret_cast<BuildId *>(&unit->sourceBuilding))) {
#else
    if (provisional_sub_64100(reinterpret_cast<BuildId *>(reinterpret_cast<char *>(unit) + 0x168))) {
#endif
        Unit_StopMotion(unit);
        unit->order = 12;
        unit->destinationX = 0;
        unit->orderTick = g_gameTick;
    }
}
