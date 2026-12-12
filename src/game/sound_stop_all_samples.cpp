// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x332f0, 0x33330) (64 bytes).
// Source unit: Sound.c.
// Semantic symbol: @Sound_StopAllSamples@0 (replaces legacy @provisional_sub_332f0@0).
// Direct callers: RVA 0xf410, RVA 0x7fbd4.
//
// Stops every digital sound channel whose Miles sample handle is not in the
// finished state (AIL_sample_status != 2), returning 1 if any sample was
// stopped and 0 otherwise.

#include "sound_channels.h"

extern "C" {
__declspec(dllimport) unsigned int __stdcall AIL_sample_status(void *sample);
__declspec(dllimport) void __stdcall AIL_end_sample(void *sample);
}

extern "C" unsigned char __fastcall Sound_StopAllSamples() {
    unsigned char stopped = 0;
    for (int i = 0; i < g_soundChannelCount; ++i) {
        if (AIL_sample_status(g_soundChannels[i].sample) != 2) {
            AIL_end_sample(g_soundChannels[i].sample);
            stopped = 1;
        }
    }
    return stopped;
}
