// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE (decoded sha256 c4f5c28e...)
// Target: RVA 0xabed0 (224 bytes, [0xabed0, 0xabfb0)), queue symbol: provisional_sub_abed0
// Original source: D:\Dev\Projects\DarkReign\Igievnt.c (lines 508-509, inlining RemoveUnitFromGroup lines 478-494)
// Profile: vc42-squad

#include "retail_strings.h"

#define UNITS_IGIGROUPS 10

struct IgiUnit {
    unsigned char pad00[0x04];
    unsigned long id;                         // +0x04
    unsigned char pad08[0x2d4];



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
    unsigned char groupMembership[UNITS_IGIGROUPS]; // +0x2dc
};

struct IgiUnitListNode {
    IgiUnit *unit;                            // +0x00
};

struct IgiUnitList {
    unsigned long words[3];                   // 12 bytes
};

struct IgiUnitListIterator {
    unsigned char raw[0x40];                  // 64 bytes
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall provisional_sub_6b7d0(IgiUnitListIterator *iter, IgiUnitList *list);
IgiUnit *__fastcall provisional_Iterate_06b7e0(IgiUnitListIterator *iter);
IgiUnitListNode *__fastcall UnitList_FindById(IgiUnitList *list, unsigned long unitId);
void __fastcall provisional_UnitList_RemoveId(IgiUnitList *list, unsigned long unitId);

IgiUnitList g_igiUnitGroups[UNITS_IGIGROUPS] = {};       // RVA 0x343d08

extern char g_igiAssertCondClearGroupNonNeg[];             // RVA 0x1f8844 "group >= 0"
extern char retail_source_path_001f8850[];                 // RVA 0x1f8850 "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiAssertCondClearGroupMax[];                // RVA 0x1f8874 "group < UNITS_IGIGROUPS"
extern char g_igiEvntAssertFileLine509[];                  // RVA 0x1f888c "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiAssertCondRemoveGroupNonNeg[];            // RVA 0x1f87b0 "group >= 0"
extern char retail_source_path_001f87bc[];                 // RVA 0x1f87bc "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiAssertCondRemoveGroupMax[];               // RVA 0x1f87e0 "group < UNITS_IGIGROUPS"
extern char retail_source_path_001f87f8[];                 // RVA 0x1f87f8 "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiAssertCondRemoveGroupUnit[];              // RVA 0x1f881c "u"
extern char retail_source_path_001f8820[];                 // RVA 0x1f8820 "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
}

static inline void RemoveUnitFromGroup(int group, unsigned long unitId, IgiUnit *u)
{
    if (!(group >= 0))
        DR_ASSERT_AT(478, retail_source_path_001f87bc, g_igiAssertCondRemoveGroupNonNeg, "group >= 0");
    if (!(group < UNITS_IGIGROUPS))
        DR_ASSERT_AT(479, retail_source_path_001f87f8, g_igiAssertCondRemoveGroupMax, "group < UNITS_IGIGROUPS");
    if (!u) {
        IgiUnitListNode *node = UnitList_FindById(&g_igiUnitGroups[group], unitId);
        if (!node)
            return;
        u = node->unit;
        if (!u)
            DR_ASSERT_AT(494, retail_source_path_001f8820, g_igiAssertCondRemoveGroupUnit, "u");
    }
    provisional_UnitList_RemoveId(&g_igiUnitGroups[group], unitId);
    u->groupMembership[group] = 0;
}

extern "C" void __fastcall Igievnt_ClearGroup(int group)
{
    IgiUnitListIterator iter;
    IgiUnit *u;

    if (!(group >= 0))
        DR_ASSERT_AT(508, retail_source_path_001f8850, g_igiAssertCondClearGroupNonNeg, "group >= 0");
    if (!(group < UNITS_IGIGROUPS))
        DR_ASSERT_AT(509, g_igiEvntAssertFileLine509, g_igiAssertCondClearGroupMax, "group < UNITS_IGIGROUPS");

    provisional_sub_6b7d0(&iter, &g_igiUnitGroups[group]);
    while ((u = provisional_Iterate_06b7e0(&iter)) != 0) {
        RemoveUnitFromGroup(group, u->id, u);
    }
}
