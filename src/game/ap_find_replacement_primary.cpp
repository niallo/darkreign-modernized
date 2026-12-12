#include "dr_types.h"
// Reconstruction of Ap_FindReplacementPrimary from ap.c.
// Target: GOG 2.1.0.46 decoded DKREIGN.EXE [0x362c0, 0x36353), 147 bytes.
// Existing binding: @Ap_FindReplacementPrimary@4.
// Compiler profile: vc42-squad.

#include <stddef.h>

struct ApBuildingType {
    unsigned char unknown00[0x29c];
    ApBuildingType *upgradeFrom; // +0x29c
};

struct ApBuilding {
    ApBuildingType *type;        // +0x00
    unsigned char unknown04[0x4c - 0x04];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_76_0[64];
#endif
    int id;                      // +0x4c

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_1[4];
#endif
    int team;                    // +0x50
    int state;                   // +0x54
};

struct BuildTeamIterator {
    unsigned storage[16];
};

DR_I386_SIZE_CHECK(DrApBuildingTypeUpgradeFromCheck, offsetof(ApBuildingType, upgradeFrom) == 0x29c);
DR_I386_SIZE_CHECK(DrApBuildingStateCheck, offsetof(ApBuilding, state) == 0x54);

extern "C" {
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
ApBuilding *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
int __fastcall Build_IsAvailable(ApBuilding *building);

ApBuilding *__fastcall Ap_FindReplacementPrimary(ApBuilding *building)
{
    BuildTeamIterator iterator;
    ApBuilding *candidate;
    ApBuilding *found = 0;

    BuildTeamIterator_Start(&iterator, building->team, 0);
    while (!found && (candidate = BuildTeamIterator_Next(&iterator)) != 0) {
        if (building->id == candidate->id) {
            continue;
        }
        ApBuildingType *candidateBase = candidate->type;
        while (candidateBase->upgradeFrom) {
            candidateBase = candidateBase->upgradeFrom;
        }
        ApBuildingType *buildingBase = building->type;
        while (buildingBase->upgradeFrom) {
            buildingBase = buildingBase->upgradeFrom;
        }
        if (buildingBase == candidateBase) {
            if (Build_IsAvailable(candidate) || candidate->state == 6) {
                return candidate;
            }
        }
    }

    return 0;
}
}
