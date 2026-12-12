// Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0xa0d00 (76 B).
// Queue provisional symbol: provisional_sub_a0d00.
// Semantic name: Unit_CanLoadTargetUnit.

struct UnitTypeRecord {
    unsigned char reserved00[0xce4];
    unsigned int capabilityFlags;
};

struct UnitRecord {
    UnitTypeRecord *type;
    unsigned char reserved04[0xc];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char teamId;
};

extern "C" {
int __fastcall Unit_CanTransportUnit(UnitRecord *transportUnit, UnitRecord *passengerUnit);
int __fastcall Team_GetRelationship(unsigned int teamA, unsigned int teamB);
}

extern "C" int __fastcall Unit_CanLoadTargetUnit(UnitRecord *transportUnit, UnitRecord *passengerUnit) {
    if ((transportUnit->type->capabilityFlags & 0x1u) != 0 &&
        (passengerUnit->type->capabilityFlags & 0x400u) != 0 &&
        Unit_CanTransportUnit(transportUnit, passengerUnit) &&
        Team_GetRelationship(transportUnit->teamId, passengerUnit->teamId) != 4) {
        return 1;
    }
    return 0;
}
