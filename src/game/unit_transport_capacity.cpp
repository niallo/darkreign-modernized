// LP64 override for src/unit_transport_capacity.cpp (Unit_CanTransportUnit, RVA 0x6e410).
// Uses LP64 SquadMember cargoList (+976) and canonical UnitType fields.

#include "unit.h"
#include "unit_type.h"
#include "unitlist.h"
#include "unitlist_layout.h"

struct UnitListIterator {
    unsigned char raw[0x40];
};

static inline UnitList *unitCargoList(SquadMember *unit) {
    return reinterpret_cast<UnitList *>(reinterpret_cast<unsigned char *>(unit) + 976);
}

static inline unsigned char unitTypeCargoWeight(UnitType *type) {
    return type->unknown1a0[0x1ac - 0x1a0];
}

static inline unsigned char unitTypeMaxCargoCount(UnitType *type) {
    return type->unknown1af[0];
}

static inline unsigned char unitTypeMaxCargoWeight(UnitType *type) {
    return type->unknown1af[1];
}

extern "C" {
void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, const UnitList *list);
SquadMember *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);
int __fastcall Unit_SumCargoWeight(SquadMember *unit);
}

static inline int unitTotalCargoWeight(SquadMember *unit) {
    int totalWeight = (int)unitTypeCargoWeight(unit->type);
    UnitList *cargo = unitCargoList(unit);
    if ((int)UnitList_GetCount(cargo) > 0) {
        UnitListIterator iter;
        provisional_sub_6b7d0(&iter, cargo);
        SquadMember *nested;
        while ((nested = provisional_Iterate_06b7e0(&iter)) != 0) {
            totalWeight += Unit_SumCargoWeight(nested);
        }
    }
    return totalWeight;
}

extern "C" int __fastcall Unit_CanTransportUnit(SquadMember *transport, SquadMember *passenger) {
    UnitList *cargo = unitCargoList(transport);
    if ((int)UnitList_GetCount(cargo) < (int)unitTypeMaxCargoCount(transport->type)) {
        int totalWeight = unitTotalCargoWeight(passenger);
        if ((int)unitTypeMaxCargoWeight(transport->type) >= totalWeight) {
            return 1;
        }
    }
    return 0;
}
