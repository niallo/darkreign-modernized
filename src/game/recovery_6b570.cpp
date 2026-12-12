// Retail RVA 0x6b570 (32 B), symbol @UnitTeamIterator_StartAll@4.
// Initializes a unit team iterator to scan all teams and primes it to the first unit.

struct UnitTeamIterator {
    int teamIndex;
    int listIndex;
    int maxTeam;
    int maxList;
    void *currentNode;
    void *currentUnit;
};

extern "C" {

void * __fastcall UnitTeamIterator_Prime(UnitTeamIterator *iter);

void * __fastcall UnitTeamIterator_StartAll(UnitTeamIterator *iter)
{
    iter->maxTeam = 7;
    iter->maxList = 6;
    iter->teamIndex = 0;
    iter->listIndex = 0;
    iter->currentNode = 0;
    iter->currentUnit = 0;
    return UnitTeamIterator_Prime(iter);
}

}
