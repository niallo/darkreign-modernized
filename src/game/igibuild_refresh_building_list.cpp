// LP64 override for src/igibuild_refresh_building_list.cpp (IgiBuild_RefreshBuildingList).
// Uses canonical LP64 BuildingType from building_full.h (sizeof == 816 vs i386 0x2cc).

#include "dr_types.h"
#include "building_full.h"
#include <stddef.h>

struct Slist {
    unsigned char unknown00[0x38];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_56_0[4];
#endif
    int scrollY;
};

extern "C" {
extern Slist *g_igiBuildListBoxes[4];                       // RVA 0x34714c (element [1] at 0x347150)
extern unsigned char igi_34715c;                            // RVA 0x34715c (special/advanced filter)
extern int g_viewTeam;                                      // RVA 0x34d664
extern int g_gridBuildingTypeCount;                         // RVA 0x31791c
extern BuildingType *g_gridBuildingTypes;                   // RVA 0x31793c

void __fastcall Slist_Clear(Slist *list);                   // RVA 0x34f60
void __fastcall Slist_AddItem(Slist *list, int key, const char *text,
                              void *userData, int itemIndex, int width); // RVA 0x34d30
int __fastcall Slist_Scroll(Slist *list, int dx, int dy);   // RVA 0x35510
unsigned char __fastcall Prereq_IsAvailable(unsigned short prereqId, int team); // RVA 0xc23b0
}

extern "C" void __fastcall IgiBuild_RefreshBuildingList(void)
{
    Slist *list = g_igiBuildListBoxes[1];
    int savedScrollY = list->scrollY;
    Slist_Clear(list);
    for (int i = 0; i < g_gridBuildingTypeCount; ++i) {
        if (Prereq_IsAvailable(g_gridBuildingTypes[i].prereqId, g_viewTeam)) {
            if (!g_gridBuildingTypes[i].upgradesFrom) {
                if ((igi_34715c && g_gridBuildingTypes[i].original) ||
                    (!igi_34715c && !g_gridBuildingTypes[i].original)) {
                    Slist_AddItem(list, -4, g_gridBuildingTypes[i].name,
                                  &g_gridBuildingTypes[i], i, 64);
                }
            }
        }
    }
    Slist_Scroll(list, 0, savedScrollY);
}
