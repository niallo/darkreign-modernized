// GOG 2.1.0.46 DKREIGN.EXE RVA [0xc65f0, 0xc661e) (46 bytes).
// Semantic recovery for @Build_ClearTeamPlacementCache@0.
#include "building_full.h"

struct BuildTeamIterator {
    unsigned storage[16];
};

extern "C" {
void __fastcall BuildTeamIterator_Start(
    BuildTeamIterator *iterator, int team, int relationshipMask);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
}

extern "C" void __fastcall Build_ClearTeamPlacementCache(void)
{
    BuildTeamIterator iterator;
    Building *building;

    BuildTeamIterator_Start(&iterator, 0, 7);
    while ((building = BuildTeamIterator_Next(&iterator)) != 0) {
        building->unknown144[0x150 - 0x144] = 0;
    }
}
