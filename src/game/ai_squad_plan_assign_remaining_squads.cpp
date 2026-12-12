// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x97ac0, 0x97be2) (290 bytes), @AiSquadPlan_AssignRemainingSquads@8.
// Profile: vc42-squad.
// Semantic names and local layout views are provisional except where shared
// headers or retail evidence establish them.

#include "linklist.h"

struct AiPlanSquad {
    unsigned char unknown00[0x08];
    LinkList members;           // +0x08 (members.count at +0x10)
    unsigned char unknown1c[0x18];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_52_0[4];
#endif
    int totalWeight;            // +0x34
    unsigned char unknown38[0x08];
    int matchState0;            // +0x40
};

struct AiSquadPartner {
    unsigned char unknown00[0x60];
    AiPlanSquad *squad;         // +0x60
};

struct AiSquadMatchEntry {
    AiPlanSquad *squad;         // +0x00
    unsigned char unknown04[0x04];
    AiSquadPartner *partner;    // +0x08
    unsigned char unknown0c[0x14];
    int onSelectedList;         // +0x20
};

struct AiTeamPlanState {
#ifdef DR_PORT_LP64
    unsigned char unknown00[88];
    LinkList squads;            // +88 (40B -> +128, matches AiTeam::active_squads)
    unsigned char unknown38[216 - 128];
    AiSquadPartner ***grid;     // +216 (matches AiTeamView::grid)
    unsigned char unknownE0[3988 - 224];
    int remainingAssigned;      // +3988
    unsigned char unknown130[4024 - 3992];
    LinkList *selectedMatches;  // +4024
#else
    unsigned char unknown00[0x1c];
    LinkList squads;            // +0x1c (squads.count at +0x24)
    unsigned char unknown30[0x5c];
    AiSquadPartner ***grid;     // +0x8c
    unsigned char unknown90[0x38];
    int remainingAssigned;      // +0xc8
    unsigned char unknowncc[0x14];
    LinkList *selectedMatches;  // +0xe0
#endif
};

struct AiPlanContext {
    AiTeamPlanState *teams[9];  // +0x00
    int rows;                   // +0x24
    int cols;                   // +0x28
};

extern "C" {
void __fastcall Squad_Delete(AiPlanSquad *squad);
void __fastcall Squad_Attach(AiPlanSquad *squad, AiSquadPartner *partner);
int __fastcall Squad_TransferHead(
    AiTeamPlanState *team, AiPlanSquad *source, AiPlanSquad *destination,
    int budget, int *count);
}

extern "C" int __fastcall AiSquadPlan_AssignRemainingSquads(
    AiPlanContext *context, AiTeamPlanState *team) {
    if (team->remainingAssigned || !team->grid) {
        return 0;
    }

    for (int row = 0; row < context->rows; ++row) {
        if (!team->grid[row]) continue;
        for (int col = 0; col < context->cols; ++col) {
            AiSquadPartner *cell = team->grid[row][col];
            if (!cell) continue;
            AiPlanSquad *squad = cell->squad;
            if (squad && !squad->matchState0) {
                cell->squad = 0;
            }
        }
    }

    if (!team->selectedMatches) {
        team->remainingAssigned = 1;
        return 1;
    }

    int transferredCount;
    for (int i = 0; i < team->selectedMatches->count; ++i) {
        AiSquadMatchEntry *entry = static_cast<AiSquadMatchEntry *>(
            List_At(team->selectedMatches, i));
        List_Prepend(&team->squads, entry->squad);
        entry->onSelectedList = 1;
        if (!entry->partner->squad) {
            Squad_Attach(entry->squad, entry->partner);
        } else {
            Squad_TransferHead(
                team, entry->squad, entry->partner->squad,
                entry->squad->totalWeight, &transferredCount);
        }
    }

    for (int j = team->squads.count - 1; j >= 0; --j) {
        AiPlanSquad *squad = static_cast<AiPlanSquad *>(List_At(&team->squads, j));
        if (squad->members.count <= 0) {
            List_RemoveFirst(&team->squads, squad);
            Squad_Delete(squad);
        }
    }

    team->remainingAssigned = 1;
    return 1;
}
