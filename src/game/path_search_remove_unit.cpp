#include "retail_strings.h"

// Retail RVA 0x6020 (148 B), provisional_sub_6020, Pathsrch.c
struct PathSearchUnit {
    unsigned int reserved0;
    unsigned int id;
};

struct PathSearchQueueEntry {
    PathSearchUnit *unit;
    unsigned int unitId;
};

struct PathSearchQueue {
    PathSearchQueueEntry entries[1000];
    int tail;
    int head;
    int count;
};

extern "C" void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern "C" char g_pathSearchRemoveUnitFile[];
extern "C" char g_pathSearchRemoveUnitCondition[];

extern "C" int __fastcall PathSearch_RemoveUnit(PathSearchQueue *queue, PathSearchUnit *unit)
{
    int index;
    int tail;

    if (!unit) {
        DR_ASSERT_FILE_AT(
            240,
            g_pathSearchRemoveUnitFile,
            "D:\\Dev\\Projects\\DarkReign\\Pathsrch.c",
            g_pathSearchRemoveUnitCondition,
            "u");
    }

    index = queue->head;
    tail = queue->tail;
    while (tail != index) {
        if (queue->entries[index].unit == unit && unit->id == queue->entries[index].unitId) {
            if (tail == 0) {
                tail = 999;
            } else {
                tail--;
            }
            queue->entries[index] = queue->entries[tail];
            queue->tail = tail;
            queue->count--;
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
