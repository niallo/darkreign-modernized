#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xacb70, 0xaccf0) (384 bytes; jump table at 0xaccf0).
// Queue entry was mis-split at 0xacb80 (368 bytes, skipping the 16-byte prologue at 0xacb70).
// Igievnt.c build-panel helper (proposed semantic symbol: @IgiBuild_RefreshActiveList@0).
// Refreshes the currently active build-panel list box based on g_igiActiveBuildTab:
//   case 0: refreshes g_igiBuildListBoxes[0] with available unit types matching
//           g_igiShowSpecialBuildItems (buildCategory == 1 vs != 1).
//   case 1: refreshes g_igiBuildListBoxes[1] with available non-hidden building
//           definitions matching g_igiShowSpecialBuildItems (isSpecial != 0 vs == 0).
//   case 2: calls IgiBuild_RefreshInfiltratedUnitList().
//   case 3: calls IgiBuild_RefreshInfiltratedBuildingList().
// Finally invalidates build-panel zone 0x2c via IgiZone_Invalidate(0x2c).
// Compiler profile: vc42-squad.

#include <stddef.h>

struct Slist {
    unsigned char unknown00[0x38];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_56_0[4];
#endif
    int scrollY;
};

struct IgiBuildUnitType {
    int index;                             // +0x00
    char name[64];                         // +0x04
#ifdef DR_PORT_LP64
    unsigned char unknown44[3512 - 68];
    int buildCategory;                     // LP64: 3512 (tfunit_91030.cpp isDecoy)
    unsigned char unknownd9c[4066 - 3516];
    unsigned short prereqId;               // LP64: 4066
    unsigned char unknownfa4[4104 - 4068];
#else
    unsigned char unknown44[0xd98 - 0x44];
    int buildCategory;                     // +0xd98 (1 = special/advanced tab)
    unsigned char unknownd9c[0xfa2 - 0xd9c];
    unsigned short prereqId;               // +0xfa2
    unsigned char unknownfa4[0xfc8 - 0xfa4];
#endif
};

struct IgiBuildBuildingType {
#ifdef DR_PORT_LP64
    unsigned char unknown00[176];
    char name[64];                         // LP64: 176
    unsigned char unknownc8[632 - 240];
    unsigned short prereqId;               // LP64: 632
    unsigned char unknown23a[736 - 634];
    void *isSpecial;                       // LP64: 736 (BuildingType::original)
    void *isHidden;                        // LP64: 744 (BuildingType::upgradesFrom)
    unsigned char unknown2a0[816 - 752];
#else
    unsigned char unknown00[0x88];
    char name[64];                         // +0x88
    unsigned char unknownc8[0x238 - 0xc8];
    unsigned short prereqId;               // +0x238
    unsigned char unknown23a[0x298 - 0x23a];
    int isSpecial;                         // +0x298 (original / special link)
    int isHidden;                          // +0x29c (upgradesFrom link)
    unsigned char unknown2a0[0x2cc - 0x2a0];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(IgiBuildUnitType) == 4104, "IgiBuildUnitType LP64 stride");
static_assert(sizeof(IgiBuildBuildingType) == 816, "IgiBuildBuildingType LP64 stride");
#endif

DR_I386_SIZE_CHECK(CheckUnitTypeSize, sizeof(IgiBuildUnitType) == 0xfc8);
DR_I386_SIZE_CHECK(CheckUnitTypeName, offsetof(IgiBuildUnitType, name) == 0x04);
DR_I386_SIZE_CHECK(CheckUnitTypeCategory, offsetof(IgiBuildUnitType, buildCategory) == 0xd98);
DR_I386_SIZE_CHECK(CheckUnitTypePrereq, offsetof(IgiBuildUnitType, prereqId) == 0xfa2);

DR_I386_SIZE_CHECK(CheckBuildingTypeSize, sizeof(IgiBuildBuildingType) == 0x2cc);
DR_I386_SIZE_CHECK(CheckBuildingTypeName, offsetof(IgiBuildBuildingType, name) == 0x88);
DR_I386_SIZE_CHECK(CheckBuildingTypePrereq, offsetof(IgiBuildBuildingType, prereqId) == 0x238);
DR_I386_SIZE_CHECK(CheckBuildingTypeIsSpecial, offsetof(IgiBuildBuildingType, isSpecial) == 0x298);
DR_I386_SIZE_CHECK(CheckBuildingTypeIsHidden, offsetof(IgiBuildBuildingType, isHidden) == 0x29c);

extern "C" {
extern int g_igiActiveBuildTab;                         // RVA 0x347144
extern Slist *g_igiBuildListBoxes[4];                   // RVA 0x34714c
extern unsigned char igi_34715c;                        // RVA 0x34715c (show special/advanced build items)
extern int g_viewTeam;                                  // RVA 0x34d664
extern int g_gridBuildingTypeCount;                     // RVA 0x31791c
extern IgiBuildBuildingType *g_gridBuildingTypes;       // RVA 0x31793c

void __fastcall Slist_Clear(Slist *list);               // RVA 0x34f60
void __fastcall Slist_AddItem(Slist *list, int key, const char *text,
                              void *userData, int itemIndex, int width); // RVA 0x34d30
int __fastcall Slist_Scroll(Slist *list, int dx, int dy); // RVA 0x35510
int __fastcall Units_UnitTypeCount(void);               // RVA 0x736c0
IgiBuildUnitType *__fastcall Units_GetUnitType(int index); // RVA 0x73680
unsigned char __fastcall Prereq_IsAvailable(unsigned short prereqId, int team); // RVA 0xc23b0
void __fastcall IgiBuild_RefreshInfiltratedUnitList(void); // RVA 0xac920
void __fastcall IgiBuild_RefreshInfiltratedBuildingList(void); // RVA 0xaca30
void __fastcall IgiZone_Invalidate(int zoneId);         // RVA 0x28e80
}

extern "C" void __fastcall IgiBuild_RefreshActiveList(void)
{
    Slist *list;
    int savedScrollY;
    int i;

    switch (g_igiActiveBuildTab) {
    case 0: {
        list = g_igiBuildListBoxes[0];
        savedScrollY = list->scrollY;
        Slist_Clear(list);
        int count = Units_UnitTypeCount();
        for (i = 0; count > i; ++i) {
            IgiBuildUnitType *unitType = Units_GetUnitType(i);
            if (Prereq_IsAvailable(unitType->prereqId, g_viewTeam)) {
                if ((igi_34715c && unitType->buildCategory == 1) ||
                    (!igi_34715c && unitType->buildCategory != 1)) {
                    Slist_AddItem(list, -4, unitType->name, unitType, i, 64);
                }
            }
        }
        Slist_Scroll(list, 0, savedScrollY);
        break;
    }
    case 1: {
        list = g_igiBuildListBoxes[1];
        savedScrollY = list->scrollY;
        Slist_Clear(list);
        for (i = 0; i < g_gridBuildingTypeCount; ++i) {
            if (Prereq_IsAvailable(g_gridBuildingTypes[i].prereqId, g_viewTeam) &&
                !g_gridBuildingTypes[i].isHidden) {
                if ((igi_34715c && g_gridBuildingTypes[i].isSpecial) ||
                    (!igi_34715c && !g_gridBuildingTypes[i].isSpecial)) {
                    Slist_AddItem(list, -4, g_gridBuildingTypes[i].name,
                                  &g_gridBuildingTypes[i], i, 64);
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
}
