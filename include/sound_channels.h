#pragma once
#include <stddef.h>
#include "sound_accounting.h"

// LP64 override for include/sound_channels.h.
// Canonical 32-byte SoundChannel layout matching src/sound_cd_volume.cpp (PlaybackChannel),
// src/sound_load_effect.cpp, port/overrides/recovery_33a40.cpp (Sound_AllocChannel),
// port/overrides/sound_pending_clear.cpp, and port/overrides/recovery_b3fc0e1a_batch02.cpp:
//   +0x00: void *sample        (8 bytes)
//   +0x08: SoundEffect *effect (8 bytes)
//   +0x10: int owner           (4 bytes)
//   +0x14: int priority        (4 bytes)
//   +0x18: int field10         (4 bytes; serial / stateId)
//   +0x1c: unsigned char reserved (1 byte; inUse)
//   +0x1d: unsigned char rest[3]  (3 bytes)
struct SoundChannel {
    void *sample;
    unsigned char rest[0x18];
};

struct SoundPlaybackState {
    SoundEffect *effect;
    int owner, priority, field10;
    unsigned char reserved;
    unsigned char rest[3];
};

#ifdef __cplusplus
static_assert(sizeof(SoundChannel) == 32, "LP64 SoundChannel must be 32 bytes");
static_assert(sizeof(SoundPlaybackState) == 24, "LP64 SoundPlaybackState must be 24 bytes");
static_assert(offsetof(SoundChannel, rest) + offsetof(SoundPlaybackState, field10) == 0x18,
              "LP64 SoundChannel serial/field10 must be at +0x18");
static_assert(offsetof(SoundChannel, rest) + offsetof(SoundPlaybackState, reserved) == 0x1c,
              "LP64 SoundChannel reserved/inUse must be at +0x1c");
#endif

static inline SoundPlaybackState &soundPlayback(SoundChannel &channel) {
    return *reinterpret_cast<SoundPlaybackState *>(channel.rest);
}

extern "C" {
extern SoundChannel g_soundChannels[8];
extern int g_soundChannelCount;
extern unsigned char g_soundDigitalActive;
}
