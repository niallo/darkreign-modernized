#include "player_path.h"
// GOG 2.1.0.46 DKREIGN.EXE [0x7050, 0x7111) (193 bytes), Pathsrch.c.
// Provisional queue symbol: provisional_sub_7050.
// Checks whether a unit is the active path-search unit, is currently queued in
// its team's path-search queue, or has its path-pending flag (+0x1e8) set.

#include "retail_strings.h"
#include "unit.h"
#include "unit_id_handle.h"

struct PathSearchQueue {
    UnitId entries[1000];
    int tail;
    int head;
    int count;
    int searchSteps;
};

extern "C" {
extern SquadMember *g_activeSearchUnit;       // RVA 0x34f4f0
extern PathSearchQueue g_pathSearchQueues[9]; // RVA 0x34f534

void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern const char retail_source_path_001c3cb0[]; // RVA 0x1c3cb0: "D:\\Dev\\Projects\\DarkReign\\Pathsrch.c"
extern const char retail_source_path_001c3d28[]; // RVA 0x1c3d28: "D:\\Dev\\Projects\\DarkReign\\Pathsrch.c"
extern const char retail_source_path_001c37f4[]; // RVA 0x1c37f4: "D:\\Dev\\Projects\\DarkReign\\Pathsrch.c"

extern const char g_pathSearchIsQueuedUnitCondition[]; // RVA 0x1c3cac: "u"
extern const char g_pathSearchIsQueuedTeamCondition[]; // RVA 0x1c3d10: "u->team < TEAM_MAXTEAMS"
extern const char g_pathSearchQueueFindUnitCondition[]; // RVA 0x1c37f0: "u"
}

static inline int queueContainsUnit(PathSearchQueue *queue, SquadMember *unit) {
    if (!unit) {
        DR_ASSERT_FILE_AT(
            219,
            retail_source_path_001c37f4,
            "D:\\Dev\\Projects\\DarkReign\\Pathsrch.c",
            g_pathSearchQueueFindUnitCondition,
            "u");
    }
    int tail = queue->tail;
    int index = queue->head;
    while (index != tail) {
        if (queue->entries[index].unit == unit && queue->entries[index].id == unit->id) {
            return 1;
        }
        if (index == 999) {
            index = 0;
        } else {
            ++index;
        }
    }
    return 0;
}

extern "C" int __fastcall PathSearch_IsUnitQueued(SquadMember *unit) {
    if (!unit) {
        DR_ASSERT_FILE_AT(
            1208,
            retail_source_path_001c3cb0,
            "D:\\Dev\\Projects\\DarkReign\\Pathsrch.c",
            g_pathSearchIsQueuedUnitCondition,
            "u");
    }
    if (unit->teamIndex >= 9) {
        DR_ASSERT_FILE_AT(
            1210,
            retail_source_path_001c3d28,
            "D:\\Dev\\Projects\\DarkReign\\Pathsrch.c",
            g_pathSearchIsQueuedTeamCondition,
            "u->team < TEAM_MAXTEAMS");
    }

    PathSearchQueue *queue = &g_pathSearchQueues[unit->teamIndex];
    if (PlayerPath::contains(unit) || unit == g_activeSearchUnit ||
        queueContainsUnit(queue, unit) || unit->unknown1e8[0]) {
        return 1;
    }
    return 0;
}
