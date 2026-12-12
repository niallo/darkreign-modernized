// LP64 override for src/sound_enqueue_effect.cpp (RVA 0x33bc0).
// Matches packed 16-byte SoundRecord layout written by port/overrides/sound_create_effect.cpp
// and SoundQueue layout in port/overrides/sound_play_next_queued.cpp.
#include <stdint.h>
#include <string.h>
#include "retail_strings.h"

struct SoundQueueElem {
    int16_t serial;
    int16_t volume;
    int32_t loopCount;
    void *sampleHandle;
    SoundQueueElem *next;
};

struct SoundQueue {
    int channel;
    int count;
    SoundQueueElem *head;
    SoundQueueElem *tail;
};

extern "C" {
SoundQueue g_messageSoundQueue = {};
extern unsigned char g_soundDigitalActive;
extern const char *g_errorFile;
extern int g_errorLine;

extern const char retail_source_path_001d1d48[];
extern const char retail_source_path_001d1d70[];
extern const char retail_source_path_001d1d94[];
extern const char g_soundQueueAssertR[];
extern const char g_soundQueueAssertE[];
extern const char g_soundQueueElemLabel[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_Allocate(unsigned int size);
void __cdecl Game_Error(int code, const char *message, ...);

int __fastcall Sound_EnqueueEffect(SoundQueue *r, const SoundQueueElem *e)
{
    SoundQueueElem *node;

    if (!g_soundDigitalActive) {
        return 0;
    }
    if (!r) {
        DR_ASSERT_AT(1223, retail_source_path_001d1d48, g_soundQueueAssertR, "r");
    }
    if (!e) {
        DR_ASSERT_AT(1224, retail_source_path_001d1d70, g_soundQueueAssertE, "e");
    }
    if (r->channel == -1) {
        return 0;
    }

    const unsigned char *raw = reinterpret_cast<const unsigned char *>(e);
    void *sfx = 0;
    memcpy(&sfx, raw + 8, sizeof(sfx));
    if (!sfx) {
        return 0;
    }

    node = static_cast<SoundQueueElem *>(Game_Allocate(sizeof(SoundQueueElem)));
    if (!node) {
        g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_errorLine = 1236;
        Game_Error(3, "sound_queue_elem");
    }

    memcpy(&node->serial, raw + 0, 2);
    memcpy(&node->volume, raw + 2, 2);
    memcpy(&node->loopCount, raw + 4, 4);
    node->sampleHandle = sfx;
    node->next = 0;

    if (r->tail) {
        r->tail->next = node;
        r->tail = node;
    } else {
        r->head = node;
        r->tail = node;
    }
    r->count++;
    return 1;
}
}
