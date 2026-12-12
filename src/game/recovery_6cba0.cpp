/*
 * Recovery unit for retail RVA 0x6cba0 (72 bytes, [0x6cba0, 0x6cbe8)).
 * Queue symbol: @Unit_FindByIdAndTeam@8
 */

struct UnitRecord {
    void *type;
    int id;
};

struct UnitTeamIterator {
    int state[16];
};

extern "C" {
void __fastcall UnitTeamIterator_Start(UnitTeamIterator *iter, int teamIndex, int a3, int a4);
void __fastcall UnitTeamIterator_StartAll(UnitTeamIterator *iter);
UnitRecord * __fastcall UnitTeamIterator_Next(UnitTeamIterator *iter);
UnitRecord * __fastcall Unit_FindByIdAndTeam(int unitId, int teamIndex);
}

UnitRecord * __fastcall Unit_FindByIdAndTeam(int unitId, int teamIndex) {
    UnitTeamIterator iter;
    UnitRecord *unit;

    if (teamIndex >= 0 && teamIndex < 9) {
        UnitTeamIterator_Start(&iter, teamIndex, 0, 6);
    } else {
        UnitTeamIterator_StartAll(&iter);
    }

    while ((unit = UnitTeamIterator_Next(&iter)) != 0) {
        if (unit->id == unitId) {
            return unit;
        }
    }
    return 0;
}
