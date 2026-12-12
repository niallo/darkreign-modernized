// RVA 0xab790 (150 B), profile vc42-squad, Igievnt.c (queue symbol: provisional_sub_ab790).
// Plays a random sound from a unit's selection sound set (+0x108 on UnitType).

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
    unsigned char pad00[280];
#else
    unsigned char pad00[0x108];
#endif
    IgiSoundSet selectSounds; // +0x108
};

struct IgiUnit {
    IgiUnitType *type;        // +0x00
    int id;                   // +0x04
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *cond); // RVA 0x28740
int __fastcall Random_NextClockSeeded(int maxVal); // RVA 0x946d0

extern const char g_igiAssertCondSelectUnit[];    // RVA 0x1f8604: "u"
extern const char retail_source_path_001f8608[];   // RVA 0x1f8608: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondSoundSet[];      // RVA 0x1f8550: "s"
extern const char g_igiEvntAssertFileLine144[];   // RVA 0x1f8554: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondSoundSetCount[]; // RVA 0x1f8578: "s->count <= UNITTYPE_MAXSNDSET"
extern const char g_igiEvntAssertFileLine150[];   // RVA 0x1f8598: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondSoundPlayNum[];  // RVA 0x1f85bc: "playnum < s->count && playnum >= 0"
extern const char g_igiEvntAssertFileLine152[];   // RVA 0x1f85e0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
}

int __fastcall provisional_Sound_033a00(provisional_SoundRecord *record, int unitId); // RVA 0x33a00

extern "C" void __fastcall Igievnt_PlayUnitSelectSound(IgiUnit *u) {
    if (!u) {
        DR_ASSERT_AT(161, retail_source_path_001f8608, g_igiAssertCondSelectUnit, "u");
    }

    int unitId = u->id;
    IgiSoundSet *s = &u->type->selectSounds;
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
