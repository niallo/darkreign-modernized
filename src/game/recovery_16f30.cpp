/*
 * Retail RVA: 0x16f30 (size 106 B)
 * Queue symbol: provisional_sub_16f30
 * Semantic name: Unit_NotifyAlliedTrackers
 *
 * Iterates over all units via UnitTeamIterator_StartAll / UnitTeamIterator_Next.
 * For each unit in state 1 targeting targetUnit (targetMode == 2, matching
 * pointer and serial) whose mutual team relationship with targetUnit is 4,
 * invokes provisional_sub_a0e40(unit).
 */

extern "C" {

struct UnitTeamIterator {
    unsigned char opaque[64];
};

struct UnitRecord {
    unsigned char pad00[4];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_4_0[4];
#endif
    unsigned int serial;         /* +0x04 */
    unsigned char pad08[8];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_1[4];
#endif
    unsigned char teamId;        /* +0x10 */
    unsigned char pad11[0x47];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_3[8];
#endif
    int activeState;             /* +0x58 */
    unsigned char pad5c[4];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_4[8];
#endif
    int targetMode;              /* +0x60 */
    UnitRecord* targetUnit;      /* +0x64 */
    unsigned int targetSerial;   /* +0x68 */
};

void __fastcall UnitTeamIterator_StartAll(UnitTeamIterator* iterator);
UnitRecord* __fastcall UnitTeamIterator_Next(UnitTeamIterator* iterator);
int __fastcall Team_GetMutualRelationship(int teamA, int teamB);
void __fastcall provisional_sub_a0e40(UnitRecord* unit);

void __fastcall Unit_NotifyAlliedTrackers(UnitRecord* targetUnit)
{
    UnitTeamIterator iterator;
    UnitRecord* unit;

    UnitTeamIterator_StartAll(&iterator);
    while ((unit = UnitTeamIterator_Next(&iterator)) != 0) {
        if (unit->activeState == 1 &&
            unit->targetMode == 2 &&
            unit->targetUnit == targetUnit &&
            unit->targetSerial == targetUnit->serial &&
            Team_GetMutualRelationship((int)unit->teamId, (int)targetUnit->teamId) == 4) {
            provisional_sub_a0e40(unit);
        }
    }
}

}
