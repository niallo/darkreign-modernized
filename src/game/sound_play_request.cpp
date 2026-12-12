// LP64 override for src/sound_play_request.cpp (RVA 0x334f0).
// Matches packed 16-byte SoundEffect layout written by port/overrides/sound_create_effect.cpp:
//   +0: int16_t serial, +2: int16_t volume, +4: int32_t loopCount, +8: SoundSfx *sfx
#include <stdint.h>
#include <string.h>
#include "sound_channels.h"
#include "sound_cd_stop.h"
#include "game_report.h"

struct PlaybackRequest {
    int16_t serial;
    int16_t volume;
    int32_t loopCount;
    SoundEffect *effect;
};

extern "C" {
extern const char playCondition[], playFile[], ownerFile[], ownerFormat[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
__declspec(dllimport) int __stdcall AIL_sample_status(void *sample);
__declspec(dllimport) void __stdcall AIL_end_sample(void *sample);
int __fastcall Sound_LoadEffect(SoundEffect *effect);
int __fastcall provisional_sub_33340(int cacheIndex, SoundChannel *channel,
    int volume, int owner, int priority, int field00, int field08, int pan);

static inline int chooseChannel(int priority) {
    for (int i = 0; i < g_soundChannelCount; ++i) {
        if (!soundPlayback(g_soundChannels[i]).reserved && AIL_sample_status(g_soundChannels[i].sample) == 2)
            return i;
    }
    for (int j = 0; j < g_soundChannelCount; ++j) {
        if (!soundPlayback(g_soundChannels[j]).reserved && soundPlayback(g_soundChannels[j]).priority != -1 &&
            (priority == -1 || soundPlayback(g_soundChannels[j]).priority < priority)) {
            AIL_end_sample(g_soundChannels[j].sample);
            return j;
        }
    }
    return -1;
}

int __fastcall provisional_sub_334f0(PlaybackRequest *request, int owner,
                                     int volume, int priority, int pan) {
    if (!request)
        Game_Assert(955, playFile, playCondition);
    if (!g_soundDigitalActive)
        return 1;
    const unsigned char *raw = reinterpret_cast<const unsigned char *>(request);
    int16_t serial = 0, reqVol = 0;
    int32_t loopCount = 1;
    SoundEffect *sfx = 0;
    memcpy(&serial, raw + 0, 2);
    memcpy(&reqVol, raw + 2, 2);
    memcpy(&loopCount, raw + 4, 4);
    memcpy(&sfx, raw + 8, sizeof(sfx));
    if (!sfx)
        return 1;
    if (owner != -1) {
        if (owner < 0) {
            g_reportFile = ownerFile;
            g_reportLine = 480;
            Game_Report(2, ownerFormat, owner);
        } else {
            for (int i = 0; i < g_soundChannelCount; ++i) {
                SoundChannel &channel = g_soundChannels[i];
                if (AIL_sample_status(channel.sample) != 2 && soundPlayback(channel).owner == owner)
                    AIL_end_sample(channel.sample);
            }
        }
    }

    int channel = chooseChannel(priority);
    if (channel == -1)
        return 0;
    int index = Sound_LoadEffect(sfx);
    if (index == -1)
        return 0;
    if (volume == -1)
        volume = static_cast<int>(reqVol);
    if (volume <= 0)
        volume = 0;
    if (volume >= 127)
        volume = 127;
    if (pan <= 0)
        pan = 0;
    if (pan >= 127)
        pan = 127;
    return provisional_sub_33340(index, &g_soundChannels[channel], volume,
                                 owner, priority, static_cast<int>(serial), static_cast<int>(loopCount), pan);
}
}
