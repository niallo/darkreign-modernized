#include "aibuild_team_lp64.h"
#include "building_full.h"
#include "linklist.h"
#include "game_report.h"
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
extern LinkList g_resourceLists[2];
extern const char retail_source_path_001d7cb8[];
extern const char retail_source_path_001d7cf4[];
extern const char g_dumpResourceFormat[];
extern const char g_resourceEntryFormat[];
void __fastcall Aibuild_RebuildResourceLists();
void *__fastcall Resource_FindById(int id);
}

static inline ResourceEntry *resourceAt(int list, int index)
{
    ResourceEntry *entry = (ResourceEntry *)List_At(&g_resourceLists[list], index);
    if (entry && !Resource_FindById(entry->id))
        entry = 0;
    return entry;
}

static inline void dumpList(int list)
{
    g_reportFile = retail_source_path_001d7cb8;
    g_reportLine = 1577;
    Game_Report(256, g_dumpResourceFormat, list);

    int index = 0;
    ResourceEntry *entry = resourceAt(list, index);
    while (entry) {
        g_reportFile = retail_source_path_001d7cf4;
        g_reportLine = 1582;
        Game_Report(256, g_resourceEntryFormat, index, entry->x, entry->y, entry->id);
        entry = resourceAt(list, ++index);
    }
}

extern "C" void __fastcall Aibuild_DumpResources()
{
    Aibuild_RebuildResourceLists();
    dumpList(0);
    dumpList(1);
}

struct BuildTeamIterator {
    unsigned storage[16];
};

extern "C" {
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *, int team, int relationshipMask);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *);
void *__fastcall Game_Allocate(unsigned size);
extern const char retail_source_path_001d7b6c[], g_foundResourceFormat[];
}

extern "C" void __fastcall Aibuild_RebuildResourceLists()
{
    for (LinkList *list = g_resourceLists; list < g_resourceLists + 2; ++list)
        List_Init(list);

    BuildTeamIterator iterator;
    BuildTeamIterator_Start(&iterator, 0, 7);
    Building *building;
    while ((building = BuildTeamIterator_Next(&iterator)) != 0) {
        int kind = building->type->resources[0].rateFlag ? 0 : building->type->resources[1].rateFlag ? 1 : -1;
        if (kind < 0)
            continue;
        ResourceEntry *entry = (ResourceEntry *)Game_Allocate(sizeof(ResourceEntry));
        entry->x = building->tileX + building->type->assocOffsetX;
        entry->y = building->tileY + building->type->assocOffsetY;
        entry->id = building->id;
        for (int team = 0; team < 9; ++team)
            entry->teams[team].first = entry->teams[team].second = entry->teams[team].third = 0;
        List_Prepend(&g_resourceLists[kind], entry);
        g_reportFile = retail_source_path_001d7b6c;
        g_reportLine = 1469;
        Game_Report(256, g_foundResourceFormat, kind, entry->x, entry->y, entry->id);
    }
}

struct ResourceGroup {
#ifdef DR_PORT_LP64
    unsigned char prefix[offsetof(LinkList, count)];
    int available;
    unsigned char suffix[sizeof(LinkList) - offsetof(LinkList, count) - sizeof(int)];
#else
    int prefix[4];
    int available;
#endif
};

struct ResourcePlan {
#ifdef DR_PORT_LP64
    char unknown[0xac];
#else
    char unknown[0x9c];
#endif
    int type;
};

struct ResourceTeam {
#ifdef DR_PORT_LP64
    int id;
    char unknown04[136 - 4];
    ResourcePlan *plan;
    char unknown4c[AITEAM_LP64_UNASSIGNED_TRANSPORTS - 144];
    LinkList unassignedTransports;
    LinkList assignedTransports;
    LinkList resourceBuildings[2];
    int resourceCount;
#else
    int id;
    char unknown04[0x44];
    ResourcePlan *plan;
    char unknown4c[0x258];
    int usedA; char unknown2a8[0x10]; int usedB; ResourceGroup groups[2];
    char unknown2e4[8]; int resourceCount;
#endif
};
#ifdef DR_PORT_LP64
static_assert(offsetof(ResourceTeam, unassignedTransports) == AITEAM_LP64_UNASSIGNED_TRANSPORTS, "LP64 unassignedTransports");
static_assert(offsetof(ResourceTeam, assignedTransports) == AITEAM_LP64_ASSIGNED_TRANSPORTS, "LP64 assignedTransports");
static_assert(offsetof(ResourceTeam, resourceBuildings) == AITEAM_LP64_RESOURCE_BUILDINGS_0, "LP64 resourceBuildings");
static_assert(offsetof(ResourceTeam, resourceCount) == AITEAM_LP64_PROVISIONAL_AMOUNT, "LP64 resourceCount");
#endif

extern "C" {
extern int *g_aibuildConstructionCounts[];
extern const char retail_team_condition_001d84b0[], retail_source_path_001d84bc[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
}

static inline int countResources(int list, int teamId)
{
    int count = 0;
    int index = 0;
    ResourceEntry *entry;
    do {
        entry = resourceAt(list, index);
        if (entry && entry->teams[teamId].second)
            ++count;
        ++index;
    } while (entry);
    return count;
}

extern "C" void __fastcall Aibuild_UpdateResourceCount(ResourceTeam *team)
{
    if (!team)
        Game_Assert(4103, retail_source_path_001d84bc, retail_team_condition_001d84b0);
    int teamId;
    int total = 0;
    for (int list = 0; list < 2; ++list) {
        int count = countResources(list, team->id);
#ifdef DR_PORT_LP64
        int available = team->resourceBuildings[list].count;
#else
        int available = team->groups[list].available;
#endif
        if (count > 0 && available > 0)
            total += count;
    }
#ifdef DR_PORT_LP64
    int used = team->unassignedTransports.count + team->assignedTransports.count;
#else
    int used = team->usedA + team->usedB;
#endif
    if (team->plan && team->plan->type) {
        teamId = team->id;
        used += g_aibuildConstructionCounts[teamId][team->plan->type];
    }
    total -= used;
    if (total < 0)
        total = 0;
    team->resourceCount = total;
}

// Independent recovery of decoded RVA [0x4b2b0,0x4b39d).
// Retain the complete existing Aibuild resource TU as neighbour controls.
extern "C" {
extern const char text_1d7bc0[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d7be4[] = "in RLD\n";
extern const char text_1d7bec[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d7c10[] = "RLD about to free resource %d node %d ptr %08x\n";
extern const char text_1d7c40[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d7c64[] = "About to free list resource %d\n";
extern const char text_1d7c84[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d7ca8[] = "leaving RLD\n";
void __fastcall Game_FreeSlot(void **);
}

extern "C" void __fastcall provisional_Aibuild_c_routine_at_0x4b2b0()
{
    g_reportFile = text_1d7bc0;
    g_reportLine = 1481;
    Game_Report(256, text_1d7be4);
    int kind;
    int index;
    for (kind = 0; kind < 2; ++kind) {
        for (index = 0; index < g_resourceLists[kind].count; ++index) {
            void *entry = List_At(&g_resourceLists[kind], index);
            g_reportFile = text_1d7bec;
            g_reportLine = 1487;
            Game_Report(256, text_1d7c10, kind, index, entry);
            Game_FreeSlot(&entry);
        }
        g_reportFile = text_1d7c40;
        g_reportLine = 1492;
        Game_Report(256, text_1d7c64, kind);
        List_Clear(&g_resourceLists[kind]);
    }
    g_reportFile = text_1d7c84;
    g_reportLine = 1496;
    Game_Report(256, text_1d7ca8);
}
