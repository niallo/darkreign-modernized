// LP64 override for src/recovery_ab830.cpp (RVA 0xab830, Igievnt_PlayUnitActionSound).
// Uses LP64 UnitType offset 348 (0x15c) for actionSounds/responseSounds, matching
// port/overrides/tfunit_91030.cpp and port/overrides/igievnt_on_minimap_zone.cpp.

#include "retail_strings.h"

struct provisional_SoundRecord {
    unsigned char raw[16];
};

struct IgiSoundSet {
    int count;
    provisional_SoundRecord records[4];
};

struct IgiUnitType {
#ifdef DR_PORT_LP64
    unsigned char pad00[348];
#else
    unsigned char pad00[0x14c];
#endif
    IgiSoundSet actionSounds; // retail +0x14c, LP64 +348 (0x15c)
};

struct IgiUnit {
    IgiUnitType *type;        // +0x00
    int id;                   // +0x04 (LP64 +0x08)
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *cond);
int __fastcall Random_NextClockSeeded(int maxVal);

extern const char g_igiAssertCondUnit[];
extern const char g_igiEvntAssertFileLine169[];
extern const char g_igiAssertCondSoundSet[];
extern const char g_igiEvntAssertFileLine144[];
extern const char g_igiAssertCondSoundSetCount[];
extern const char g_igiEvntAssertFileLine150[];
extern const char g_igiAssertCondSoundPlayNum[];
extern const char g_igiEvntAssertFileLine152[];
}

int __fastcall provisional_Sound_033a00(provisional_SoundRecord *record, int unitId);

extern "C" void __fastcall Igievnt_PlayUnitActionSound(IgiUnit *u)
{
    if (!u) {
        DR_ASSERT_AT(169, g_igiEvntAssertFileLine169, g_igiAssertCondUnit, "u");
    }

    int unitId = u->id;
    IgiSoundSet *s = &u->type->actionSounds;
    if (!s) {
        DR_ASSERT_AT(144, g_igiEvntAssertFileLine144, g_igiAssertCondSoundSet, "s");
    }
    if (s->count > 0) {
        if (s->count > 4) {
            DR_ASSERT_AT(150, g_igiEvntAssertFileLine150, g_igiAssertCondSoundSetCount,
                         "s->count <= UNITTYPE_MAXSNDSET");
        }
        int playnum = Random_NextClockSeeded(s->count);
        if (playnum >= s->count || playnum < 0) {
            DR_ASSERT_AT(152, g_igiEvntAssertFileLine152, g_igiAssertCondSoundPlayNum,
                         "playnum < s->count && playnum >= 0");
        }
        provisional_Sound_033a00(&s->records[playnum], unitId);
    }
}
