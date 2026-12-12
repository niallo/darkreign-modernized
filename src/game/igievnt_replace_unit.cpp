// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xac160, 0xac345) (485 bytes).
// Source unit: Igievnt.c (anchored by Game_Assert source path strings at
// 0x1f894c, 0x1f8680, 0x1f8658, 0x1f87bc, 0x1f87f8, 0x1f8820, 0x1f8720,
// 0x1f8750, and 0x1f878c).
// Provisional symbol: provisional_sub_ac160 (binding: @callee_ac160@8).
// Semantic symbol: Igievnt_ReplaceUnit (@Igievnt_ReplaceUnit@8).
// Replaces a unit ID with a replacement unit in the active selection list
// and across all UNITS_IGIGROUPS (10) hotkey unit groups.

#include "retail_strings.h"

enum {
    UNITS_IGIGROUPS = 10
};

struct IgiUnitList {
    int count;
    void *head;
    void *tail;
};

struct IgiUnit {
    void *type;
    unsigned long id;
    unsigned char pad08[0x10 - 0x08];
    unsigned char teamIndex;
    unsigned char pad11[0x2dc - 0x11];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_0[80];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_1[40];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_3[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_4[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_5[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_6[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_7[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_8[8];
#endif
    unsigned char groupMembership[UNITS_IGIGROUPS];
};

struct IgiUnitListNode {
    IgiUnit *unit;
    unsigned long id;
    IgiUnitListNode *next;
};

extern "C" {
// Bound callees (config/claims.json and config/bindings.json)
void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall provisional_ListInsert(IgiUnitList *list, IgiUnit *unit, unsigned long id, int team);
void __fastcall provisional_UnitList_RemoveId(IgiUnitList *list, unsigned long id);
IgiUnitListNode *__fastcall UnitList_FindById(IgiUnitList *list, unsigned long id);
IgiUnit *__fastcall UnitList_GetFirst(IgiUnitList *list);
void __fastcall Igievnt_UpdateSelectionState(void);

// Unbound callee (RVA 0x54010; recorded in missing_bindings)
void __fastcall UnitList_PurgeInvalidForTeam(IgiUnitList *list, int team);

// Bound globals (config/bindings.json)
extern IgiUnitList g_igiSelectedUnits;                // RVA 0x343cfc: active selection unit list
extern IgiUnit *g_igiSelectedUnit;     // RVA 0x343d80: primary selected unit
extern int g_viewTeam;                      // RVA 0x34d664: current player/view team

// Unbound global (RVA 0x343d08; recorded in missing_bindings)
extern IgiUnitList g_igiUnitGroups[UNITS_IGIGROUPS]; // RVA 0x343d08..0x343d80 (10 * 12 bytes)

// Bound Game_Assert source path strings (config/bindings.json)
extern const char retail_source_path_001f894c[]; // RVA 0x1f894c: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char retail_source_path_001f8680[]; // RVA 0x1f8680: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiEvntAssertFileLine355[]; // RVA 0x1f8658: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char retail_source_path_001f87bc[]; // RVA 0x1f87bc: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char retail_source_path_001f87f8[]; // RVA 0x1f87f8: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char retail_source_path_001f8820[]; // RVA 0x1f8820: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char retail_source_path_001f8720[]; // RVA 0x1f8720: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char retail_source_path_001f8750[]; // RVA 0x1f8750: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char retail_source_path_001f878c[]; // RVA 0x1f878c: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"

// Unbound Game_Assert condition strings (recorded in missing_bindings)
extern const char g_igiAssertCondReplaceNewUnit[];    // RVA 0x1f8944: "newunit"
extern const char g_igiAssertCondAddSelectedUnit[];   // RVA 0x1f867c: "u"
extern const char g_igiAssertCondInsertSelectedUnit[];// RVA 0x1f8654: "u"
extern const char g_igiAssertCondRemoveGroupNonNeg[]; // RVA 0x1f87b0: "group >= 0"
extern const char g_igiAssertCondRemoveGroupMax[];    // RVA 0x1f87e0: "group < UNITS_IGIGROUPS"
extern const char g_igiAssertCondRemoveGroupUnit[];   // RVA 0x1f881c: "u"
extern const char g_igiAssertCondAddGroupUnit[];      // RVA 0x1f871c: "u"
extern const char g_igiAssertCondAddGroupNonNeg[];    // RVA 0x1f8744: "group >= 0"
extern const char g_igiAssertCondAddGroupMax[];       // RVA 0x1f8774: "group < UNITS_IGIGROUPS"
}

static inline void InsertSelectedUnit(IgiUnit *u)
{
    if (!u)
        DR_ASSERT_AT(355, g_igiEvntAssertFileLine355, g_igiAssertCondInsertSelectedUnit, "u");
    provisional_ListInsert(&g_igiSelectedUnits, u, u->id, u->teamIndex);
    g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
}

static inline void AddSelectedUnitIfAbsent(IgiUnit *u)
{
    if (!u)
        DR_ASSERT_AT(377, retail_source_path_001f8680, g_igiAssertCondAddSelectedUnit, "u");
    if (!UnitList_FindById(&g_igiSelectedUnits, u->id))
        InsertSelectedUnit(u);
    UnitList_PurgeInvalidForTeam(&g_igiSelectedUnits, g_viewTeam);
    g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
    Igievnt_UpdateSelectionState();
}

static inline void AddUnitToGroup(int group, IgiUnit *u)
{
    if (!u)
        DR_ASSERT_AT(465, retail_source_path_001f8720, g_igiAssertCondAddGroupUnit, "u");
    if (group < 0)
        DR_ASSERT_AT(466, retail_source_path_001f8750, g_igiAssertCondAddGroupNonNeg, "group >= 0");
    if (group >= UNITS_IGIGROUPS)
        DR_ASSERT_AT(467, retail_source_path_001f878c, g_igiAssertCondAddGroupMax, "group < UNITS_IGIGROUPS");
    provisional_ListInsert(&g_igiUnitGroups[group], u, u->id, u->teamIndex);
    u->groupMembership[group] = 1;
}

static inline void RemoveUnitIdFromGroup(int group, unsigned long unitId)
{
    IgiUnitListNode *node;

    if (group < 0)
        DR_ASSERT_AT(478, retail_source_path_001f87bc, g_igiAssertCondRemoveGroupNonNeg, "group >= 0");
    if (group >= UNITS_IGIGROUPS)
        DR_ASSERT_AT(479, retail_source_path_001f87f8, g_igiAssertCondRemoveGroupMax, "group < UNITS_IGIGROUPS");

    node = UnitList_FindById(&g_igiUnitGroups[group], unitId);
    if (node) {
        IgiUnit *u = node->unit;
        if (!u)
            DR_ASSERT_AT(494, retail_source_path_001f8820, g_igiAssertCondRemoveGroupUnit, "u");
        provisional_UnitList_RemoveId(&g_igiUnitGroups[group], unitId);
        u->groupMembership[group] = 0;
    }
}

extern "C" void __fastcall Igievnt_ReplaceUnit(unsigned long oldId, IgiUnit *newunit)
{
    int group;

    if (!newunit)
        DR_ASSERT_AT(579, retail_source_path_001f894c, g_igiAssertCondReplaceNewUnit, "newunit");

    if (UnitList_FindById(&g_igiSelectedUnits, oldId)) {
        provisional_UnitList_RemoveId(&g_igiSelectedUnits, oldId);
        AddSelectedUnitIfAbsent(newunit);
    }

    for (group = 0; group < UNITS_IGIGROUPS; ++group) {
        if (UnitList_FindById(&g_igiUnitGroups[group], oldId)) {
            RemoveUnitIdFromGroup(group, oldId);
            AddUnitToGroup(group, newunit);
        }
    }
}
