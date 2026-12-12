// LP64 override for src/recovered_4ae30.cpp (Aibuild_RemoveTrackedBuilding).
// Matches AibuildResourceLists::resourceBuildings[2] at LP64 +0x300 in aibuild_register_building.cpp.
#include "dr_types.h"
#include "linklist.h"

extern "C" {
int __fastcall List_Contains(LinkList *, void *);
void __fastcall Aibuild_UnassignTransportsForBuilding(void *item);

struct AibuildTrackedOwnerView {
    unsigned char pad00[0x300];
    LinkList trackedLists[2];
};

void __fastcall Aibuild_RemoveTrackedBuilding(AibuildTrackedOwnerView *owner, int buildingId)
{
    if (!owner) return;
    void *item = reinterpret_cast<void *>(static_cast<dr_iptr>(buildingId));
    LinkList *list = owner->trackedLists;
    int index = 0;
    int done = 0;
    do {
        if (List_Contains(list, item)) {
            List_RemoveFirst(list, item);
            done = 1;
            Aibuild_UnassignTransportsForBuilding(item);
        } else {
            ++list;
            ++index;
            if (index == 2)
                done = 1;
        }
    } while (!done);
}
}
