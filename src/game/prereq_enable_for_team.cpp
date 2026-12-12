// LP64 override for src/prereq_enable_for_team.cpp (Prereq_EnableForTeam, RVA 0xc2b30).
// Uses canonical 128-byte LP64 PrereqRecord matching port/overrides/prereq_init.cpp
// so scenario tech-tree unlocks write to the true enabled/available arrays.

#include "building_full.h"

struct PrereqEquivalentNode {
    unsigned short prereqId;
    unsigned short side;
    PrereqEquivalentNode *next;
};

struct PrereqRecord {
    unsigned char kind;
    unsigned char unknown01[3];
    BuildingType *building;
    unsigned char side;
    unsigned char unknown09[3];
    unsigned short *requiredPrereqs;
    unsigned short *directPrereqs;
    unsigned short *producerPrereqs;
    PrereqEquivalentNode *equivalents;
    unsigned int unitCount[9];
    unsigned char hasPrereqs[9];
    unsigned char canBuild[9];
    unsigned char enabled[9];
    unsigned char available[9];
};

extern "C" {
extern PrereqRecord *g_prereqRecords;
void __fastcall Prereq_RefreshTeam(unsigned char team);
}

extern "C" void __fastcall Prereq_EnableForTeam(unsigned short id, unsigned char team) {
    if (g_prereqRecords[id].kind == 0) {
        if (!g_prereqRecords[id].enabled[team]) {
            g_prereqRecords[id].enabled[team] = 1;
            g_prereqRecords[id].available[team] = 1;
            Prereq_RefreshTeam(team);
        }
    } else if (g_prereqRecords[id].kind == 1) {
        int changed = 0;
        BuildingType *cur = g_prereqRecords[id].building;
        while (cur) {
            if (!g_prereqRecords[cur->prereqId].enabled[team]) {
                g_prereqRecords[cur->prereqId].enabled[team] = 1;
                g_prereqRecords[cur->prereqId].available[team] = 1;
                changed = 1;
            }
            cur = cur->upgradeType;
        }
        if (changed) {
            Prereq_RefreshTeam(team);
        }
    }
}
