// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x7eb70, 0x7ec27) (183 bytes).
// Provenance: provisional_sub_7eb70, in D:\Dev\Projects\DarkReign\Endcond.c
// (neighboring Endcond.c routine Endcond_CheckAllEnemiesDefeated at 0x7ecd0).
// Checks whether all non-allied teams have been defeated (no non-resource
// buildings remaining and no units beyond those attached to resource
// buildings), excluding teams with mutual ally relationship (4).

#include "team_data.h"

struct EndcondBuildingResourceSlot {
    int capacity;
    unsigned char reserved[0x1c];
};

struct EndcondBuildingType {
#ifdef DR_PORT_LP64
    unsigned char reserved00[452];
#else
    unsigned char reserved00[0x184];
#endif
    EndcondBuildingResourceSlot resourceSlots[5];
};

struct EndcondBuilding {
    EndcondBuildingType *type;
    unsigned char reserved04[0x8c];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_144_0[68];
#endif
    int attachedUnit;
};

struct BuildTeamIterator {
    unsigned storage[16];
};

extern "C" {
int __fastcall Team_GetRelationship(int first, int second);
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
EndcondBuilding *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
}

static inline int teamUnitCount(int teamIndex)
{
    return *reinterpret_cast<int *>(g_teamData[teamIndex].unknownE0 + 68);
}

static inline int isResourceBuilding(EndcondBuilding *building)
{
    for (int slot = 0; slot < 5; ++slot) {
        if (building->type->resourceSlots[slot].capacity > 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" int __fastcall Endcond_CheckAllEnemiesDefeatedAllied(int team)
{
    int allDefeated = 1;
    for (int otherTeam = 0; otherTeam < 8; ++otherTeam) {
        int exemptUnits = 0;
        if (Team_GetRelationship(otherTeam, team) == 4 &&
            Team_GetRelationship(team, otherTeam) == 4) {
            continue;
        }
        BuildTeamIterator iterator;
        BuildTeamIterator_Start(&iterator, otherTeam, 0);
        EndcondBuilding *building;
        while ((building = BuildTeamIterator_Next(&iterator)) != 0) {
            if (isResourceBuilding(building)) {
                if (building->attachedUnit) {
                    ++exemptUnits;
                }
            } else {
                allDefeated = 0;
            }
        }
        if (teamUnitCount(otherTeam) > exemptUnits) {
            allDefeated = 0;
            break;
        }
    }
    return allDefeated != 0;
}
