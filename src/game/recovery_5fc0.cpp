/*
 * Recovery unit for retail RVA 0x5fc0 (size 96 bytes).
 * Queue symbol: provisional_sub_5fc0
 * Semantic name: PathSearch_QueueContainsUnit
 * Source clue: D:\Dev\Projects\DarkReign\Pathsrch.c (line 219, assert 'u')
 */

#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern char retail_source_path_001c37f4[];
extern char g_pathSearchQueueFindUnitCondition[];
}

struct PathSearchUnit {
    unsigned int header;
    unsigned int id;
};

struct PathSearchQueueEntry {
    const PathSearchUnit *unit;
    unsigned int id;
};

struct PathSearchUnitQueue {
    PathSearchQueueEntry entries[1000];
    int tail;
    int head;
    int count;
};

extern "C" int __fastcall PathSearch_QueueContainsUnit(
    const PathSearchUnitQueue *queue,
    const PathSearchUnit *unit) {
    if (unit == 0) {
        DR_ASSERT_FILE_AT(
            219,
            retail_source_path_001c37f4,
            "D:\\Dev\\Projects\\DarkReign\\Pathsrch.c",
            g_pathSearchQueueFindUnitCondition,
            "u");
    }

    int index = queue->head;
    int tail = queue->tail;
    while (index != tail) {
        if (queue->entries[index].unit == unit &&
            queue->entries[index].id == unit->id) {
            return 1;
        }
        if (index == 999) {
            index = 0;
        } else {
            index++;
        }
    }
    return 0;
}
