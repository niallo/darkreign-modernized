// LP64 override for src/unitmisc_forward_attached_value.cpp (provisional_Unitmisc_c_routine_at_0x6fd10).
// On LP64, SquadMember::buildingPackage is at byte offset 320 (not i386 0xf8).
#include "unit.h"

namespace {
struct UnitmiscAttachedPrefix {
    int field00;
};
}

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char retail_source_path_001e691c[];
extern const char unitCondition6fd10[];
void __fastcall UnitAct_OrderBuild(SquadMember *unit, int selector, int x, int y);
}

extern "C" void __fastcall provisional_Unitmisc_c_routine_at_0x6fd10(
    SquadMember *unit, int x, int y) {
    if (!unit)
        Game_Assert(2349, retail_source_path_001e691c, unitCondition6fd10);
    UnitmiscAttachedPrefix *attached = *reinterpret_cast<UnitmiscAttachedPrefix **>(
        reinterpret_cast<unsigned char *>(unit) + 320);
    if (!attached) return;
    UnitAct_OrderBuild(unit, attached->field00, x, y);
}
