#include "linklist.h"

// GOG 2.1.0.46 decoded DKREIGN.EXE RVA 0x4b3d0 (extent [0x4b3d0, 0x4b464), 148 bytes).
// Queue placeholder: provisional_sub_4b3d0.
// Source unit: D:\Dev\Projects\DarkReign\Aibuild.c
// Scans both resource lists (g_resourceLists[0..1]) for a given AI team and returns
// the highest-scoring resource entry that is needed (!= 0) and not yet assigned (== 0).

struct AiBuildResourceSlot {
    int assigned;
    int needed;
    int score;
};

struct AiBuildResourceEntry {
    int x;
    int y;
    int buildingId;
    AiBuildResourceSlot teams[9];
};

extern "C" {
void *__fastcall Resource_FindById(int buildingId);
extern LinkList g_resourceLists[2];
}

static inline AiBuildResourceEntry *GetResourceEntry(int resourceType, int index)
{
    AiBuildResourceEntry *entry =
        (AiBuildResourceEntry *)List_At(&g_resourceLists[resourceType], index);
    if (entry && !Resource_FindById(entry->buildingId))
        entry = 0;
    return entry;
}

extern "C" AiBuildResourceEntry *__fastcall AiBuild_FindBestUnassignedResource(int teamIndex)
{
    AiBuildResourceEntry *best = 0;
    int bestScore;

    for (int resourceType = 0; resourceType < 2; resourceType++) {
        int index = 0;
        AiBuildResourceEntry *entry;
        do {
            entry = GetResourceEntry(resourceType, index);
            if (entry) {
                index++;
                if (entry->teams[teamIndex].needed && !entry->teams[teamIndex].assigned) {
                    if (!best || entry->teams[teamIndex].score > bestScore) {
                        bestScore = entry->teams[teamIndex].score;
                        best = entry;
                    }
                }
            }
        } while (entry);
    }

    return best;
}
