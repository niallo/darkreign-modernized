// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x97640, 0x9776c) (300 bytes), @AiSquadPlan_SelectBestMatches@8.
// Profile: vc42-squad.
// Semantic names and local layout views are provisional except where shared
// headers or retail evidence establish them.

#include "linklist.h"

struct AiPlanContext;
struct AiSquadPartner;

struct SortedPointerList {
    void **entries;             // +0x00
    int count;                  // +0x04
    int capacity;               // +0x08
};

struct AiPlanSquad {
    unsigned char unknown00[4]; // +0x00
    short centerX;              // +0x04
    short centerY;              // +0x06
    LinkList members;           // +0x08 (count at +0x10)
    int reservedAirWeight;      // +0x1c
    int reservedGroundWeight;   // +0x20
    unsigned char unknown24[0x10];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_52_0[4];
#endif
    int totalWeight;            // +0x34
};

struct AiSquadPartner {
    float priority;             // +0x00
    unsigned char unknown04[0x44];
    int assignedAirWeight;      // +0x48
    int assignedGroundWeight;   // +0x4c
    int desiredAirWeight;       // +0x50
    int desiredGroundWeight;    // +0x54
    int minAirWeight;           // +0x58
    int minGroundWeight;        // +0x5c
    AiPlanSquad *squad;         // +0x60
    int resolved;               // +0x64
};

struct AiSquadMatchEntry {
    AiPlanSquad *squad;         // +0x00
    AiPlanSquad *sourceSquad;   // +0x04
    AiSquadPartner *partner;    // +0x08
    int assignedAirWeight;      // +0x0c
    int assignedGroundWeight;   // +0x10
    unsigned char unknown14[0x0c];
    int onSelectedList;         // +0x20
};

struct AiTeamPlanState {
#ifdef DR_PORT_LP64
    unsigned char unknown00[24];
    int pendingCount;           // +24
    unsigned char unknown14[4008 - 28];
    SortedPointerList *matchTable; // +4008
    LinkList *targetList;       // +4016
    LinkList *selectedMatches;  // +4024
    int matchCursor;            // +4032
    int allocatedCount;         // +4036
#else
    unsigned char unknown00[0x10];
    int pendingCount;           // +0x10
    unsigned char unknown14[0xc4];
    SortedPointerList *matchTable; // +0xd8
    LinkList *targetList;       // +0xdc
    LinkList *selectedMatches;  // +0xe0
    int matchCursor;            // +0xe4
    int allocatedCount;         // +0xe8
#endif
};

extern "C" {
void *__fastcall SortedPointerList_Get(const SortedPointerList *list, int index);
int __fastcall Squad_TransferEligible(
    AiTeamPlanState *team, AiPlanSquad *source, AiPlanSquad *destination,
    int budget, int *count, AiSquadPartner *partner, int *airWeight,
    int *groundWeight);
}

extern "C" void __fastcall AiSquadPlan_SelectBestMatches(
    AiPlanContext *context, AiTeamPlanState *team) {
    (void)context;
    int remaining = team->pendingCount - team->allocatedCount;

    for (int i = team->matchTable->count - 1; i >= 0 && remaining > 0; --i) {
        AiSquadMatchEntry *entry = static_cast<AiSquadMatchEntry *>(
            SortedPointerList_Get(team->matchTable, i));
        if (!entry) {
            continue;
        }
        if (entry->partner->resolved) {
            continue;
        }

        int availableWeight = entry->sourceSquad->totalWeight;
        if (entry->sourceSquad->members.count <= 0) {
            continue;
        }

        int neededWeight =
            (entry->partner->desiredAirWeight - entry->partner->assignedAirWeight) +
            (entry->partner->desiredGroundWeight - entry->partner->assignedGroundWeight);
        if (neededWeight <= 0) {
            continue;
        }

        int budget = (neededWeight < availableWeight) ? neededWeight : availableWeight;
        int groundWeight;
        int airWeight;
        int count;

        if (Squad_TransferEligible(
                team, entry->sourceSquad, entry->squad, budget, &count,
                entry->partner, &airWeight, &groundWeight) > 0) {
            entry->assignedAirWeight = airWeight;
            entry->partner->assignedAirWeight += airWeight;
            entry->sourceSquad->reservedAirWeight += airWeight;

            entry->assignedGroundWeight = groundWeight;
            entry->partner->assignedGroundWeight += groundWeight;
            entry->sourceSquad->reservedGroundWeight += groundWeight;

            remaining -= count;
            if (!entry->onSelectedList) {
                entry->onSelectedList = 1;
                List_Prepend(team->selectedMatches, entry);
            }
        }
    }

    team->allocatedCount = team->pendingCount - remaining;
}
