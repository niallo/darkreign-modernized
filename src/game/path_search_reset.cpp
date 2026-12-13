#include "player_path.h"
#include "path_search_state.h"
// Retail RVA 0x7000 [0x7000, 0x7041) (65 B)
// Source unit: Pathsrch.c
// Semantic symbol: @PathSearch_Reset@0 (replaces legacy @provisional_sub_7000@0)

#include "unit_id_handle.h"

struct PathSearchQueue {
    UnitId entries[1000];
    int tail;
    int head;
    int count;
    int searchSteps;
};

extern "C" {

extern PathSearchQueue g_pathSearchQueues[9]; // RVA 0x34f534
extern int g_pathSearchTeam;                  // RVA 0x360f04

void __fastcall PathSearch_ResetGrid();       // RVA 0x6c60 (src/pathsrch.cpp)

void __fastcall PathSearch_Reset()
{
    PlayerPath::reset();
    for (int team = 0; team < 9; ++team) {
        g_pathSearchQueues[team].tail = 0;
        g_pathSearchQueues[team].head = 0;
        g_pathSearchQueues[team].count = 0;
        g_pathSearchQueues[team].searchSteps = 0;
    }
    g_pathSearchTeam = 0;
    PathSearch_ResetGrid();
    g_pathSearchTraceState.effects = nullptr;
}

}
