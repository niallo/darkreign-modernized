// LP64 override for src/sound_set_loop_count.cpp (RVA 0x33260).
// Matches packed 16-byte SoundRecord layout (+0: i16 serial, +2: i16 vol, +4: i32 loopCount, +8: void *sfx).
#include <stdint.h>
#include <string.h>
#include "retail_strings.h"

struct SoundPlaybackRecord {
    int16_t serial;
    int16_t volume;
    int32_t loopCount;
    void *sfx;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_soundSetLoopCountFile[];
extern const char g_soundAssertLoopCountNonNegative[];

void __fastcall Sound_SetLoopCount(SoundPlaybackRecord *sound, int lp) {
    if (lp < 0) {
        DR_ASSERT_FILE_AT(
            676,
            g_soundSetLoopCountFile,
            "D:\\Dev\\Projects\\DarkReign\\Sound.c",
            g_soundAssertLoopCountNonNegative,
            "lp >= 0");
    }
    int32_t v = static_cast<int32_t>(lp);
    memcpy(reinterpret_cast<unsigned char *>(sound) + 4, &v, 4);
}
}
