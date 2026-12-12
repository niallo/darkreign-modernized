// LP64 override for src/recovery_6e360.cpp (Unit_SumCargoWeight, RVA 0x6e360).
// Uses LP64 SquadMember cargoList (+976) and canonical UnitType::unknown1a0[12] (cargoWeight).

#include "unit.h"
#include "unit_type.h"
#include "unitlist.h"

struct UnitListIterator {
    unsigned char raw[0x40];
};

extern "C" {
void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, UnitList *list);
SquadMember *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);
int __fastcall Unit_SumCargoWeight(SquadMember *unit);
}

int __fastcall Unit_SumCargoWeight(SquadMember *unit) {
    UnitListIterator iter;
    int total = unit->type->unknown1a0[0x1ac - 0x1a0];
    UnitList *list = reinterpret_cast<UnitList *>(reinterpret_cast<unsigned char *>(unit) + 976);

    if (UnitList_GetCount(list) > 0) {
        SquadMember *child;
        provisional_sub_6b7d0(&iter, list);
        while ((child = provisional_Iterate_06b7e0(&iter)) != 0) {
            total += Unit_SumCargoWeight(child);
        }
    }
    return total;
}
