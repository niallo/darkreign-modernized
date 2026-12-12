// LP64 override for src/sound_play_on_channel.cpp (RVA 0x33b30).
// Matches packed 16-byte SoundRecord layout written by port/overrides/sound_create_effect.cpp.
#include <stdint.h>
#include <string.h>
#include "sound_channels.h"

struct SoundPlaybackEntry {
    int16_t priority;
    int16_t volume;
    int32_t loopCount;
    SoundEffect *effect;
};

extern "C" {
__declspec(dllimport) unsigned int __stdcall AIL_sample_status(void *sample);
int __fastcall Sound_LoadEffect(SoundEffect *effect);
int __fastcall provisional_sub_33340(int cacheIndex, SoundChannel *channel, int volume,
                                     int owner, int priority, int channelTag,
                                     int loopCount, int pan);

int __fastcall Sound_PlayOnChannel(int *channelIndex, SoundPlaybackEntry *entry) {
    if (!g_soundDigitalActive)
        return 0;
    if (!channelIndex || !entry || *channelIndex == -1)
        return 0;
    const unsigned char *raw = reinterpret_cast<const unsigned char *>(entry);
    int16_t priority = 0, volume = 0;
    int32_t loopCount = 1;
    SoundEffect *effect = 0;
    memcpy(&priority, raw + 0, 2);
    memcpy(&volume, raw + 2, 2);
    memcpy(&loopCount, raw + 4, 4);
    memcpy(&effect, raw + 8, sizeof(effect));
    if (!effect)
        return 0;
    if (AIL_sample_status(g_soundChannels[*channelIndex].sample) != 2)
        return 0;
    int cacheIndex = Sound_LoadEffect(effect);
    if (cacheIndex == -1)
        return 0;
    return provisional_sub_33340(cacheIndex, &g_soundChannels[*channelIndex], static_cast<int>(volume),
                                 -1, -1, static_cast<int>(priority), static_cast<int>(loopCount), 64);
}
}
