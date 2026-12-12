// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x7ecd0, 0x7ee42) (370 bytes).
// Provenance: provisional_sub_7ecd0, in D:\Dev\Projects\DarkReign\Endcond.c
// (neighboring Endcond.c routines at 0x7eb70, 0x7ec30, and 0x7ee50).
// Checks whether all opposing teams have been defeated (no non-resource
// buildings remaining and no units beyond those attached to resource
// buildings). When allied victory is active ((networkActive() || slot_34f294)
// && slot_34f176), mutual allies (relationship == 4 in both directions) are
// excluded; otherwise only the queried team itself is excluded.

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
extern int g_tacticsUsePrimarySession;              // RVA 0x34f294 (skirmish / multiplayer mode flag)
extern unsigned char g_teamLockRelationships;    // RVA 0x34f176 (allied victory / share flag)

int __fastcall NetSession_IsActive();
int __fastcall Team_GetRelationship(int first, int second);
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
EndcondBuilding *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
}

static inline int teamUnitCount(int teamIndex)
{
    return *reinterpret_cast<int *>(g_teamData[teamIndex].unknownE0 + 68);
}

static inline int isAlliedVictoryEnabled()
{
    return (NetSession_IsActive() || g_tacticsUsePrimarySession) && g_teamLockRelationships;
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

static inline int checkEnemiesDefeatedAllied(int team)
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

static inline int checkEnemiesDefeatedSolo(int team)
{
    int allDefeated = 1;
    for (int otherTeam = 0; otherTeam < 8; ++otherTeam) {
        int exemptUnits = 0;
        if (team == otherTeam) {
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

extern "C" int __fastcall Endcond_CheckAllEnemiesDefeated(int team)
{
    int alliedVictory = isAlliedVictoryEnabled();
    if (alliedVictory) {
        return checkEnemiesDefeatedAllied(team);
    }
    return checkEnemiesDefeatedSolo(team);
}
