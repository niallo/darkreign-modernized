// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x35b40, 0x35bf6) (182 bytes).
// Retail source file: D:\Dev\Projects\DarkReign\ap.c (first routine, immediately preceding Ap_Shutdown at 0x35c00).
// Queue hint / provisional symbol: @provisional_sub_35b40@0 (semantic name: Ap_Init).
// Compiler profile: vc42-squad.
//
// Initializes the AP (auto-production) subsystem: resets g_apActive, checks
// g_apEnabledFlag, clears all per-team/per-unit-type AP entries (9 teams x
// Units_UnitTypeCount() unit types), registers all existing buildings into
// candidate lists and primary building assignments, and resets g_apFreeNodes.

#include "building_id.h"
#include "genllist_types.h"
#include "unitinit.h"

struct BuildTeamIterator {
    unsigned storage[16];
};

struct ApNode {
    union {
        ApNode *next;
        BuildId reference;
    };
};

struct ApEntry {
    BuildId primary;
    GenList *upflist;
    int usersetprimary;
    int allpaused;
    int primarypaused;
    GenList *pausedlist;
};

extern "C" {
extern unsigned char g_apEnabledFlag;
extern int g_apActive;
extern ApEntry g_apEntries[9][200];
ApNode *g_apFreeNodes = {};

void __fastcall provisional_Buildid_064040(BuildId *ref);
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
void __fastcall Ap_BuildCandidateList(Building *building);
void __fastcall Ap_AssignPrimaryBuilding(Building *building, int value, int force);
}

extern "C" void __fastcall Ap_Init() {
    int team;
    int unitType;
    Building *building;
    BuildTeamIterator iterator;

    g_apActive = 0;
    if (!g_apEnabledFlag) {
        return;
    }

    g_apActive = 1;
    for (team = 0; team < 9; ++team) {
        for (unitType = 0; unitType < Units_UnitTypeCount(); ++unitType) {
            ApEntry *entry = &g_apEntries[team][unitType];
            provisional_Buildid_064040(&entry->primary);
            entry->usersetprimary = 0;
            entry->upflist = 0;
            entry->allpaused = 0;
            entry->primarypaused = 0;
            entry->pausedlist = 0;
        }
    }

    BuildTeamIterator_Start(&iterator, 0, 7);
    while ((building = BuildTeamIterator_Next(&iterator)) != 0) {
        Ap_BuildCandidateList(building);
        Ap_AssignPrimaryBuilding(building, 0, 0);
    }

    g_apFreeNodes = 0;
}
