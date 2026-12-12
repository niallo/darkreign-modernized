// GOG 2.1.0.46 DKREIGN.EXE RVA [0x79140, 0x791a6) (102 bytes).
// Queue provenance: provisional_sub_79140.
// Semantic name: UnitAct_AlertNearbyAlliesToAttack (original symbol name unresolved).
// Iterates friendly units within a square radius around attacker's tile
// coordinates and notifies each via UnitAct_RespondToAttack.

struct Unit {
    unsigned char pad00[0x12c];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_0[44];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_1[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_3[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_4[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_5[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_6[8];
#endif
    int tileX;                           // +0x12c
    int tileY;                           // +0x130
};

struct UnitAreaIterator {
    alignas(8) unsigned char opaque[72];
};

extern "C" {
void __fastcall UnitAreaIterator_Start(
    UnitAreaIterator *iterator,
    int team,
    int relationshipMask,
    int filterFlags,
    int minX,
    int minY,
    int maxX,
    int maxY);                           // RVA 0x6b820
Unit * __fastcall UnitAreaIterator_Next(UnitAreaIterator *iterator); // RVA 0x6ba70
void __fastcall UnitAct_RespondToAttack(Unit *unit, Unit *attacker, int flags); // RVA 0xa3bd0

void __fastcall UnitAct_AlertNearbyAlliesToAttack(int team, Unit *attacker, int radius)
{
    UnitAreaIterator iterator;
    Unit *unit;

    UnitAreaIterator_Start(
        &iterator,
        team,
        0,
        6,
        attacker->tileX - radius,
        attacker->tileY - radius,
        attacker->tileX + radius,
        attacker->tileY + radius);

    while ((unit = UnitAreaIterator_Next(&iterator)) != 0) {
        UnitAct_RespondToAttack(unit, attacker, 0);
    }
}
}
