// Independently recovered from GOG 2.1.0.46 DKREIGN.EXE
// (decoded SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90).
// RVA [0x84210, 0x842de) (206 B), provisional queue symbol provisional_sub_84210.
// Semantic name: Save_RegisterBuildIdList (@Save_RegisterBuildIdList@4).
// Registers a GenList header (tag 0x37, 0x14 B), its GenListNode links
// (tag 0x38, 0x0c B), and each BuildId payload (tag 0x07, 0x08 B) with its
// Building* pointer (tag 0x08) for savegame serialization.

#include "building_id.h"
#include "genllist_types.h"
#include "save.h"

extern "C" {
extern unsigned g_saveFlags;
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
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

extern "C" void __fastcall Save_RegisterBuildIdList(GenList *list) {
    GenListNode *node;

    if (!list) {
        return;
    }

    Save_RegisterPointer(&list->head, list->head, 0x38);
    Save_RegisterPointer(&list->curr, list->curr, 0x38);
    Save_RegisterPointer(&list->tail, list->tail, 0x38);
    Save_RegisterBlock(0, list, 0x37, sizeof(GenList));

    for (node = list->head; node; node = node->next) {
        Save_RegisterPointer(&node->next, node->next, 0x38);
        Save_RegisterPointer(&node->prev, node->prev, 0x38);
        Save_RegisterPointer(&node->data, reinterpret_cast<void *>(node->data), 0x07);
        Save_RegisterBlock(0, node, 0x38, sizeof(GenListNode));

        BuildId *ref = reinterpret_cast<BuildId *>(node->data);
        registerBuildId(ref);
        Save_RegisterBlock(0, ref, 0x07, sizeof(BuildId));
    }
}
