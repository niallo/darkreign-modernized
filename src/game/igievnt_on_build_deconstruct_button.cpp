#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xb6950, 0xb6c6c) (796 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c
// Symbol: @IgiEvnt_OnBuildDeconstructButton@4
// Compiler profile: vc42-squad.

#include "building_full.h"
#include "retail_strings.h"
#include "unit_type.h"

static inline int unitTypeIsDecoy(const UnitType *u) {
    // tfunit_91030.cpp: isDecoy @ LP64 3512.
    return *reinterpret_cast<const int *>(reinterpret_cast<const unsigned char *>(u) + 3512);
}

struct IgiZoneEntry {
    int type;
#ifdef DR_PORT_LP64
    unsigned char pad04[36];
    int pressed;
    unsigned char pad20[136 - 44];
#else
    unsigned char pad04[0x18];
    int pressed;
    unsigned char pad20[0x54];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(IgiZoneEntry) == 136, "IgiZoneEntry LP64 stride");
#endif

struct Slist {
    unsigned char unknown00[0x38];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_56_0[4];
#endif
    int scrollY;
};

extern "C" {
extern const char retail_source_path_001f8f88[];
extern const char g_igiAssertSetStdButtonType[];
extern const char retail_source_path_001f8e78[];
extern const char g_igiAssertPressStdButtonType[];
extern const char retail_source_path_001f8f00[];
extern const char g_igiAssertReleaseStdButtonType[];

extern IgiZoneEntry proposed_zones[];                       // RVA 0x343db4
extern int g_igiActiveBuildTab;                             // RVA 0x347144
extern Slist *g_igiBuildListBoxes[4];                       // RVA 0x34714c
extern unsigned char igi_34715c;                            // RVA 0x34715c
extern int g_gridBuildingTypeCount;                         // RVA 0x31791c
extern BuildingType *g_gridBuildingTypes;                   // RVA 0x31793c

void __fastcall Game_Assert(int line, const char *file, const char *expr); // RVA 0x28740
void __fastcall IgiZone_Invalidate(int zoneId);                            // RVA 0x28e80
void __fastcall Slist_AddItem(Slist *list, int key, const char *text,
                              void *userData, int itemIndex, int width);   // RVA 0x34d30
void __fastcall Slist_Clear(Slist *list);                                  // RVA 0x34f60
int __fastcall Slist_Scroll(Slist *list, int dx, int dy);                  // RVA 0x35510
UnitType *__fastcall Units_GetUnitType(int index);                         // RVA 0x73680
int __fastcall Units_UnitTypeCount(void);                                  // RVA 0x736c0
void __fastcall IgiBuild_RefreshBuildingList(void);                        // RVA 0xac860
void __fastcall IgiBuild_RefreshInfiltratedUnitList(void);                 // RVA 0xac920
void __fastcall IgiBuild_RefreshInfiltratedBuildingList(void);             // RVA 0xaca30
int __fastcall IgiEvnt_HandleButtonEvent(int zoneId, int eventType, int mode); // RVA 0xb2330
}

static inline void __fastcall IgiEvnt_PressStdButtonInline(int zoneId)
{
    if (proposed_zones[zoneId].type != 0) {
        DR_ASSERT_AT(1463, retail_source_path_001f8e78, g_igiAssertPressStdButtonType,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (proposed_zones[zoneId].pressed != 1) {
        proposed_zones[zoneId].pressed = 1;
        IgiZone_Invalidate(zoneId);
    }
}

static inline void __fastcall IgiEvnt_ReleaseStdButtonInline(int zoneId)
{
    if (proposed_zones[zoneId].type != 0) {
        DR_ASSERT_AT(1479, retail_source_path_001f8f00, g_igiAssertReleaseStdButtonType,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (proposed_zones[zoneId].pressed != 0) {
        proposed_zones[zoneId].pressed = 0;
        IgiZone_Invalidate(zoneId);
    }
}

static inline void __fastcall IgiEvnt_SetStdButtonStateInline(int zoneId, int pressed)
{
    if (proposed_zones[zoneId].type != 0) {
        DR_ASSERT_AT(1495, retail_source_path_001f8f88, g_igiAssertSetStdButtonType,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (pressed) {
        IgiEvnt_PressStdButtonInline(zoneId);
    } else {
        IgiEvnt_ReleaseStdButtonInline(zoneId);
    }
}

static inline void IgiBuild_RefreshUnitListInline(void)
{
    Slist *list = g_igiBuildListBoxes[0];
    int savedScrollY = list->scrollY;
    Slist_Clear(list);
    int count = Units_UnitTypeCount();
    for (int i = 0; i < count; ++i) {
        UnitType *unitType = Units_GetUnitType(i);
        if (Prereq_IsAvailable(unitType->prereqId, g_viewTeam)) {
            int isDecoy = unitTypeIsDecoy(unitType);
            if ((igi_34715c && isDecoy == 1) ||
                (!igi_34715c && isDecoy != 1)) {
                Slist_AddItem(list, -4, unitType->name, unitType, i, 64);
            }
        }
    }
    Slist_Scroll(list, 0, savedScrollY);
}

static inline void IgiBuild_RefreshBuildingListInline(void)
{
    Slist *list = g_igiBuildListBoxes[1];
    int savedScrollY = list->scrollY;
    Slist_Clear(list);
    for (int i = 0; i < g_gridBuildingTypeCount; ++i) {
        if (Prereq_IsAvailable(g_gridBuildingTypes[i].prereqId, g_viewTeam)) {
            BuildingType *building = &g_gridBuildingTypes[i];
            if (building->upgradesFrom == 0) {
                if ((igi_34715c && building->original != 0) ||
                    (!igi_34715c && building->original == 0)) {
                    Slist_AddItem(list, -4, building->name, building, i, 64);
                }
            }
        }
    }
    Slist_Scroll(list, 0, savedScrollY);
}

extern "C" void __fastcall IgiEvnt_OnBuildDeconstructButton(int eventType)
{
    IgiEvnt_SetStdButtonStateInline(0x2a, igi_34715c);

    switch (IgiEvnt_HandleButtonEvent(0x2a, eventType, 2)) {
    case 1:
        igi_34715c = 1;
        switch (g_igiActiveBuildTab) {
        case 0:
            IgiBuild_RefreshUnitListInline();
            break;
        case 1:
            IgiBuild_RefreshBuildingList();
            break;
        case 2:
            IgiBuild_RefreshInfiltratedUnitList();
            break;
        case 3:
            IgiBuild_RefreshInfiltratedBuildingList();
            break;
        }
        IgiZone_Invalidate(0x2c);
        break;

    case 2:
        igi_34715c = 0;
        switch (g_igiActiveBuildTab) {
        case 0:
            IgiBuild_RefreshUnitListInline();
            break;
        case 1:
            IgiBuild_RefreshBuildingListInline();
            break;
        case 2:
            IgiBuild_RefreshInfiltratedUnitList();
            break;
        case 3:
            IgiBuild_RefreshInfiltratedBuildingList();
            break;
        }
        IgiZone_Invalidate(0x2c);
        break;
    }
}
