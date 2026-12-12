// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xac520, 0xac6c8) (424 bytes).
// Source unit: Igievnt.c (anchored by Game_Assert source path strings at
// 0x1f89a0 [line 682], 0x1f8974 [line 644], 0x1f8554 [line 144],
// 0x1f8598 [line 150], and 0x1f85e0 [line 152]).
// Provisional symbol: provisional_sub_ac520 (Igievnt.c routine at 0xac520).
// Semantic symbol: Igievnt_ReplaceBuilding (@Igievnt_ReplaceBuilding@8).
// Called from building replacement/upgrade paths (0x4c88c9, 0x4c9011).
// If the currently selected building ID (g_igiSelectedBuildingId.id at
// RVA 0x343d8c) matches oldBuildingId, re-selects the replacement building
// via the inlined Igievnt_SelectBuilding helper.

#include "building_id.h"
#include "retail_strings.h"
#include "unit_id.h"

enum {
    BUILDING_MAX_ATTACHED_UNITS = 4,
    UNITTYPE_MAXSNDSET = 4
};

struct IgiSoundRecord {
    int unknown00;
    int value04;
    int unknown08;
    int unknown0c;
};

struct UnitSoundSet {
    int count;
    IgiSoundRecord entries[UNITTYPE_MAXSNDSET];
};

struct IgiUnitType {
#ifdef DR_PORT_LP64
    unsigned char pad00[280];
#else
    unsigned char pad00[0x108];
#endif
    UnitSoundSet selectSounds;
};

struct IgiUnit {
    IgiUnitType *type;
#ifdef DR_PORT_LP64
    int id;
    unsigned char pad0c[12];
#else
    unsigned long id;
    unsigned char pad08[0x10 - 0x08];
#endif
    unsigned char teamIndex;
};

struct IgiUnitList {
    int count;
    void *head;
    void *tail;
};

struct IgiBuilding {
    unsigned char pad00[0x18];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_24_0[24];
#endif
    UnitId attachedUnits[BUILDING_MAX_ATTACHED_UNITS];
};

extern "C" {
// Claimed and bound callees (config/claims.json and config/bindings.json)
void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall provisional_Buildid_064040(BuildId *ref);
void __fastcall provisional_sub_64070(BuildId *ref, Building *building);
void __fastcall UnitList_Reset(IgiUnitList *list);
IgiUnit *__fastcall UnitList_GetFirst(IgiUnitList *list);
void __fastcall provisional_ListInsert(IgiUnitList *list, IgiUnit *unit, unsigned long id, int team);
void __fastcall UnitList_PurgeInvalidForTeam(IgiUnitList *list, int team);
void __fastcall Igievnt_UpdateSelectionState(void);
int __fastcall Random_NextClockSeeded(int range);
int __fastcall Sound_PlayRecord(IgiSoundRecord *entry, int unitId);

// Bound globals (config/bindings.json)
extern IgiUnitList g_igiSelectedUnits;      // RVA 0x343cfc: active selected unit list
extern IgiUnit *g_igiSelectedUnit;      // RVA 0x343d80: primary selected unit
extern Building *g_igiSelectedBuilding;     // RVA 0x343d84: currently selected building
extern BuildId g_igiSelectedBuildingId;     // RVA 0x343d88: BuildId handle for selected building (.id at 0x343d8c)
extern int g_viewTeam;                      // RVA 0x34d664: current player/view team

// Bound Game_Assert strings for inlined helpers (lines 144, 150, 152, 644)
extern const char g_igiEvntAssertFileLine144[];    // RVA 0x1f8554: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiEvntAssertFileLine150[];    // RVA 0x1f8598: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiEvntAssertFileLine152[];    // RVA 0x1f85e0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondSoundSet[];       // RVA 0x1f8550: "s"
extern const char g_igiAssertCondSoundSetCount[];  // RVA 0x1f8578: "s->count <= UNITTYPE_MAXSNDSET"
extern const char g_igiAssertCondSoundPlayNum[];   // RVA 0x1f85bc: "playnum < s->count && playnum >= 0"
extern const char g_igiEvntAssertFileLine644[];    // RVA 0x1f8974: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondSelectBuilding[]; // RVA 0x1f8970: "b"

// Unbound Game_Assert strings for line 682 (proposed bindings in handoff)
extern const char g_igiEvntAssertFileLine682[];     // RVA 0x1f89a0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondReplaceBuilding[]; // RVA 0x1f8998: "newb"
}

static inline void PlayUnitSoundSet(UnitSoundSet *s, int unitId)
{
    if (!s) {
        DR_ASSERT_FILE_AT(
            144,
            g_igiEvntAssertFileLine144,
            "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
            g_igiAssertCondSoundSet,
            "s");
    }
    if (s->count > 0) {
        if (s->count > UNITTYPE_MAXSNDSET) {
            DR_ASSERT_FILE_AT(
                150,
                g_igiEvntAssertFileLine150,
                "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                g_igiAssertCondSoundSetCount,
                "s->count <= UNITTYPE_MAXSNDSET");
        }
        int playnum = Random_NextClockSeeded(s->count);
        if (!(playnum < s->count && playnum >= 0)) {
            DR_ASSERT_FILE_AT(
                152,
                g_igiEvntAssertFileLine152,
                "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                g_igiAssertCondSoundPlayNum,
                "playnum < s->count && playnum >= 0");
        }
        Sound_PlayRecord(&s->entries[playnum], unitId);
    }
}

static inline void SelectBuildingInline(IgiBuilding *b)
{
    int foundUnit = 0;

    if (!b) {
        DR_ASSERT_FILE_AT(
            644,
            g_igiEvntAssertFileLine644,
            "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
            g_igiAssertCondSelectBuilding,
            "b");
    }

    provisional_Buildid_064040(&g_igiSelectedBuildingId);
    g_igiSelectedBuilding = 0;

    UnitList_Reset(&g_igiSelectedUnits);
    g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);

    for (int slot = 0; slot < BUILDING_MAX_ATTACHED_UNITS; ++slot) {
        IgiUnit *u = reinterpret_cast<IgiUnit *>(UnitId_GetUnit(&b->attachedUnits[slot]));
        if (u) {
            provisional_ListInsert(&g_igiSelectedUnits, u, u->id, u->teamIndex);
            g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
            foundUnit = 1;
        }
    }

    if (foundUnit) {
        UnitList_PurgeInvalidForTeam(&g_igiSelectedUnits, g_viewTeam);
        g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
        Igievnt_UpdateSelectionState();
        if (g_igiSelectedUnit) {
            PlayUnitSoundSet(&g_igiSelectedUnit->type->selectSounds,
                             static_cast<int>(g_igiSelectedUnit->id));
        }
    } else {
        provisional_sub_64070(&g_igiSelectedBuildingId, reinterpret_cast<Building *>(b));
        g_igiSelectedBuilding = BuildId_Get(&g_igiSelectedBuildingId);
    }
}

extern "C" void __fastcall Igievnt_ReplaceBuilding(int oldBuildingId, IgiBuilding *newb)
{
    if (!newb) {
        DR_ASSERT_FILE_AT(
            682,
            g_igiEvntAssertFileLine682,
            "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
            g_igiAssertCondReplaceBuilding,
            "newb");
    }

    if (g_igiSelectedBuildingId.id == oldBuildingId) {
        SelectBuildingInline(newb);
    }
}
