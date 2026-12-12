// LP64 override for src/ai_squad_plan_resolve_match.cpp (AiSquadPlan_ResolveMatchSelection).
// Aligns AiTeamPlanState LP64 offsets with port/overrides/ai_squad_plan_update.cpp.

#include "linklist.h"

struct AiPlanContext;
struct AiSquadPartner;

struct AiPlanSquad {
    unsigned char unknown00[0x1c];
    int reservedAirWeight;      // +0x1c
    int reservedGroundWeight;   // +0x20
    unsigned char unknown24[0x10];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_52_0[24];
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
    unsigned char unknown00[4024];
    LinkList *selectedMatches;  // +4024
    int matchCursor;            // +4032
    int allocatedCount;         // +4036
#else
    unsigned char unknown00[0xe0];
    LinkList *selectedMatches;  // +0xe0
    int matchCursor;            // +0xe4
    int allocatedCount;         // +0xe8
#endif
};

extern "C" {
LinkList *__fastcall List_Create(void);
void __fastcall List_Delete(LinkList *list);
int __fastcall Squad_TransferHead(
    AiTeamPlanState *team, AiPlanSquad *source, AiPlanSquad *destination,
    int budget, int *count);
}

static inline int partnerBelowMinimum(AiSquadPartner *partner) {
    if (partner->assignedAirWeight >= partner->minAirWeight &&
        partner->assignedGroundWeight >= partner->minGroundWeight) {
        return 0;
    }
    return 1;
}

extern "C" int __fastcall AiSquadPlan_ResolveMatchSelection(
    AiPlanContext *context, AiTeamPlanState *team) {
    (void)context;
    int done = 1;
    AiSquadMatchEntry *bestMatch = 0;
    double bestPriority = 1000000000.0;
    int transferredCount = 0;
    int count;
    LinkList *revertedMatches = List_Create();

    for (int i = 0; i < team->selectedMatches->count; ++i) {
        AiSquadMatchEntry *entry = static_cast<AiSquadMatchEntry *>(
            List_At(team->selectedMatches, i));
        AiSquadPartner *partner = entry->partner;
        int belowMinimum = partnerBelowMinimum(partner);
        if (belowMinimum) {
            if (partner->priority < bestPriority) {
                bestPriority = partner->priority;
                bestMatch = entry;
                List_Clear(revertedMatches);
            }
            if (bestMatch->partner == entry->partner) {
                List_Prepend(revertedMatches, entry);
            }
        } else {
            partner->resolved = 1;
        }
    }

    if (bestMatch) {
        done = 0;
        bestMatch->partner->resolved = 1;
        for (int i = 0; i < revertedMatches->count; ++i) {
            AiSquadMatchEntry *entry = static_cast<AiSquadMatchEntry *>(
                List_At(revertedMatches, i));
            Squad_TransferHead(
                team, entry->squad, entry->sourceSquad,
                entry->squad->totalWeight, &count);

            entry->partner->assignedAirWeight -= entry->assignedAirWeight;
            entry->sourceSquad->reservedAirWeight -= entry->assignedAirWeight;
            entry->assignedAirWeight = 0;

            entry->partner->assignedGroundWeight -= entry->assignedGroundWeight;
            entry->sourceSquad->reservedGroundWeight -= entry->assignedGroundWeight;
            entry->assignedGroundWeight = 0;

            transferredCount += count;
            List_RemoveFirst(team->selectedMatches, entry);
            entry->onSelectedList = 0;
        }
    }

    List_Delete(revertedMatches);
    team->allocatedCount -= transferredCount;
    return done;
}
