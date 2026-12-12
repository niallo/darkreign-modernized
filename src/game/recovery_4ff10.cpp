#include "linklist.h"
#include "save.h"

// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x4ff10, 0x50020).
// Former queue name: provisional_sub_4ff10. Tail-called by RVA 0x8c91a.
// Registers AI build state for saving; original function name is unknown.
// ListCell's shared header forward declaration is completed using the layout
// independently used by Save_RegisterResourceDataCllNode (RVA 0x814d0).
struct ListCell {
    void *data;
    ListCell *next;
    ListCell *prev;
};
struct BuildReservation {
    short x, y, width, height;
};

extern "C" {
extern int proposed_counts[9];
extern int ownerClearStates[9];
extern BuildReservation g_buildReservations[9][32];
extern unsigned char g_buildReservationUsed[9][32];
extern int *g_aibuildConstructionCounts[9];
extern int g_gridBuildingTypeCount;
extern LinkList g_resourceLists[2];
int __fastcall Units_UnitTypeCount();
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall Save_RegisterResourceDataCllHeader(LinkList *list);
void __fastcall Save_RegisterResourceDataCllNode(ListCell *node);
}

extern "C" void __fastcall AiBuild_RegisterSaveState()
{
    Save_RegisterBlock(1, proposed_counts, 3, sizeof(proposed_counts));
    Save_RegisterBlock(1, ownerClearStates, 3, sizeof(ownerClearStates));
    Save_RegisterBlock(1, g_buildReservations, 0x91, sizeof(g_buildReservations));
    Save_RegisterBlock(1, g_buildReservationUsed, 0x91, sizeof(g_buildReservationUsed));
    Save_RegisterBlock(1, g_aibuildConstructionCounts, 1, sizeof(g_aibuildConstructionCounts));
    for (int **counts = g_aibuildConstructionCounts;
         counts < g_aibuildConstructionCounts + 9; ++counts) {
        Save_RegisterPointer(counts, *counts, 1);
        int *teamCounts = *counts;
        if (teamCounts) {
            unsigned count = Units_UnitTypeCount() + g_gridBuildingTypeCount + 1;
            Save_RegisterBlock(0, teamCounts, 3, count * sizeof(int));
        }
    }
    for (LinkList *list = g_resourceLists; list < g_resourceLists + 2; ++list) {
        Save_RegisterResourceDataCllHeader(list);
        Save_RegisterBlock(1, list, 0x8c, sizeof(LinkList));
        for (ListCell *node = list->head; node; node = node->next) {
            Save_RegisterResourceDataCllNode(node);
            Save_RegisterBlock(0, node, 0x8d, sizeof(ListCell));
            // RESOURCE_DATA is independently sized by save tag 0x8e.
            Save_RegisterBlock(0, node->data, 0x8e, 0x78);
        }
    }
}
