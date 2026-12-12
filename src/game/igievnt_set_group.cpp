// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE (decoded sha256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Target: RVA 0xabfb0 (207 bytes, [0xabfb0, 0xac07f)), queue symbol: provisional_sub_abfb0
// Original source: D:\Dev\Projects\DarkReign\Igievnt.c (lines 527-529, inlining AddUnitToGroup lines 465-467)
// Profile: vc42-squad

#include "retail_strings.h"

#define UNITS_IGIGROUPS 10

struct IgiUnit {
    void *type;                                      // +0x000
    unsigned long id;                                // +0x004
    unsigned char pad08[0x10 - 0x08];                // +0x008..+0x00f
    unsigned char teamIndex;                         // +0x010
    unsigned char pad11[0x2dc - 0x11];               // +0x011..+0x2db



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
    unsigned char groupMembership[UNITS_IGIGROUPS];  // +0x2dc..+0x2e5
};

struct IgiUnitList {
    unsigned long words[3];                          // 12 bytes
};

struct IgiUnitListIterator {
    unsigned char raw[0x40];                         // 64 bytes
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *expr);                   // RVA 0x028740
void __fastcall provisional_sub_6b7d0(IgiUnitListIterator *iter, IgiUnitList *list);         // RVA 0x06b7d0
IgiUnit *__fastcall provisional_Iterate_06b7e0(IgiUnitListIterator *iter);                        // RVA 0x06b7e0
void __fastcall provisional_ListInsert(IgiUnitList *list, IgiUnit *unit, unsigned long id, int team); // RVA 0x053c10

extern IgiUnitList g_igiUnitGroups[UNITS_IGIGROUPS];       // RVA 0x343d08

extern char g_igiAssertCondSetGroupNonNeg[];               // RVA 0x1f88b0 "group >= 0"
extern char g_igiEvntSetGroupSourcePath[];                 // RVA 0x1f88bc "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiAssertCondSetGroupMax[];                  // RVA 0x1f88e0 "group < UNITS_IGIGROUPS"
extern char g_igiEvntAssertFileLine528[];                  // RVA 0x1f88f8 "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiAssertCondSetGroupList[];                 // RVA 0x1f891c "ul"
extern char g_igiEvntAssertFileLine529[];                  // RVA 0x1f8920 "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiAssertCondAddGroupNonNeg[];               // RVA 0x1f8744 "group >= 0"
extern char retail_source_path_001f8750[];                 // RVA 0x1f8750 "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiAssertCondAddGroupMax[];                  // RVA 0x1f8774 "group < UNITS_IGIGROUPS"
extern char retail_source_path_001f878c[];                 // RVA 0x1f878c "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
}

static inline void AddUnitToGroup(int group, IgiUnit *u)
{
    if (!(group >= 0))
        DR_ASSERT_AT(466, retail_source_path_001f8750, g_igiAssertCondAddGroupNonNeg, "group >= 0");
    if (!(group < UNITS_IGIGROUPS))
        DR_ASSERT_AT(467, retail_source_path_001f878c, g_igiAssertCondAddGroupMax, "group < UNITS_IGIGROUPS");
    provisional_ListInsert(&g_igiUnitGroups[group], u, u->id, u->teamIndex);
    u->groupMembership[group] = 1;
}

extern "C" void __fastcall Igievnt_SetGroup(int group, IgiUnitList *ul)
{
    IgiUnitListIterator iter;
    IgiUnit *u;

    if (!(group >= 0))
        DR_ASSERT_AT(527, g_igiEvntSetGroupSourcePath, g_igiAssertCondSetGroupNonNeg, "group >= 0");
    if (!(group < UNITS_IGIGROUPS))
        DR_ASSERT_AT(528, g_igiEvntAssertFileLine528, g_igiAssertCondSetGroupMax, "group < UNITS_IGIGROUPS");
    if (!ul)
        DR_ASSERT_AT(529, g_igiEvntAssertFileLine529, g_igiAssertCondSetGroupList, "ul");

    provisional_sub_6b7d0(&iter, ul);
    while ((u = provisional_Iterate_06b7e0(&iter)) != 0) {
        AddUnitToGroup(group, u);
    }
}
