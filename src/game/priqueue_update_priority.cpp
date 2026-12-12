// GOG 2.1.0.46 DKREIGN.EXE [0x5fd30, 0x5fea7) (375 bytes).
// Provisional name: provisional_sub_5fd30 (Priqueue.c).
//
// Updates the priority of the first heap entry matching (x, y) and restores
// heap order via sift-up or sift-down. Note that retail branches to sift-up
// when oldPriority < element->priority and to sift-down when
// oldPriority > element->priority (the opposite of a standard min-heap
// decrease/increase-key test, though the sift loops themselves maintain a
// 1-indexed min-heap with elements[0].priority == 0 as sentinel).

struct PQElement {
    unsigned long priority;  // 0x00
    unsigned long data;      // 0x04
    unsigned short x;        // 0x08
    unsigned short y;        // 0x0a
};

struct PriQueue {
    int count;               // 0x00
    int maxSize;             // 0x04
    PQElement *elements;     // 0x08
};

static __inline void PriQueue_SiftUp(PriQueue *queue, int index) {
    PQElement temp;

    temp = queue->elements[index];
    while (queue->elements[index / 2].priority > temp.priority) {
        queue->elements[index] = queue->elements[index / 2];
        index /= 2;
    }
    queue->elements[index] = temp;
}

static __inline void PriQueue_SiftDown(PriQueue *queue, int index) {
    PQElement temp;
    int child;

    temp = queue->elements[index];
    child = index * 2;

    while (child <= queue->count) {
        if (child < queue->count &&
            queue->elements[child + 1].priority < queue->elements[child].priority) {
            child++;
        }
        if (temp.priority < queue->elements[child].priority) {
            break;
        }
        queue->elements[index] = queue->elements[child];
        index = child;
        child *= 2;
    }
    queue->elements[index] = temp;
}

extern "C" void __fastcall PriQueue_UpdatePriority(PriQueue *queue, const PQElement *element) {
    unsigned int i;
    unsigned long oldPriority;

    for (i = 1; i <= (unsigned int)queue->count; i++) {
        if (queue->elements[i].x == element->x &&
            queue->elements[i].y == element->y) {
            break;
        }
    }

    oldPriority = queue->elements[i].priority;
    queue->elements[i].priority = element->priority;

    if (oldPriority < element->priority) {
        PriQueue_SiftUp(queue, (int)i);
    } else if (oldPriority > element->priority) {
        PriQueue_SiftDown(queue, (int)i);
    }
}
