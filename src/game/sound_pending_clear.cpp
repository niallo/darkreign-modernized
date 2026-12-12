// LP64 override for src/sound_pending_clear.cpp (provisional_sub_33ac0).
// Matches SoundQueue / SoundQueueElem in port/overrides/sound_enqueue_effect.cpp
// and canonical 32-byte LP64 SoundChannel in port/include_overrides/sound_channels.h.
#include <stdint.h>
#include "sound_channels.h"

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
extern const char retail_source_path_001d1d20[];
extern const char soundCondition_r_1d1d1c[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Game_FreeSlot(void *slot);

void __fastcall provisional_sub_33ac0(SoundQueue *r)
{
    if (!r)
        Game_Assert(1105, retail_source_path_001d1d20, soundCondition_r_1d1d1c);
    if (r->channel >= 0 && r->channel < 8) {
        soundPlayback(g_soundChannels[r->channel]).reserved = 0;
        r->channel = -1;
    }
    while (r->head) {
        SoundQueueElem *node = r->head;
        r->head = node->next;
        Game_FreeSlot(&node);
    }
    r->tail = 0;
    r->count = 0;
}
}
