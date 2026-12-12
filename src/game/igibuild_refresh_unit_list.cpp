// LP64 override for src/igibuild_refresh_unit_list.cpp (IgiBuild_RefreshUnitList).
// Uses canonical LP64 UnitType from unit_type.h (prereqId @ 4066, isDecoy @ 3512).

#include "unit_type.h"
#include <stddef.h>

struct Slist {
    unsigned char unknown00[0x38];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_56_0[4];
#endif
    int scrollY;
};

static inline int unitTypeBuildCategory(const UnitType *u) {
    // tfunit_91030.cpp: isDecoy @ LP64 3512 (i386 +0xd98; +16B past empExplosion/terraformExplosion).
    return *reinterpret_cast<const int *>(
        reinterpret_cast<const unsigned char *>(u) + 3512);
}

extern "C" {
extern Slist *g_igiBuildListBoxes[4];                       // RVA 0x34714c
extern unsigned char igi_34715c;                            // RVA 0x34715c (special/advanced filter)
extern int g_viewTeam;                                      // RVA 0x34d664

void __fastcall Slist_Clear(Slist *list);                   // RVA 0x34f60
void __fastcall Slist_AddItem(Slist *list, int key, const char *text,
                              void *userData, int itemIndex, int width); // RVA 0x34d30
int __fastcall Slist_Scroll(Slist *list, int dx, int dy);   // RVA 0x35510
int __fastcall Units_UnitTypeCount(void);                   // RVA 0x736c0
UnitType *__fastcall Units_GetUnitType(int index);          // RVA 0x73680
unsigned char __fastcall Prereq_IsAvailable(unsigned short prereqId, int team); // RVA 0xc23b0
}

extern "C" void __fastcall IgiBuild_RefreshUnitList(void)
{
    Slist *list = g_igiBuildListBoxes[0];
    int savedScrollY = list->scrollY;
    Slist_Clear(list);
    int count = Units_UnitTypeCount();
    for (int i = 0; i < count; ++i) {
        UnitType *unitType = Units_GetUnitType(i);
        if (Prereq_IsAvailable(unitType->prereqId, g_viewTeam)) {
            int cat = unitTypeBuildCategory(unitType);
            if ((igi_34715c && cat == 1) ||
                (!igi_34715c && cat != 1)) {
                Slist_AddItem(list, -4, unitType->name, unitType, i, 64);
            }
        }
    }
    Slist_Scroll(list, 0, savedScrollY);
}
