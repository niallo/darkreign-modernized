/*
 * Recovery unit for retail RVA 0x60c0 (size 100 bytes).
 * Queue symbol: provisional_sub_60c0
 * Semantic name: PathSearch_QueueAddUnit
 * Source clue: D:\Dev\Projects\DarkReign\Pathsrch.c (line 271, assert 'u')
 */

#include "retail_strings.h"
#include "unit_id.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern char g_pathSearchAddUnitFile[];
extern char g_pathSearchAddUnitCondition[];
}

struct PathSearchUnitQueue {
    UnitId entries[1000];
    int tail;
    int head;
    int count;
};

extern "C" void __fastcall PathSearch_QueueAddUnit(
    PathSearchUnitQueue *queue,
    SquadMember *unit) {
    if (unit == 0) {
        DR_ASSERT_FILE_AT(
            271,
            g_pathSearchAddUnitFile,
            "D:\\Dev\\Projects\\DarkReign\\Pathsrch.c",
            g_pathSearchAddUnitCondition,
            "u");
    }

    if (queue->count < 1000) {
        UnitId_Set(&queue->entries[queue->tail], unit);
        if (queue->tail == 999) {
            queue->tail = 0;
        } else {
            queue->tail++;
        }
        queue->count++;
    }
}
