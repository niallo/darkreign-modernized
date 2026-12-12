// LP64 override for src/sound_play_entry.cpp (RVA 0x33a00).
// Matches packed 16-byte SoundEffect layout written by port/overrides/sound_create_effect.cpp:
//   +0: int16_t serial, +2: int16_t volume, +4: int32_t loopCount, +8: SoundSfx *sfx
#include <stdint.h>
#include <string.h>

struct provisional_SoundRecord {
    int16_t serial;
    int16_t volume;
    int32_t loopCount;
    void *sfx;
};
extern "C" const char provisional_condition_1d1ccc[];
extern "C" const char provisional_path_1d1cd0[];
extern "C" void __fastcall Game_Assert(int, const char *, const char *);
extern "C" int __fastcall provisional_sub_334f0(provisional_SoundRecord *, int, int, int, int);

int __fastcall provisional_Sound_033a00(provisional_SoundRecord *entry, int argument)
{
    if (!entry)
        Game_Assert(1029, provisional_path_1d1cd0, provisional_condition_1d1ccc);
    int16_t vol = 0;
    memcpy(&vol, reinterpret_cast<const unsigned char *>(entry) + 2, 2);
    return provisional_sub_334f0(entry, argument, static_cast<int>(vol), -1, 64);
}

extern "C" int __fastcall Sound_PlayRecord(provisional_SoundRecord *entry, int argument)
{
    return provisional_Sound_033a00(entry, argument);
}
