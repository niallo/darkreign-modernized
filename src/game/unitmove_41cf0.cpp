// GOG 2.1.0.46 DKREIGN.EXE RVA 0x41cf0, extent [0x41cf0, 0x41d6e) (126 bytes).
// Original name and unit field names at +0x36..+0x3e and +0x100 remain provisional.

#include "unit.h"
#include "unit_part.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_sub_67a20(UnitPart *part, int team);
void __fastcall UnitPart_ApplyTypeDrawInfo(UnitPart *part);
void __fastcall UnitPart_Show(UnitPart *part);
void __fastcall Unit_UpdateShadowDisplay(SquadMember *unit);

extern const char condition41cf0[];
extern const char file41cf0[];
}

extern "C" void __fastcall provisional_sub_41cf0(SquadMember *unit) {
    if (!unit)
        Game_Assert(1725, file41cf0, condition41cf0);

    int state = *reinterpret_cast<int *>(unit->unknowne4 + (0x100 - 0xe4));
    if (state == 2 || state == 3) {
        for (int i = 0; i < 9; ++i)
            unit->unknown1c[(0x36 - 0x1c) + i] = unit->teamIndex;

        for (UnitPart *part = unit->parts; part; part = part->next) {
            provisional_sub_67a20(part, unit->teamIndex);
            UnitPart_ApplyTypeDrawInfo(part);
            UnitPart_Show(part);
        }

        Unit_UpdateShadowDisplay(unit);
        *reinterpret_cast<int *>(unit->unknowne4 + (0x100 - 0xe4)) = 0;
    }
}
