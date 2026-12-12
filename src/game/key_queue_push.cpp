#include "retail_strings.h"

// Retail RVA 0x24f20 (155 B), provisional_sub_24f20, Key.c
#pragma pack(push, 2)
struct KeyQueueEntry {
    unsigned int code;
    unsigned char ascii;
    unsigned char modifiers;
};
#pragma pack(pop)

struct KeyQueue {
    KeyQueueEntry entries[64];
    int capacity;
    int tail;
    int head;
    int count;
};

extern "C" const char *g_reportFile;
extern "C" int g_reportLine;
extern "C" char g_keyQueueFile[];
extern "C" char g_keyQueueFormat[];
extern "C" void __cdecl Game_Report(int flags, const char *format, ...);

extern "C" int __fastcall KeyQueue_Push(KeyQueue *queue, const KeyQueueEntry *entry)
{
    if (queue->count == queue->capacity) {
        return 0;
    }

    g_reportFile = DR_STR(g_keyQueueFile, "D:\\Dev\\Projects\\DarkReign\\Key.c");
    g_reportLine = 259;
    Game_Report(0x200, DR_STR(g_keyQueueFormat, "--> Key added '%c'"), entry->ascii);

    queue->entries[queue->tail] = *entry;
    if (queue->capacity - queue->tail == 1) {
        queue->tail = 0;
    } else {
        queue->tail++;
    }
    queue->count++;
    return 1;
}
