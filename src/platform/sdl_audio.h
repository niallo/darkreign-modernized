#pragma once

#include <cstdint>

extern "C" {

struct DrAudioStats {
    unsigned samplesLoaded;
    unsigned samplesStarted;
    unsigned redbookTracksFound;
    unsigned redbookPlays;
    unsigned framesMixed;
};

void dr_sdl_audio_mix_frames(int16_t *outStereo, int numFrames);
void dr_sdl_audio_get_stats(DrAudioStats *outStats);

}  // extern "C"
