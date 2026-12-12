#include "linklist.h"
#include "building_id.h"

// Provisional Aibuild.c record view, shared with src/aibuild_resources.cpp.
// Only id is read here; original function and record names remain unknown.
struct ResourceSlot {
    int first, second, third;
};
struct ResourceEntry {
    int x;
    int y;
    int id;
    ResourceSlot teams[9];
};
extern "C" {
extern LinkList g_resourceLists[2];
Building *__fastcall Resource_FindById(int id);

ResourceEntry *__fastcall provisional_Aibuild_c_routine_at_0x4b3a0(int list, int index)
{
    ResourceEntry *entry = (ResourceEntry *)List_At(&g_resourceLists[list], index);
    if (entry && !Resource_FindById(entry->id))
        entry = 0;
    return entry;
}
}
