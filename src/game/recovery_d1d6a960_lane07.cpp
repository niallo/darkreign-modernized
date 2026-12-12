// LP64 override for src/recovery_d1d6a960_lane07.cpp.
// Fixes Sound_RequestHasNoEffect (RVA 0x33330) to read the 8-byte SoundEffect*
// at offset +0x08 of the packed 16-byte LP64 SoundRecord written by
// port/overrides/sound_create_effect.cpp (+0: i16 serial, +2: i16 volume,
// +4: i32 loopCount, +8: SoundEffect *effect), instead of +0x10.
#include <stdint.h>
#include <string.h>
#include "sound_accounting.h"

struct PlaybackRequest {
    int16_t serial;
    int16_t volume;
    int32_t loopCount;
    SoundEffect *effect;
};
static_assert(sizeof(PlaybackRequest) == 16, "LP64 PlaybackRequest must be 16 bytes");

extern "C" {
extern unsigned g_tileWordA, g_tileWordB;
extern int g_igiCapturedZone, g_soundCdTrack, g_soundCacheLimit;
extern unsigned char g_soundDigitalActive;
extern int g_mapViewColumns, g_mapViewRows;

unsigned long __fastcall provisional_sub_15680(unsigned long seed,
    const char *directory, const char *pattern);

void __fastcall meterrain_helper_08() {}
void __fastcall Tactics_NoOpHook() {}
unsigned long __fastcall Crc_Dir(const char *directory, const char *pattern) {
    return provisional_sub_15680(0, directory, pattern);
}
unsigned __fastcall Tile_GetHvaRate() { return g_tileWordA; }
unsigned __fastcall Tile_GetHvaActiveCount() { return g_tileWordB; }
int __fastcall Igi_IsCapturedZoneModeThree() { return g_igiCapturedZone == 3; }

// RVA 0x33330: byte result in AL, effect pointer at packed request +8 on LP64.
unsigned char __fastcall Sound_RequestHasNoEffect(PlaybackRequest *request) {
    if (!request) return 1;
    SoundEffect *effect = 0;
    memcpy(&effect, reinterpret_cast<const unsigned char *>(request) + 8, sizeof(effect));
    return effect == 0;
}

int __fastcall Sound_GetCdTrack() { return g_soundCdTrack; }
void __fastcall Sound_SetCacheLimit(int bytes) {
    if (bytes <= 0) bytes = 0;
    g_soundCacheLimit = bytes;
}
unsigned char __fastcall Sound_HasDigital() { return g_soundDigitalActive; }
int __fastcall SearchViewport_GetColumns() { return g_mapViewColumns; }
int __fastcall SearchViewport_GetRows() { return g_mapViewRows; }
}
