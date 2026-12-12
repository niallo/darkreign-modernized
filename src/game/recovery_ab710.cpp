#include "retail_strings.h"

/*
 * Retail RVA 0xab710 (119 bytes), queue symbol provisional_sub_ab710.
 * Source: D:\Dev\Projects\DarkReign\Igievnt.c (lines 144-152).
 * Plays a randomly selected sound from a unit sound set.
 */

struct provisional_SoundRecord {
    unsigned char data[0x10];
};

struct IgiSoundSet {
    int count;
    provisional_SoundRecord records[4];
};

int __fastcall provisional_Sound_033a00(provisional_SoundRecord *record, int param);

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Random_NextClockSeeded(int limit);

extern char g_igiEvntAssertFileLine144[];
extern char g_igiAssertCondSoundSet[];
extern char g_igiEvntAssertFileLine150[];
extern char g_igiAssertCondSoundSetCount[];
extern char g_igiEvntAssertFileLine152[];
extern char g_igiAssertCondSoundPlayNum[];
}

extern "C" void __fastcall Igi_PlayRandomSoundFromSet(IgiSoundSet *soundSet, int param)
{
    int playNum;

    if (!soundSet) {
        DR_ASSERT_AT(144, g_igiEvntAssertFileLine144, g_igiAssertCondSoundSet, "s");
    }

    if (soundSet->count > 0) {
        if (soundSet->count > 4) {
            DR_ASSERT_AT(150, g_igiEvntAssertFileLine150, g_igiAssertCondSoundSetCount, "s->count <= UNITTYPE_MAXSNDSET");
        }

        playNum = Random_NextClockSeeded(soundSet->count);

        if (playNum >= soundSet->count || playNum < 0) {
            DR_ASSERT_AT(152, g_igiEvntAssertFileLine152, g_igiAssertCondSoundPlayNum, "playnum < s->count && playnum >= 0");
        }

        provisional_Sound_033a00(&soundSet->records[playNum], param);
    }
}
