// LP64 override for src/ap_shutdown.cpp (Ap_Shutdown).
// Uses canonical Building from building_full.h so building->unknown278 matches
// Ap_BuildCandidateList / Ap_AssignPrimaryBuilding on LP64.

#include "building_full.h"
#include "genllist_types.h"
#include "unitinit.h"
#include <string.h>

struct BuildId {
    int id;
    Building *building;
};

struct Node {
    union {
        Node *next;
        BuildId reference;
    };
};

extern Node *free_nodes;

struct BuildTeamIterator {
    alignas(8) unsigned storage[18];
};

struct ApEntry {
    BuildId primary;
    GenList *buildings;
    int field0c;
    int unknown10[2];
    GenList *other;
};

extern "C" {
extern int g_apActive;
extern ApEntry apEntries[9][200];

void __fastcall Game_FreeSlot(void *slot);
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
void __fastcall provisional_sub_6ac30(GenList *list);
Node *__fastcall provisional_sub_6a7a0(GenList *list);
void __fastcall provisional_sub_6ae90(GenList *list);
void __fastcall GLL_Destroy(GenList *list, int destroyMode);
}

static inline void recycleApNode(GenList *list) {
    Node *node = provisional_sub_6a7a0(list);
    node->next = free_nodes;
    free_nodes = node;
}

static inline void destroyApList(GenList *&list) {
    if (!list)
        return;
    provisional_sub_6ac30(list);
    while (!GLL_OffRight(list)) {
        recycleApNode(list);
        provisional_sub_6ae90(list);
    }
    GLL_Destroy(list, -1);
    list = 0;
}

extern "C" void __fastcall Ap_Shutdown() {
    BuildTeamIterator iterator;
    Building *building;
    Node *node;
    int team;
    int unitType;

    if (!g_apActive)
        return;

    for (team = 0; team < 9; ++team) {
        for (unitType = 0; unitType < Units_UnitTypeCount(); ++unitType) {
            destroyApList(apEntries[team][unitType].buildings);
            destroyApList(apEntries[team][unitType].other);
        }
    }

    BuildTeamIterator_Start(&iterator, 0, 7);
    while ((building = BuildTeamIterator_Next(&iterator)) != 0) {
        GenList *refs = 0;
        memcpy(&refs, building->unknown278, sizeof(refs));
        destroyApList(refs);
        memcpy(building->unknown278, &refs, sizeof(refs));
    }

    node = free_nodes;
    while (node) {
        Node *current = node;
        node = node->next;
        Game_FreeSlot(&current);
    }
    free_nodes = 0;
    g_apActive = 0;
}
