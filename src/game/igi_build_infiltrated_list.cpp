#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xaca30, 0xacb2f) (255 bytes).
// Igievnt.c build-panel helper (queue symbol: @IgiBuild_RefreshInfiltratedBuildingList@0).
// Refreshes g_igiBuildListBoxes[3] (RVA 0x347158, index 3 of g_igiBuildListBoxes
// at RVA 0x34714c) with the infiltrated enemy building's buildable buildings:
// clears the list if no enemy building of specialKind == 1 is selected; otherwise
// preserves scrollY, clears the list, adds every building definition whose
// techLevel <= slot_34f284 (scenario tech level), whose prerequisite is available
// for the selected building's team, and whose original (+0x298) and upgradesFrom
// (+0x29c) fields are both zero, then restores scrollY via Slist_Scroll.
// Compiler profile: vc42-squad.

#include <stddef.h>
#include "building_full.h"

struct Slist {
    unsigned char unknown00[0x38];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_56_0[4];
#endif
    int scrollY;
};

static inline unsigned char bldgTypeTechLevel(const BuildingType *b) {
    // prereq_init.cpp: unknown23a[16] (i386 +0x24a, LP64 650).
    return b->unknown23a[16];
}

static inline int bldgTypeSpecialKind(const BuildingType *b) {
    // i386 +0x278 -> LP64 696 (unknown23a + 62).
    return *reinterpret_cast<const int *>(b->unknown23a + (0x278 - 0x23a));
}

extern "C" {
extern Slist *g_igiBuildListBoxes[4];                       // RVA 0x34714c (element [3] at 0x347158)
extern Building *g_igiSelectedBuilding;                     // RVA 0x343d84
extern int g_viewTeam;                                      // RVA 0x34d664
extern int g_gridBuildingTypeCount;                         // RVA 0x31791c
extern BuildingType *g_gridBuildingTypes;                   // RVA 0x31793c
extern int slot_34f284;                                     // RVA 0x34f284 (scenario tech level)

void __fastcall Slist_Clear(Slist *list);                   // RVA 0x34f60
void __fastcall Slist_AddItem(Slist *list, int key, const char *text,
                              void *userData, int itemIndex, int width); // RVA 0x34d30
int __fastcall Slist_Scroll(Slist *list, int dx, int dy);   // RVA 0x35510
}

extern "C" void __fastcall IgiBuild_RefreshInfiltratedBuildingList(void)
{
    Slist *list = g_igiBuildListBoxes[3];

    if (g_igiSelectedBuilding != 0 &&
        g_igiSelectedBuilding->team != g_viewTeam &&
        bldgTypeSpecialKind(g_igiSelectedBuilding->type) == 1) {
        int savedScrollY = g_igiBuildListBoxes[3]->scrollY;
        Slist_Clear(list);
        for (int i = 0; i < g_gridBuildingTypeCount; ++i) {
            if ((int)bldgTypeTechLevel(&g_gridBuildingTypes[i]) <= slot_34f284 &&
                Prereq_IsAvailable(g_gridBuildingTypes[i].prereqId,
                                   g_igiSelectedBuilding->team) &&
                !g_gridBuildingTypes[i].upgradesFrom &&
                !g_gridBuildingTypes[i].original) {
                Slist_AddItem(list, -4, g_gridBuildingTypes[i].name,
                              &g_gridBuildingTypes[i], i, 64);
            }
        }
        Slist_Scroll(list, 0, savedScrollY);
    } else {
        Slist_Clear(list);
    }
}
