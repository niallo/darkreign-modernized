#include "dr_types.h"
#include "igizone.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xbf660, 0xbf8dc) (636 bytes).
// Igievnt.c: @Igievnt_NotifyEvent@4 (legacy binding: @f_bf660@4).
// Dispatches in-game interface events:
//   0: updates the game speed slider (g_igiSpeedSlider at 0x3462fc), invalidates
//      zone 0x52, and in active net sessions posts g_msgChangeSpeed with the
//      local/host team 0 player name.
//   1: refreshes the active build tab list (0 = units, 1 = buildings,
//      2 = infiltrated units, 3 = infiltrated buildings) and invalidates zone 0x2c.
//   2: invalidates zones 0x44, 0x45, and 0x46.
//   default: reports "Unknown event type [%d]" via Game_Report.
// Compiler profile: vc42-squad.

#include <stddef.h>
#include "building_full.h"
#include "retail_strings.h"
#include "unit_type.h"

struct Slist {
    unsigned char unknown00[0x38];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_56_0[4];
#endif
    int scrollY;
};

static inline int unitTypeIsDecoy(const UnitType *u) {
    // tfunit_91030.cpp: isDecoy @ LP64 3512 (i386 +0xd98).
    return *reinterpret_cast<const int *>(reinterpret_cast<const unsigned char *>(u) + 3512);
}

#ifdef DR_PORT_LP64
static_assert(sizeof(BuildingType) == 816, "BuildingType LP64 stride");
static_assert(offsetof(BuildingType, prereqId) == 632, "BuildingType::prereqId LP64 offset");
static_assert(offsetof(BuildingType, original) == 736, "BuildingType::original LP64 offset");
static_assert(offsetof(BuildingType, upgradesFrom) == 744, "BuildingType::upgradesFrom LP64 offset");
static_assert(offsetof(UnitType, prereqId) == 4066, "UnitType::prereqId LP64 offset");
#endif

extern "C" {
extern char g_igiUnknownEventFile[];                        // RVA 0x1fa334
extern char g_igiUnknownEventTypeMsg[];                     // RVA 0x1fa358
extern const char *g_reportFile;                            // RVA 0x327608
extern int g_reportLine;                                    // RVA 0x32772c

extern int g_gameSpeed;                                     // RVA 0x34f28c
extern void *g_msgChangeSpeed;                              // RVA 0x318454

extern int g_igiActiveBuildTab;                             // RVA 0x347144
extern Slist *g_igiBuildListBoxes[4];                       // RVA 0x34714c
extern unsigned char igi_34715c;                            // RVA 0x34715c
extern int g_viewTeam;                                      // RVA 0x34d664
extern int g_gridBuildingTypeCount;                         // RVA 0x31791c
extern BuildingType *g_gridBuildingTypes;                   // RVA 0x31793c

void __fastcall IgiZone_Invalidate(int zoneId);             // RVA 0x28e80
void __fastcall Slist_Clear(Slist *list);                   // RVA 0x34f60
void __fastcall Slist_AddItem(Slist *list, int key, const char *text,
                              void *userData, int itemIndex, int width); // RVA 0x34d30
int __fastcall Slist_Scroll(Slist *list, int dx, int dy);   // RVA 0x35510
void __cdecl Game_Report(int level, const char *fmt, ...);  // RVA 0x61c90
void __cdecl GameMsg_PostFormatted(void *msg, ...);         // RVA 0x63960
int __fastcall Units_UnitTypeCount(void);                   // RVA 0x736c0
UnitType *__fastcall Units_GetUnitType(int index);          // RVA 0x73680
void __fastcall IgiBuild_RefreshInfiltratedUnitList(void);  // RVA 0xac920
void __fastcall IgiBuild_RefreshInfiltratedBuildingList(void); // RVA 0xaca30
int __fastcall NetSession_IsActive(void);                   // RVA 0x18d400
void *__fastcall NetSlot_ForTeam(int team);                 // RVA 0x1901f0
const char *__fastcall NetSlot_GetPlayerName(void *slot);   // RVA 0x190660
}

extern "C" void __fastcall Igievnt_NotifyEvent(int eventType)
{
    switch (eventType) {
    case 0:
        {
            ZoneSliderPayload &sl = zones[0x52].slider;
            sl.value = (sl.maxValue < (unsigned short)g_gameSpeed)
                    ? sl.maxValue
                    : (unsigned short)g_gameSpeed;
            if (sl.maxValue > 0) {
                sl.thumbPos = (unsigned short)(
                    (sl.value * sl.trackWidth) / sl.maxValue);
            } else {
                sl.thumbPos = 0;
            }
            IgiZone_Invalidate(0x52);
            if (NetSession_IsActive()) {
                GameMsg_PostFormatted(g_msgChangeSpeed,
                                      NetSlot_GetPlayerName(NetSlot_ForTeam(0)));
            }
        }
        break;

    case 1:
        switch (g_igiActiveBuildTab) {
        case 0:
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
            break;

        case 1:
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
        IgiZone_Invalidate(0x44);
        IgiZone_Invalidate(0x45);
        IgiZone_Invalidate(0x46);
        break;

    default:
        g_reportFile = DR_STR(g_igiUnknownEventFile, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
        g_reportLine = 0x299e;
        Game_Report(1, DR_STR(g_igiUnknownEventTypeMsg, "Unknown event type [%d]"), eventType);
        break;
    }
}
