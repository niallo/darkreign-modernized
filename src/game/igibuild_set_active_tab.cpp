// LP64 override for src/igibuild_set_active_tab.cpp (IgiBuild_SetActiveTab).
// Uses canonical LP64 BuildingType (building_full.h) and UnitType (unit_type.h).

#include "dr_types.h"
#include "building_full.h"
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
    // tfunit_91030.cpp: isDecoy @ LP64 3512 (i386 +0xd98).
    return *reinterpret_cast<const int *>(
        reinterpret_cast<const unsigned char *>(u) + 3512);
}

extern "C" {
extern int g_igiActiveBuildTab;                             // RVA 0x347144
Slist *g_igiBuildListBoxes[4] = {};                       // RVA 0x34714c
extern unsigned char igi_34715c;                            // RVA 0x34715c (special/advanced filter)
extern int g_viewTeam;                                      // RVA 0x34d664
extern int g_gridBuildingTypeCount;                         // RVA 0x31791c
extern BuildingType *g_gridBuildingTypes;                   // RVA 0x31793c

void __fastcall IgiZone_DispatchEvent(int zoneId, int state);        // RVA 0x66960
void __fastcall IgiZone_SetStatus(int zoneId, int enabled);          // RVA 0x66ad0
void __fastcall IgiZone_Invalidate(int zoneId);                      // RVA 0x28e80
void __fastcall IgiDisp_MarkPanelsDirty(void);                       // RVA 0x287e0
void __fastcall Slist_Clear(Slist *list);                            // RVA 0x34f60
void __fastcall Slist_AddItem(Slist *list, int key, const char *text,
                              void *userData, int itemIndex, int width); // RVA 0x34d30
int __fastcall Slist_Scroll(Slist *list, int dx, int dy);            // RVA 0x35510
int __fastcall Units_UnitTypeCount(void);                            // RVA 0x736c0
UnitType *__fastcall Units_GetUnitType(int index);                   // RVA 0x73680
unsigned char __fastcall Prereq_IsAvailable(unsigned short prereqId, int team); // RVA 0xc23b0
void __fastcall IgiBuild_RefreshInfiltratedUnitList(void);           // RVA 0xac920
void __fastcall IgiBuild_RefreshInfiltratedBuildingList(void);       // RVA 0xaca30
}

extern "C" void __fastcall IgiBuild_SetActiveTab(int tab)
{
    g_igiActiveBuildTab = tab;
    IgiZone_DispatchEvent(0x2c, 1);
    IgiZone_SetStatus(0x2b, 1);
    IgiZone_SetStatus(0x2a, 1);
    if (g_igiActiveBuildTab >= 2 && g_igiActiveBuildTab <= 3) {
        IgiZone_SetStatus(0x2b, 0);
        IgiZone_SetStatus(0x2a, 0);
    }

    switch (g_igiActiveBuildTab) {
    case 0: {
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
        break;
    }
    case 1: {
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
        break;
    }
    case 2:
        IgiBuild_RefreshInfiltratedUnitList();
        break;
    case 3:
        IgiBuild_RefreshInfiltratedBuildingList();
        break;
    }

    IgiZone_Invalidate(0x2c);
    IgiDisp_MarkPanelsDirty();
}
