// LP64 override for src/sound_play_next_queued.cpp (RVA 0x33ca0).
// Matches packed 16-byte SoundRecord layout in port/overrides/sound_enqueue_effect.cpp.
#include <stdint.h>
#include "sound_channels.h"

struct SoundQueueNode {
    int16_t priority;
    int16_t volume;
    int32_t loopCount;
    SoundEffect *effect;
    SoundQueueNode *next;
};

struct SoundQueue {
    int channel;
    int count;
    SoundQueueNode *head;
    SoundQueueNode *tail;
};

extern "C" {
__declspec(dllimport) unsigned int __stdcall AIL_sample_status(void *sample);
int __fastcall Sound_LoadEffect(SoundEffect *effect);
int __fastcall provisional_sub_33340(int cacheIndex, SoundChannel *channel, int volume,
                                     int owner, int priority, int channelTag,
                                     int loopCount, int pan);
void __fastcall Game_FreeSlot(void *slot);

int __fastcall Sound_PlayNextQueued(SoundQueue *queue) {
    if (!g_soundDigitalActive)
        return 0;
    if (!queue || !queue->head || queue->channel == -1)
        return 0;
    if (AIL_sample_status(g_soundChannels[queue->channel].sample) != 2)
        return 0;
    SoundQueueNode *node = queue->head;
    int cacheIndex = Sound_LoadEffect(node->effect);
    if (cacheIndex == -1)
        return 0;
    int result = provisional_sub_33340(cacheIndex,
                                       &g_soundChannels[queue->channel],
                                       static_cast<int>(node->volume),
                                       -1,
                                       -1,
                                       static_cast<int>(node->priority),
                                       static_cast<int>(node->loopCount),
                                       64);
    queue->head = node->next;
    if (!queue->head)
        queue->tail = 0;
    Game_FreeSlot(&node);
    queue->count--;
    return result;
}
}
