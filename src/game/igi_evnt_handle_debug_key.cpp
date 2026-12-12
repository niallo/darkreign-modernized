#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xbb3f0, 0xbb917) (1319 bytes).
// Igievnt.c debug key handler (@IgiEvnt_HandleDebugKey@0).
// Dispatches debug hotkeys from g_igiEventKeyCode (RVA 0x346fc8):
//   0x0c ('-'): deducts 100,000 funds from g_viewTeam
//   0x0d ('='): tops up g_viewTeam funds to 2,000,000 and adjusts AI credits
//   0x0e (Bksp): enters Console_RunDebugLoop
//   0x16 ('U'): completes g_igiSelectedBuilding build timer (+0x5c), or toggles
//               speed-orders debug flag (bit 1 of igidisp_debugFlags_347914)
//   0x25 ('K'): fills draw bitmap 640x480 with color 2
//   0x29 ('`'): toggles map visibility override (bit 2 of igidisp_debugFlags_347914)
//   0x2b ('\'): toggles debug flag bit 4 of igidisp_debugFlags_347914
//   0x43 (F9):  cycles g_viewTeam backward (8..0), refreshes active build tab,
//               invalidates zone 0x2c, logs and reports team change
//   0x44 (F10): cycles g_viewTeam forward (0..8), refreshes active build tab,
//               invalidates zone 0x2c, logs and reports team change
// Compiler profile: vc42-squad.

#include <stddef.h>
#include "building_full.h"
#include "retail_strings.h"
#include "team_data.h"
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

struct IgiDebugFlags {
    unsigned char debugMode : 1;            // bit 0 (0x01)
    unsigned char speedOrders : 1;          // bit 1 (0x02)
    unsigned char revealMap : 1;            // bit 2 (0x04)
    unsigned char reservedBit3 : 1;         // bit 3 (0x08)
    unsigned char debugOverlay : 1;         // bit 4 (0x10)
};

struct GraphBitmap;
struct GraphClipRect;
struct GraphDirtyGrid;

extern "C" {
extern int g_igiEventKeyCode;                               // RVA 0x346fc8
extern int g_viewTeam;                                      // RVA 0x34d664
extern Building *g_igiSelectedBuilding;                     // RVA 0x343d84
extern IgiDebugFlags igidisp_debugFlags_347914;             // RVA 0x347914
extern int g_igiActiveBuildTab;                             // RVA 0x347144
extern Slist *g_igiBuildListBoxes[4];                       // RVA 0x34714c
extern unsigned char igi_34715c;                            // RVA 0x34715c
extern int g_gridBuildingTypeCount;                         // RVA 0x31791c
extern BuildingType *g_gridBuildingTypes;                   // RVA 0x31793c
extern const char *g_reportFile;                            // RVA 0x327608
extern int g_reportLine;                                    // RVA 0x32772c

extern char g_igiOnText[];                                  // RVA 0x1f9ed4 ("ON")
extern char g_igiOffText[];                                 // RVA 0x1f9ed8 ("OFF")
extern char g_igiSpeedOrdersFmt[];                          // RVA 0x1f9edc ("Speed-Orders is %s")
extern char g_igiNowTeamPrevFmt[];                          // RVA 0x1f9e24 ("You are now team %d")
extern char retail_source_path_001f9e38[];                  // RVA 0x1f9e38 ("D:\\Dev\\Projects\\DarkReign\\Igievnt.c")
extern char g_igiFtcTscFmt[];                               // RVA 0x1f9e5c ("FTC detected (TSC) -level %d")
extern char g_igiNowTeamNextFmt[];                          // RVA 0x1f9e7c ("You are now team %d")
extern char retail_source_path_001f9e90[];                  // RVA 0x1f9e90 ("D:\\Dev\\Projects\\DarkReign\\Igievnt.c")
extern char g_igiFtcFbgFmt[];                               // RVA 0x1f9eb4 ("FTC detected (FBG) +level %d")

void __fastcall Team_SetFunds(int team, int funds);         // RVA 0x1c60
void __cdecl Debug_Log(const char *fmt, ...);               // RVA 0x5490
void __fastcall MapTile_SetVisibilityOverride(int enable);  // RVA 0x1a190
void __fastcall IgiZone_Invalidate(int zoneId);             // RVA 0x28e80
void __fastcall Slist_AddItem(Slist *list, int key, const char *text,
                              void *userData, int itemIndex, int width); // RVA 0x34d30
void __fastcall Slist_Clear(Slist *list);                   // RVA 0x34f60
int __fastcall Slist_Scroll(Slist *list, int dx, int dy);   // RVA 0x35510
void __cdecl Game_Report(int level, const char *fmt, ...);  // RVA 0x61c90
UnitType *__fastcall Units_GetUnitType(int index);          // RVA 0x73680
int __fastcall Units_UnitTypeCount(void);                   // RVA 0x736c0
void __fastcall AiBuild_AdjustTeamCredits(int team, int delta); // RVA 0x89d40
void __fastcall Console_RunDebugLoop(void);                 // RVA 0x95b80
GraphBitmap *__fastcall Graph_GetDrawBitmap(void);          // RVA 0x9cba0
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
                                     GraphDirtyGrid *dirty, int x, int y,
                                     int width, int height, int color); // RVA 0x9d010
void __fastcall IgiBuild_RefreshInfiltratedUnitList(void);      // RVA 0xac920
void __fastcall IgiBuild_RefreshInfiltratedBuildingList(void);  // RVA 0xaca30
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

static inline void IgiBuild_RefreshActiveTab(void)
{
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
}

extern "C" void __fastcall IgiEvnt_HandleDebugKey(void)
{
    switch (g_igiEventKeyCode) {
    case 0x0c:
        Team_SetFunds(g_viewTeam, g_teamData[g_viewTeam].funds - 100000);
        break;

    case 0x0d: {
        int delta = 2000000 - g_teamData[g_viewTeam].funds;
        if (delta > 0) {
            Team_SetFunds(g_viewTeam, 2000000);
            AiBuild_AdjustTeamCredits(g_viewTeam, delta);
        }
        break;
    }

    case 0x0e:
        Console_RunDebugLoop();
        break;

    case 0x16:
        if (g_igiSelectedBuilding != 0) {
            g_igiSelectedBuilding->timerTotal = 0;
        } else {
            igidisp_debugFlags_347914.speedOrders = !igidisp_debugFlags_347914.speedOrders;
            Debug_Log(DR_STR(g_igiSpeedOrdersFmt, "Speed-Orders is %s"),
                      igidisp_debugFlags_347914.speedOrders
                          ? DR_STR(g_igiOnText, "ON")
                          : DR_STR(g_igiOffText, "OFF"));
        }
        break;

    case 0x25:
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 0, 0, 640, 480, 2);
        break;

    case 0x29:
        igidisp_debugFlags_347914.revealMap = !igidisp_debugFlags_347914.revealMap;
        MapTile_SetVisibilityOverride(igidisp_debugFlags_347914.revealMap);
        break;

    case 0x2b:
        igidisp_debugFlags_347914.debugOverlay = !igidisp_debugFlags_347914.debugOverlay;
        break;

    case 0x43:
        if (--g_viewTeam < 0) {
            g_viewTeam = 8;
        }
        IgiBuild_RefreshActiveTab();
        IgiZone_Invalidate(0x2c);
        Debug_Log(DR_STR(g_igiNowTeamPrevFmt, "You are now team %d"), g_viewTeam);
        g_reportFile = DR_STR(retail_source_path_001f9e38, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
        g_reportLine = 8817;
        Game_Report(1, DR_STR(g_igiFtcTscFmt, "FTC detected (TSC) -level %d"), g_viewTeam);
        break;

    case 0x44:
        if (++g_viewTeam >= 9) {
            g_viewTeam = 0;
        }
        IgiBuild_RefreshActiveTab();
        IgiZone_Invalidate(0x2c);
        Debug_Log(DR_STR(g_igiNowTeamNextFmt, "You are now team %d"), g_viewTeam);
        g_reportFile = DR_STR(retail_source_path_001f9e90, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
        g_reportLine = 8828;
        Game_Report(1, DR_STR(g_igiFtcFbgFmt, "FTC detected (FBG) +level %d"), g_viewTeam);
        break;
    }
}
