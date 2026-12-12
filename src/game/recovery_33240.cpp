// LP64 override for src/recovery_33240.cpp (Sound_ResetState, RVA 0x33240).
// Matches packed 16-byte SoundRecord layout written by port/overrides/sound_create_effect.cpp:
//   +0: int16_t serial = -1
//   +2: int16_t volume = -1
//   +4: int32_t loopCount = -1
//   +8: void *sfx = nullptr (8 zero bytes, instead of 32-bit {-1, 0} -> 0xffffffff garbage ptr)
#include <stdint.h>
#include <string.h>

struct SoundState {
    int16_t serial;
    int16_t volume;
    int32_t loopCount;
    void *sfx;
};
static_assert(sizeof(SoundState) == 16, "LP64 SoundState must be 16 bytes");

extern "C" void __fastcall Sound_ResetState(SoundState *state) {
    if (!state) return;
    int16_t neg16 = -1;
    int32_t neg32 = -1;
    void *nullSfx = 0;
    unsigned char *dst = reinterpret_cast<unsigned char *>(state);
    memcpy(dst + 0, &neg16, 2);
    memcpy(dst + 2, &neg16, 2);
    memcpy(dst + 4, &neg32, 4);
    memcpy(dst + 8, &nullSfx, sizeof(nullSfx));
}
