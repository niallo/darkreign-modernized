#include "unit.h"
#include "unit_type.h"
#include "unitlist.h"
#include "unitlist_layout.h"
#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA [0xaee80,0xaef32).
// Queue provenance: provisional_sub_aee80. Descriptive name, not original.
// Igievnt.c's selection sound helper is inlined here (assert lines 144-152).
struct IgiSelectionSoundRecord {
    int sound;
    int parameter;
    int unknown08;
    int unknown0c;
};
struct IgiSelectionSoundSet {
    int count;
    IgiSelectionSoundRecord records[4];
};
// Local extension view of UnitType: selectSounds is at +0x108, as also
// observed in Igievnt_ReplaceBuilding. Header promotion belongs to parent.
struct IgiSelectionSoundTypeView {
    int index;
    char name[64], symbol[64];
    unsigned char unknown84[0x94 - 0x84];
    Sprite *menuSprite;
    unsigned char unknown98[0xa8 - 0x98];
    Sprite *fielda8Sprite;
    unsigned char unknownac[0xec - 0xac];
    EffectType *effects;
    int moveMode, moveLevel, defaultAttackMode;
    unsigned char defenseType;
    unsigned char unknownfd[3];
    int vulnerability;
    unsigned char hitSize;
    unsigned char unknown105[3];
    IgiSelectionSoundSet selectSounds;
};
extern "C" {
extern UnitList g_igiSelectedUnits;
extern SquadMember *g_igiSelectedUnit;
void __fastcall IgiEvnt_SetMfdMode(int mode);
int __fastcall Random_NextClockSeeded(int limit);
int __fastcall Sound_PlayRecord(IgiSelectionSoundRecord *record, int unitId);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_igiEvntAssertFileLine144[], g_igiAssertCondSoundSet[];
extern const char g_igiEvntAssertFileLine150[], g_igiAssertCondSoundSetCount[];
extern const char g_igiEvntAssertFileLine152[], g_igiAssertCondSoundPlayNum[];
}

extern "C" void __fastcall IgiEvnt_PlaySelectionSound(void)
{
    if (UnitList_GetCount(&g_igiSelectedUnits) == 1 &&
        (g_igiSelectedUnit->type->flags & 0x100))
        IgiEvnt_SetMfdMode(1);
    if (g_igiSelectedUnit) {
        int unitId = g_igiSelectedUnit->id;
        IgiSelectionSoundSet *soundSet =
            &((IgiSelectionSoundTypeView *)g_igiSelectedUnit->type)->selectSounds;
        // Integer address test preserves the retail diagnostic under VC4.2.
        if (!(unsigned long)soundSet)
            DR_ASSERT_AT(144, g_igiEvntAssertFileLine144, g_igiAssertCondSoundSet, "s");
        if (soundSet->count > 0) {
            if (soundSet->count > 4)
                DR_ASSERT_AT(150, g_igiEvntAssertFileLine150, g_igiAssertCondSoundSetCount, "s->count <= UNITTYPE_MAXSNDSET");
            int playNum = Random_NextClockSeeded(soundSet->count);
            if (!(playNum < soundSet->count && playNum >= 0))
                DR_ASSERT_AT(152, g_igiEvntAssertFileLine152, g_igiAssertCondSoundPlayNum, "playnum < s->count && playnum >= 0");
            Sound_PlayRecord(&soundSet->records[playNum], unitId);
        }
    }
}
