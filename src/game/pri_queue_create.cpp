// GOG 2.1.0.46 DKREIGN.EXE [0x5fa70, 0x5fb23) (179 bytes).
// Provisional name: provisional_sub_5fa70 (Priqueue.c).
//
// Allocates and initializes a 1-indexed priority queue with capacity maxSize.

#include <string.h>

#include "game_error.h"
#include "retail_strings.h"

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

extern "C" {
void *__fastcall Game_Allocate(unsigned int size);
extern const char retail_source_path_001e0ddc[];
extern const char retail_source_path_001e0e10[];
extern const char g_priqueueAllocLabel[];
extern const char g_pqelementAllocLabel[];
}

extern "C" PriQueue *__fastcall PriQueue_Create(int maxSize) {
    PriQueue *queue;
    unsigned int allocSize;

    queue = (PriQueue *)Game_Allocate(sizeof(PriQueue));
    if (!queue) {
        g_errorFile = DR_STR(retail_source_path_001e0ddc, "D:\\Dev\\Projects\\DarkReign\\Priqueue.c");
        g_errorLine = 85;
        Game_Error(3, DR_STR(g_priqueueAllocLabel, "priqueue"));
    }

    memset(queue, 0, sizeof(PriQueue));
    queue->count = 0;
    queue->maxSize = maxSize;

    allocSize = (unsigned int)(maxSize + 1) * sizeof(PQElement);
    queue->elements = (PQElement *)Game_Allocate(allocSize);
    if (!queue->elements) {
        g_errorFile = DR_STR(retail_source_path_001e0e10, "D:\\Dev\\Projects\\DarkReign\\Priqueue.c");
        g_errorLine = 93;
        Game_Error(3, DR_STR(g_pqelementAllocLabel, "pqelement"));
    }

    memset(queue->elements, 0, allocSize);
    queue->elements[0].priority = 0;
    return queue;
}
