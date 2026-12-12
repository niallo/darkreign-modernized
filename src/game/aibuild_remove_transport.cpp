// LP64 override for src/aibuild_remove_transport.cpp (RVA 0x4ab20).
// Uses canonical LP64 AiTeam::assignedTransports (+728) and SquadMember
// fields (id=+8, resourceType=+688, resourceId=+692).
#include "aibuild_team_lp64.h"
#include "building_id.h"
#include "game_report.h"
#include "linklist.h"
#include <stddef.h>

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
int __fastcall List_Contains(LinkList *list, void *value);
extern const char retail_source_path_001d7a68[];
extern const char aibuildRemovalFormat[];
extern LinkList g_resourceLists[2];
Building *__fastcall Resource_FindById(int id);

static inline ResourceEntry *GetResourceEntry(int listIndex, int index)
{
    ResourceEntry *entry = (ResourceEntry *)List_At(&g_resourceLists[listIndex], index);
    if (entry && !Resource_FindById(entry->id))
        entry = 0;
    return entry;
}

struct AibuildTeamView {
    int number;
    unsigned char pad04[AITEAM_LP64_ASSIGNED_TRANSPORTS - 4];
    LinkList assignedTransports;
};

struct AibuildTransportView {
    void *type;
    int id;                             // LP64: 8
    unsigned char pad0c[688 - 12];
    int resourceType;                   // LP64: 688 (i386 +0x20c)
    int resourceId;                     // LP64: 692 (i386 +0x210)
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AibuildTeamView, assignedTransports) == AITEAM_LP64_ASSIGNED_TRANSPORTS,
              "LP64 assignedTransports");
static_assert(offsetof(AibuildTransportView, id) == 8, "LP64 id");
static_assert(offsetof(AibuildTransportView, resourceType) == 688, "LP64 resourceType");
static_assert(offsetof(AibuildTransportView, resourceId) == 692, "LP64 resourceId");
#endif

void __fastcall provisional_Aibuild_c_routine_at_0x4ab20(AibuildTeamView *team, AibuildTransportView *transport)
{
    LinkList *list = &team->assignedTransports;
    if (List_Contains(list, transport)) {
        g_reportFile = retail_source_path_001d7a68;
        g_reportLine = 975;
        Game_Report(0x100, aibuildRemovalFormat,
                    team->number, transport->id);
        List_RemoveFirst(list, transport);

        int resourceType = transport->resourceType;
        int index = 0;
        int done = 0;
        do {
            ResourceEntry *entry = GetResourceEntry(resourceType, index);
            if (!entry) {
                done = 1;
            } else {
                if (entry->id == transport->resourceId) {
                    entry->teams[team->number].first = 0;
                    done = 1;
                }
                ++index;
            }
        } while (!done);
    }
}
}
