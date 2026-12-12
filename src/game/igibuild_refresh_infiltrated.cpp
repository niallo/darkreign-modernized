#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xac920, 0xaca25) (261 bytes).
// Igievnt.c build-panel helper (queue symbol: @IgiBuild_RefreshInfiltratedUnitList@0).
// Refreshes g_igiBuildListBoxes[2] (RVA 0x347154, index 2 of g_igiBuildListBoxes
// at RVA 0x34714c) with the infiltrated enemy building's producible unit types:
// clears the list if no enemy building of specialKind == 3 is selected; otherwise
// preserves scrollY, clears the list, iterates all unit types and adds each whose
// techLevel <= slot_34f284 (scenario tech level), whose prerequisite is available
// for the selected building's team, whose buildCategory (+0xd98) != 1, and which
// the selected building can produce (Building_CanProduceUnitType), then restores
// scrollY via Slist_Scroll.
// Compiler profile: vc42-squad.

#include <stddef.h>
#include "building_full.h"
#include "unit_type.h"

struct Slist {
    unsigned char unknown00[0x38];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_56_0[4];
#endif
    int scrollY;
};

static inline int bldgTypeSpecialKind(const BuildingType *b) {
    // i386 +0x278 -> LP64 696 (unknown23a + 62).
    return *reinterpret_cast<const int *>(b->unknown23a + (0x278 - 0x23a));
}

static inline int unitTypeIsDecoy(const UnitType *u) {
    // tfunit_91030.cpp: isDecoy @ LP64 3512 (i386 +0xd98).
    return *reinterpret_cast<const int *>(reinterpret_cast<const unsigned char *>(u) + 3512);
}

static inline unsigned char unitTypeTechLevel(const UnitType *u) {
    // prereq_init.cpp: unknownfa0[38] (i386 +0xfc6, LP64 4102).
    return u->unknownfa0[38];
}

extern "C" {
extern Slist *g_igiBuildListBoxes[4];                       // RVA 0x34714c (element [2] at 0x347154)
extern Building *g_igiSelectedBuilding;                     // RVA 0x343d84
extern int g_viewTeam;                                      // RVA 0x34d664
extern int slot_34f284;                                     // RVA 0x34f284 (scenario tech level)

void __fastcall Slist_Clear(Slist *list);                   // RVA 0x34f60
void __fastcall Slist_AddItem(Slist *list, int key, const char *text,
                              void *userData, int itemIndex, int width); // RVA 0x34d30
int __fastcall Slist_Scroll(Slist *list, int dx, int dy);   // RVA 0x35510
int __fastcall Units_UnitTypeCount(void);                   // RVA 0x736c0
UnitType *__fastcall Units_GetUnitType(int index);          // RVA 0x73680
unsigned char __fastcall Building_CanProduceUnitType(unsigned short buildingTypeId,
                                                     unsigned short unitTypeId,
                                                     int team); // RVA 0xc3040
}

extern "C" void __fastcall IgiBuild_RefreshInfiltratedUnitList(void)
{
    Slist *list = g_igiBuildListBoxes[2];

    if (g_igiSelectedBuilding != 0 &&
        g_igiSelectedBuilding->team != g_viewTeam &&
        bldgTypeSpecialKind(g_igiSelectedBuilding->type) == 3) {
        int savedScrollY = g_igiBuildListBoxes[2]->scrollY;
        Slist_Clear(list);
        int i = 0;
        int count = Units_UnitTypeCount();
        for (; count > i; ++i) {
            UnitType *unitType = Units_GetUnitType(i);
            if ((int)unitTypeTechLevel(unitType) <= slot_34f284 &&
                Prereq_IsAvailable(unitType->prereqId, g_igiSelectedBuilding->team) &&
                unitTypeIsDecoy(unitType) != 1 &&
                Building_CanProduceUnitType(g_igiSelectedBuilding->type->prereqId,
                                            unitType->prereqId,
                                            g_igiSelectedBuilding->team)) {
                Slist_AddItem(list, -4, unitType->name, unitType, i, 64);
            }
        }
        Slist_Scroll(list, 0, savedScrollY);
    } else {
        Slist_Clear(list);
    }
}
