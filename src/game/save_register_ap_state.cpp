// GOG 2.1.0.46 DKREIGN.EXE RVA 0x84970..0x84bb3 (579 bytes).
// Provisional queue symbol: provisional_sub_84970 (@f_84970@0).
// Semantic name: Save_RegisterApState (@Save_RegisterApState@0).
// Called from Save_RegisterGlobalState (RVA 0x8e390, call site 0x8e84e) to
// register AP (Auto-Production) per-team/per-unit-type table entries, their
// GenList building lists (upflist/pausedlist), and apActive for save/load.

#include "building_id.h"
#include "genllist_types.h"

struct ApEntry {
    BuildId building;
    GenList *upflist;
    int usersetprimary;
    int allpaused;
    int primarypaused;
    GenList *pausedlist;
};

extern "C" {
extern unsigned g_saveFlags;
extern ApEntry apEntries[9][200];
extern int g_apActive;
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall Save_RegisterBlock(int mode, void *data, int tag, unsigned size);
}

static inline void registerBuildId(BuildId *ref) {
    if (g_saveFlags & 2) {
        if (ref->building != reinterpret_cast<Building *>(-1)) {
            if (!ref->building || ref->id != ref->building->id) {
                ref->id = -1;
                ref->building = 0;
            }
        }
    }
    Save_RegisterPointer(&ref->building, ref->building, 0x08);
}

static inline void registerApBuildingList(GenList *list) {
    if (!list)
        return;

    Save_RegisterPointer(&list->head, list->head, 0x38);
    Save_RegisterPointer(&list->curr, list->curr, 0x38);
    Save_RegisterPointer(&list->tail, list->tail, 0x38);
    Save_RegisterBlock(0, list, 0x37, sizeof(GenList));

    for (GenListNode *node = list->head; node; node = node->next) {
        Save_RegisterPointer(&node->next, node->next, 0x38);
        Save_RegisterPointer(&node->prev, node->prev, 0x38);
        Save_RegisterPointer(&node->data, reinterpret_cast<void *>(node->data), 0x07);
        Save_RegisterBlock(0, node, 0x38, sizeof(GenListNode));

        BuildId *ref = reinterpret_cast<BuildId *>(node->data);
        registerBuildId(ref);
        Save_RegisterBlock(0, ref, 0x07, sizeof(BuildId));
    }
}

extern "C" void __fastcall Save_RegisterApState() {
    for (int unitType = 0; unitType < 200; ++unitType) {
        for (int team = 0; team < 9; ++team) {
            ApEntry *entry = &apEntries[team][unitType];
            registerBuildId(&entry->building);
            Save_RegisterPointer(&entry->upflist, entry->upflist, 0x37);
            Save_RegisterPointer(&entry->pausedlist, entry->pausedlist, 0x37);
            registerApBuildingList(entry->upflist);
            registerApBuildingList(entry->pausedlist);
        }
    }

    Save_RegisterBlock(1, apEntries, 0x36, sizeof(apEntries));
    Save_RegisterBlock(1, &g_apActive, 0x03, sizeof(g_apActive));
}
