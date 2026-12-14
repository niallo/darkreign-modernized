#include "battle_hud.h"
#include "range_overlay.h"
#include "dr_types.h"
// Independent reconstruction of decoded GOG 2.1.0.46 DKREIGN.EXE
// RVA [0x169b0, 0x16cc2) (786 bytes) from D:\Dev\Projects\DarkReign\Igiinit.c.
// Semantic symbol: @Igi_InitSession@0 (direct caller at RVA 0x16d69).
//
// Legacy bound extern names (igi_*, igidisp_*, provisional_Buildid_064040,
// provisional_Trail_056520) are declared using their exact config/bindings.json
// and config/claims.json COFF symbols so relocation resolution matches retail.

#include <stddef.h>
#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unitlist.h"
#include "unitlist_layout.h"

struct IgiAllianceSlot {
    int active;
    int team;
    int available;
};

struct IgiViewPos {
    int x;
    int y;
};

struct IgiDebugFlags {
    unsigned char showDebug0 : 1;
    unsigned char showDebug1 : 1;
    unsigned char showDebug2 : 1;
    unsigned char showDebug3 : 1;
    unsigned char showDebug4 : 1;
    unsigned char showDebug5 : 1;
    unsigned char showDebug6 : 1;
    unsigned char showDebug7 : 1;
    unsigned char showDebug8 : 1;
};

DR_I386_SIZE_CHECK(AllianceSlotStrideCheck, sizeof(IgiAllianceSlot) == 12);
DR_I386_SIZE_CHECK(ViewPosStrideCheck, sizeof(IgiViewPos) == 8);
DR_I386_SIZE_CHECK(UnitListStrideCheck, sizeof(UnitList) == 12);
DR_I386_SIZE_CHECK(TeamStrideCheck, sizeof(TeamData) == 628);

extern "C" {
extern int g_igiOrderMode;                       // 0x343ce0
extern int g_igiActionMode;                             // 0x343ce4
extern int g_igiMapDragMode;                             // 0x343ce8
extern int g_igiListDragMode;                             // 0x343cec
extern int g_igiCapturedZone;                      // 0x343cf8
UnitList g_igiSelectedUnits = {};                // 0x343cfc
extern UnitList g_igiUnitGroups[10];               // 0x343d08
extern void *g_igiSelectedUnit;                // 0x343d80
extern void *g_igiSelectedBuilding;                           // 0x343d84
extern unsigned char g_igiSelectedBuildingId[];                 // 0x343d88 (BuildId)
extern unsigned char g_igiViewTeamByte;                   // 0x343d90
extern unsigned char igidisp_flag_343d91;          // 0x343d91
extern unsigned char g_igiBuildHighlightPending;                   // 0x343d92
extern int igi_346a40;                             // 0x346a40
extern int igi_347050;                             // 0x347050
extern int igi_347054;                             // 0x347054
extern int igi_347058;                             // 0x347058
extern int igi_34705c;                             // 0x34705c
extern int igi_347064;                             // 0x347064
extern unsigned short g_igiScrollSpeed;            // 0x347068
extern int igi_347070;                             // 0x347070
extern int igi_347074;                             // 0x347074
extern int igi_347078;                             // 0x347078
extern int igi_34707c;                             // 0x34707c
extern int g_igiDisplayedFunds;                             // 0x347080
extern int g_igiActiveBuildTab;                             // 0x347144
extern unsigned short g_igiSelectedBuildingIndex;                  // 0x347148
extern unsigned char igi_34715c;                   // 0x34715c
extern void *igi_347160;                           // 0x347160
extern int igi_347164;                             // 0x347164
extern unsigned char g_igiOrdersTab;               // 0x347168
extern unsigned short g_igiGlobalTrailSeqNum;                  // 0x347270
extern int g_igiTrailMode;                         // 0x347274
extern void *g_igiSelectedWaypoint;                           // 0x347278
extern int g_igiSelectedTrailIndex;                // 0x347280
extern unsigned char g_igiPendingTrail[];          // 0x347284 (Trail record)
extern void *g_igiSelectedTrail;                   // 0x34728c
extern unsigned char g_igiTrailModeChoices;        // 0x347290
extern unsigned char igi_347291;                   // 0x347291
extern unsigned char igi_347292;                   // 0x347292
extern unsigned char g_igiTrailsTab;               // 0x347293
extern unsigned char g_igiTrailCreateFlag;         // 0x347294
extern int g_igiAllianceSelectedRow;               // 0x34729c
extern int igi_3472a0;                             // 0x3472a0
extern IgiAllianceSlot g_igiAllianceSlots[7];      // 0x3474a8
extern unsigned char igi_3475ff;                   // 0x3475ff
extern unsigned char g_igiDialogPrimaryText;                   // 0x34760c
extern unsigned char g_igiDialogSecondaryText;                   // 0x34770b
extern int g_igiDialogConfirmCallback;                             // 0x34780c
IgiDebugFlags igidisp_debugFlags_347914 = {};    // 0x347914
extern int igi_347918;                             // 0x347918
extern int igi_34791c;                             // 0x34791c
extern int igi_347920;                             // 0x347920
extern int igi_347924;                             // 0x347924
extern int igi_347928;                             // 0x347928
extern int igi_34792c;                             // 0x34792c
extern int igi_347930;                             // 0x347930
extern IgiViewPos g_igiSavedViewPositions[9];      // 0x347934
IgiViewPos g_igiInitialViewPos = {};             // 0x34797c
extern int g_viewTeam;                             // 0x34d664
extern unsigned char g_tacticsEnableAdvanced;      // 0x34f2af
extern int g_mapViewX;                             // 0x1d3df0
extern int g_mapViewY;                             // 0x1d3df4

extern const char retail_source_path_001c975c[];   // 0x1c975c
extern const char g_igiTeamPosFormat[];            // 0x1c9780

void __fastcall provisional_Buildid_064040(void *buildId);
void __fastcall provisional_Trail_056520(void *trail);
void __fastcall Igi_SetAllianceSlotState(int slotIndex, int state);
}

extern "C" void __fastcall Igi_InitSession() {
    hud::reset();
    ranges::reset();
    g_igiOrderMode = 0;
    g_igiActionMode = 0;
    igidisp_flag_343d91 = 0;
    g_igiBuildHighlightPending = 0;
    g_igiSelectedUnit = 0;
    g_igiSelectedBuilding = 0;
    g_igiCapturedZone = 0;
    g_igiViewTeamByte = (unsigned char)g_viewTeam;
    igi_346a40 = 0;
    provisional_Buildid_064040(g_igiSelectedBuildingId);

    UnitList_Init(&g_igiSelectedUnits);
    for (unsigned char groupIndex = 0; groupIndex < 10; ++groupIndex) {
        UnitList_Init(&g_igiUnitGroups[groupIndex]);
    }

    igi_347050 = -1;
    igi_347054 = -1;
    igi_347058 = -1;
    igi_34705c = -1;
    igi_347064 = 0;
    g_igiMapDragMode = 0;
    g_igiListDragMode = 0;
    igi_347070 = 0;
    igi_347074 = 0;
    igi_347078 = 0;
    igi_34707c = 0;
    g_igiDisplayedFunds = g_teamData[g_viewTeam].funds;
    g_igiScrollSpeed = 0;
    g_igiSelectedBuildingIndex = 0;
    g_igiActiveBuildTab = 0;
    igi_34715c = 0;
    igi_347160 = 0;
    igi_347164 = -1;

    for (unsigned char slotIndex = 0; slotIndex < 7; ++slotIndex) {
        g_igiAllianceSlots[slotIndex].active = 0;
    }

    unsigned char slot = 0;
    unsigned char team = 0;
    g_igiAllianceSelectedRow = -1;
    while (slot < 7 && team < 8) {
        if (g_viewTeam != team && g_teamData[team].type != 0) {
            g_reportFile = DR_STR(retail_source_path_001c975c, "D:\\Dev\\Projects\\DarkReign\\Igiinit.c");
            g_reportLine = 181;
            Game_Report(16, DR_STR(g_igiTeamPosFormat, "team %d in pos %d"), team, slot);
            g_igiAllianceSlots[slot].active = 1;
            g_igiAllianceSlots[slot].team = team;
            Igi_SetAllianceSlotState(slot, 1);
            if (g_igiAllianceSelectedRow == -1) {
                g_igiAllianceSelectedRow = slot;
            }
            ++slot;
        }
        ++team;
    }

    g_igiOrdersTab = g_tacticsEnableAdvanced;
    g_igiSelectedWaypoint = 0;
    igi_3472a0 = 5;
    g_igiTrailMode = 2;
    g_igiGlobalTrailSeqNum = 1;
    g_igiSelectedTrailIndex = -1;
    provisional_Trail_056520(g_igiPendingTrail);

    g_igiSelectedTrail = 0;
    igi_347291 = 0;
    g_igiTrailsTab = g_tacticsEnableAdvanced;
    g_igiTrailCreateFlag = 0;
    igi_3475ff = 0;
    g_igiDialogPrimaryText = 0;
    g_igiDialogSecondaryText = 0;
    g_igiDialogConfirmCallback = 0;
    g_igiTrailModeChoices = 2;
    igi_347292 = 1;

    igidisp_debugFlags_347914.showDebug0 = 0;
    igidisp_debugFlags_347914.showDebug1 = 0;
    igidisp_debugFlags_347914.showDebug2 = 0;
    igidisp_debugFlags_347914.showDebug3 = 0;
    igidisp_debugFlags_347914.showDebug4 = 0;
    igidisp_debugFlags_347914.showDebug6 = 0;
    igidisp_debugFlags_347914.showDebug5 = 0;
    igidisp_debugFlags_347914.showDebug8 = 0;
    igidisp_debugFlags_347914.showDebug7 = 0;

    igi_347918 = 0;
    igi_34791c = 0;
    igi_347920 = 0;
    igi_347924 = 0;
    igi_347928 = 0;
    igi_34792c = 0;
    igi_347930 = 0;

    for (int viewIndex = 0; viewIndex < 9; ++viewIndex) {
        g_igiSavedViewPositions[viewIndex].x = -1;
        g_igiSavedViewPositions[viewIndex].y = -1;
    }

    g_igiInitialViewPos.x = g_mapViewX;
    g_igiInitialViewPos.y = g_mapViewY;
}
