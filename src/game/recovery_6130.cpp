/*
 * Recovery unit for retail RVA 0x6130 (size 83 bytes).
 * Queue symbol: provisional_sub_6130
 * Semantic name: PathSearch_QueuePopUnit
 */

#include "unit_id.h"

struct PathSearchUnitQueue {
    UnitId entries[1000];
    int tail;
    int head;
    int count;
};

extern "C" SquadMember *__fastcall PathSearch_QueuePopUnit(
    PathSearchUnitQueue *queue) {
    while (queue->count > 0) {
        SquadMember *unit = UnitId_GetUnit(&queue->entries[queue->head]);
        if (queue->head == 999) {
            queue->head = 0;
        } else {
            queue->head++;
        }
        queue->count--;
        if (unit != 0) {
            return unit;
        }
    }
    return 0;
}
