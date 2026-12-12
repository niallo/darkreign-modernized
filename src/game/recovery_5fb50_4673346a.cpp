/*
 * Recovery lane DRAIN-4673346a-5fb50: [0x5fb50, 0x5fd30).
 *
 * A bounded binary min-heap of 12-byte records keyed by an unsigned first
 * dword.  Records are 1-indexed; slot 0 is a sentinel the caller must keep
 * at the minimum key (retail sift-up never tests i == 1).
 *   RVA 0x5fb50 provisional_sub_5fb50 -> PriorityQueue_Reset
 *   RVA 0x5fb60 provisional_sub_5fb60 -> PriorityQueue_Insert
 *   RVA 0x5fc40 provisional_sub_5fc40 -> PriorityQueue_Pop
 * Names are semantic guesses from behaviour; no assert/source-path clues
 * exist in the span (./dr clues). Convention: ECX = queue, EDX = record
 * (fastcall-compatible).  Field names are provisional.
 */

struct PriorityRecord {
    unsigned int key;
    unsigned int valueA;
    unsigned int valueB;
};

struct PriorityQueue {
    int count;
    int capacity;
    PriorityRecord *records;
};

extern "C" void __fastcall PriorityQueue_Reset(PriorityQueue *queue) {
    queue->count = 0;
}

/* When full, the last record is replaced only if the new key is smaller. */
extern "C" void __fastcall PriorityQueue_Insert(PriorityQueue *queue,
                                                const PriorityRecord *record) {
    if (queue->capacity > queue->count) {
        ++queue->count;
    } else if (queue->records[queue->count].key <= record->key) {
        return;
    }
    queue->records[queue->count] = *record;

    int index = queue->count;
    PriorityRecord moving = queue->records[index];
    while (queue->records[index / 2].key > moving.key) {
        queue->records[index] = queue->records[index / 2];
        index /= 2;
    }
    queue->records[index] = moving;
}

extern "C" int __fastcall PriorityQueue_Pop(PriorityQueue *queue,
                                            PriorityRecord *out) {
    if (queue->count == 0) {
        return 0;
    }
    *out = queue->records[1];
    int last = queue->count--;
    queue->records[1] = queue->records[last];

    int index = 1;
    PriorityRecord moving = queue->records[1];
    int child = 2;
    while (queue->count >= child) {
        if (queue->count > child &&
            queue->records[child + 1].key < queue->records[child].key) {
            ++child;
        }
        if (queue->records[child].key > moving.key) {
            break;
        }
        queue->records[index] = queue->records[child];
        index = child;
        child += child;
    }
    queue->records[index] = moving;
    return 1;
}
