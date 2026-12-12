#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xbf8f0, 0xbfb80) (656 bytes).
// Igievnt.c in-game event handler (queue symbol: sub_bf8f0).
// Dispatches eventType:
//   0: update game-speed slider zone (0x52) from g_gameSpeed and post network message
//   1: refresh active build-panel list box (tab 0..3) and invalidate zone 0x2c
//   2: invalidate alliance/team zones 0x44, 0x45, 0x46
//   default: report unknown event type via Game_Report (Igievnt.c line 10654)
#include "building_full.h"
#include "game_report.h"
#include "igizone.h"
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

extern "C" {
extern int g_gameSpeed;                                 // RVA 0x34f28c
extern void *g_msgChangeSpeed;                          // RVA 0x318454 (MSG_CHANGESPEED)
extern int g_igiActiveBuildTab;                         // RVA 0x347144 (active build tab 0..3)
extern Slist *g_igiBuildListBoxes[4];                   // RVA 0x34714c
extern unsigned char igi_34715c;                        // RVA 0x34715c (special/advanced filter)
extern int g_viewTeam;                                  // RVA 0x34d664
extern int g_gridBuildingTypeCount;                     // RVA 0x31791c
extern BuildingType *g_gridBuildingTypes;               // RVA 0x31793c

extern const char g_igiUnknownEventFile[];              // RVA 0x1fa334 ("D:\\Dev\\Projects\\DarkReign\\Igievnt.c")
extern const char g_igiUnknownEventTypeMsg[];           // RVA 0x1fa358 ("Unknown event type [%d]")

void __fastcall IgiZone_Invalidate(int zoneId);         // RVA 0x28e80
int __fastcall NetSession_IsActive(void);               // RVA 0x18d400
void *__fastcall NetSlot_ForTeam(int team);             // RVA 0x1901f0
const char *__fastcall NetSlot_GetPlayerName(void *slot); // RVA 0x190660
void __cdecl GameMsg_PostFormatted(void *msg, ...);     // RVA 0x63960 (semantic alias for _f_63960)
void __fastcall Slist_Clear(Slist *list);               // RVA 0x34f60
void __fastcall Slist_AddItem(Slist *list, int key, const char *text,
                               void *userData, int itemIndex, int width); // RVA 0x34d30
int __fastcall Slist_Scroll(Slist *list, int dx, int dy);                 // RVA 0x35510
int __fastcall Units_UnitTypeCount(void);               // RVA 0x736c0
UnitType *__fastcall Units_GetUnitType(int index);      // RVA 0x73680
void __fastcall IgiBuild_RefreshInfiltratedUnitList(void);     // RVA 0xac920
void __fastcall IgiBuild_RefreshInfiltratedBuildingList(void); // RVA 0xaca30
}

extern "C" void __fastcall IgiEvnt_HandleEvent(int eventType, int team)
{
    switch (eventType) {
    case 0: {
        int speed = g_gameSpeed;
        ZoneSliderPayload &sl = zones[0x52].slider;
        unsigned short maxVal = sl.maxValue;
        sl.value = ((unsigned short)speed > maxVal) ? maxVal : (unsigned short)speed;
        if (sl.maxValue > 0) {
            sl.thumbPos = (unsigned short)((sl.value * sl.trackWidth) / sl.maxValue);
        } else {
            sl.thumbPos = 0;
        }
        IgiZone_Invalidate(0x52);
        if (NetSession_IsActive()) {
            GameMsg_PostFormatted(g_msgChangeSpeed, NetSlot_GetPlayerName(NetSlot_ForTeam(team)));
        }
        break;
    }

    case 1: {
        switch (g_igiActiveBuildTab) {
        case 0: {
            Slist *list = g_igiBuildListBoxes[0];
            int savedScrollY = list->scrollY;
            Slist_Clear(list);
            int count = Units_UnitTypeCount();
            for (int i = 0; count > i; ++i) {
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
        break;
    }

    case 2:
        IgiZone_Invalidate(0x44);
        IgiZone_Invalidate(0x45);
        IgiZone_Invalidate(0x46);
        break;

    default:
        g_reportFile = DR_STR(g_igiUnknownEventFile, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
        g_reportLine = 10654;
        Game_Report(1, DR_STR(g_igiUnknownEventTypeMsg, "Unknown event type [%d]"), eventType);
        break;
    }
}
