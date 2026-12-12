// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xac080, 0xac153) (211 bytes).
// Source unit: Igievnt.c (anchored by Game_Assert source path strings at
// 0x1f8720, 0x1f8750, and 0x1f878c, lines 465-467).
// Queue/Semantic symbol: Igievnt_RebuildUnitGroups (@Igievnt_RebuildUnitGroups@0).
// Resets all 10 unit group lists (g_igiUnitGroups[0..9]), then iterates over
// all units via UnitTeamIterator_StartAll / UnitTeamIterator_Next and
// re-inserts each unit into every group where unit->groupMembership[group] != 0.

#include "retail_strings.h"
#include "unitlist.h"
#include "unitlist_layout.h"

enum {
    UNITS_IGIGROUPS = 10
};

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

struct UnitTeamIterator {
    unsigned char raw[0x40];
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *expr);                   // RVA 0x028740
void __fastcall provisional_ListInsert(UnitList *list, IgiUnit *unit, unsigned long id, int team);  // RVA 0x053c10
void __fastcall UnitTeamIterator_StartAll(UnitTeamIterator *iterator);                       // RVA 0x06b570
IgiUnit *__fastcall UnitTeamIterator_Next(UnitTeamIterator *iterator);                       // RVA 0x06b6f0

extern UnitList g_igiUnitGroups[UNITS_IGIGROUPS];     // RVA 0x343d08
extern char g_igiAssertCondAddGroupUnit[];            // RVA 0x1f871c ("u")
extern char retail_source_path_001f8720[];            // RVA 0x1f8720 ("D:\\Dev\\Projects\\DarkReign\\Igievnt.c")
extern char g_igiAssertCondAddGroupNonNeg[];          // RVA 0x1f8744 ("group >= 0")
extern char retail_source_path_001f8750[];            // RVA 0x1f8750 ("D:\\Dev\\Projects\\DarkReign\\Igievnt.c")
extern char g_igiAssertCondAddGroupMax[];             // RVA 0x1f8774 ("group < UNITS_IGIGROUPS")
extern char retail_source_path_001f878c[];            // RVA 0x1f878c ("D:\\Dev\\Projects\\DarkReign\\Igievnt.c")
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

extern "C" void __fastcall Igievnt_RebuildUnitGroups(void)
{
    int i;
    UnitTeamIterator iter;
    IgiUnit *u;

    for (i = 0; i < UNITS_IGIGROUPS; i++) {
        UnitList_Reset(&g_igiUnitGroups[i]);
    }

    UnitTeamIterator_StartAll(&iter);
    while ((u = UnitTeamIterator_Next(&iter)) != 0) {
        int group;
        for (group = 0; group < UNITS_IGIGROUPS; group++) {
            if (u->groupMembership[group]) {
                AddUnitToGroup(group, u);
            }
        }
    }
}
