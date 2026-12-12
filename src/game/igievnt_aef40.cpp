// LP64 override for src/igievnt_aef40.cpp (IgiEvnt_SelectUnitsInBox, RVA 0xaef40).
// Uses canonical LP64 SquadMember (unit_state.h) and UnitType (unit_type.h).

#include "retail_strings.h"
#include "unit_state.h"
#include "unit_type.h"

enum {
    UNITTYPE_MAXSNDSET = 4
};

struct provisional_SoundRecord {
    int unknown00;
    int value04;
    int unknown08;
    int unknown0c;
};

struct UnitSoundSet {
    int count;
    provisional_SoundRecord entries[UNITTYPE_MAXSNDSET];
};

static inline UnitSoundSet *unitTypeSelectSounds(UnitType *t) {
    // tfunit_91030.cpp: selectSoundCount @ LP64 280 (hitSize @ 276 + 4).
    return reinterpret_cast<UnitSoundSet *>(reinterpret_cast<unsigned char *>(t) + 280);
}

struct IgiUnitList {
    int count;
    void *head;
    void *tail;
};

struct UnitTeamIterator {
    unsigned storage[16];
};

int __fastcall provisional_Sound_033a00(provisional_SoundRecord *entry, int unitId);

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall provisional_Buildid_064040(BuildId *ref);
int __fastcall provisional_sub_64100(BuildId *ref);
void __fastcall UnitList_Reset(IgiUnitList *list);
unsigned __fastcall UnitList_GetCount(const IgiUnitList *list);
void *__fastcall UnitList_FindById(IgiUnitList *list, unsigned long id);
SquadMember *__fastcall UnitList_GetFirst(IgiUnitList *list);
void __fastcall provisional_ListInsert(IgiUnitList *list, SquadMember *unit, unsigned long id, int team);
void __fastcall UnitTeamIterator_Start(UnitTeamIterator *iterator, int team, int relationshipMask, int movementType);
SquadMember *__fastcall UnitTeamIterator_Next(UnitTeamIterator *iterator);
int __fastcall Random_NextClockSeeded(int range);
void __fastcall IgiEvnt_SetMode(int mode);
unsigned char __fastcall IgiEvnt_SetMfdMode(int mode);

extern int g_igiActionMode;
extern IgiUnitList g_igiSelectedUnits;
extern SquadMember *g_igiSelectedUnit;
extern Building *g_igiSelectedBuilding;
extern BuildId g_igiSelectedBuildingId;
extern unsigned int igi_346fcc;
extern int g_viewTeam;

extern const char retail_source_path_001f8680[];
extern const char g_igiEvntAssertFileLine355[];
extern const char g_igiEvntAssertFileLine144[];
extern const char g_igiEvntAssertFileLine150[];
extern const char g_igiEvntAssertFileLine152[];
extern const char g_igiAssertCondAddSelectedUnit[];
extern const char g_igiAssertCondInsertSelectedUnit[];
extern const char g_igiAssertCondSoundSet[];
extern const char g_igiAssertCondSoundSetCount[];
extern const char g_igiAssertCondSoundPlayNum[];
}

static inline void InsertSelectedUnit(SquadMember *u) {
    if (!u) {
        DR_ASSERT_FILE_AT(355, g_igiEvntAssertFileLine355,
                          "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                          g_igiAssertCondInsertSelectedUnit, "u");
    }
    provisional_ListInsert(&g_igiSelectedUnits, u, static_cast<unsigned long>(u->id), u->teamIndex);
    g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
}

static inline void AddSelectedUnitIfAbsent(SquadMember *u) {
    if (!u) {
        DR_ASSERT_FILE_AT(377, retail_source_path_001f8680,
                          "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                          g_igiAssertCondAddSelectedUnit, "u");
    }
    if (!UnitList_FindById(&g_igiSelectedUnits, static_cast<unsigned long>(u->id))) {
        InsertSelectedUnit(u);
    }
}

static inline void PlayUnitSoundSet(UnitSoundSet *s, int unitId) {
    if (!s) {
        DR_ASSERT_FILE_AT(144, g_igiEvntAssertFileLine144,
                          "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                          g_igiAssertCondSoundSet, "s");
    }
    if (s->count > 0) {
        if (s->count > UNITTYPE_MAXSNDSET) {
            DR_ASSERT_FILE_AT(150, g_igiEvntAssertFileLine150,
                              "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                              g_igiAssertCondSoundSetCount, "s->count <= UNITTYPE_MAXSNDSET");
        }
        int playnum = Random_NextClockSeeded(s->count);
        if (!(playnum < s->count && playnum >= 0)) {
            DR_ASSERT_FILE_AT(152, g_igiEvntAssertFileLine152,
                              "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                              g_igiAssertCondSoundPlayNum, "playnum < s->count && playnum >= 0");
        }
        provisional_Sound_033a00(&s->entries[playnum], unitId);
    }
}

extern "C" void __fastcall IgiEvnt_SelectUnitsInBox(
    int tileX1, int tileY1, int tileX2, int tileY2, UnitType *filterType)
{
    UnitTeamIterator iter;
    SquadMember *unit;
    unsigned short temp;

    provisional_Buildid_064040(&g_igiSelectedBuildingId);
    g_igiSelectedBuilding = 0;

    if (tileX1 > tileX2) {
        temp = static_cast<unsigned short>(tileX1);
        tileX1 = tileX2;
        tileX2 = temp;
    }
    if (tileY1 > tileY2) {
        temp = static_cast<unsigned short>(tileY1);
        tileY1 = tileY2;
        tileY2 = temp;
    }

    if (!(igi_346fcc & 3)) {
        UnitList_Reset(&g_igiSelectedUnits);
        g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
    }

    UnitTeamIterator_Start(&iter, g_viewTeam, 0, 6);
    while ((unit = UnitTeamIterator_Next(&iter)) != 0) {
        if (unit->x >= tileX1 && unit->x <= tileX2 &&
            unit->y >= tileY1 && unit->y <= tileY2) {
            if (!filterType || unit->type == filterType) {
                if (!provisional_sub_64100(&unit->destinationBuilding) || filterType) {
                    AddSelectedUnitIfAbsent(unit);
                }
            }
        }
    }

    switch (g_igiActionMode) {
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        IgiEvnt_SetMode(0);
        break;
    }

    if (UnitList_GetCount(&g_igiSelectedUnits) == 1) {
        if (g_igiSelectedUnit->type->flags & 0x100) {
            IgiEvnt_SetMfdMode(1);
        }
    }

    if (g_igiSelectedUnit) {
        PlayUnitSoundSet(unitTypeSelectSounds(g_igiSelectedUnit->type),
                         g_igiSelectedUnit->id);
    }
}
