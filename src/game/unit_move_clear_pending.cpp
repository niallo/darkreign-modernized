#include "unit.h"
// Provisional layout view: only these offsets are established by the retail span.
extern "C" void __fastcall Game_Assert(int, const char *, const char *);
extern "C" const char provisional_condition_1d6110[];
extern "C" const char provisional_path_1d6114[];
extern "C" void __fastcall provisional_Unitmove_042390(SquadMember *u) {
    if (!u) Game_Assert(2185, provisional_path_1d6114, provisional_condition_1d6110);
    if (u->motionState == 8) {
        *reinterpret_cast<unsigned *>(u->unknown190) = 0;
        u->pendingAction = 9;
    }
}
