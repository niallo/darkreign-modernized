#include "dr_types.h"
// Clean-room recovery batch DRAIN-b3fc0e1a-batch07 (GOG 2.1.0.46 DKREIGN.EXE)
// Target profile: vc42-squad

#include "building_full.h"
#include "game_report.h"
#include "igizone.h"
#include "retail_strings.h"
#include "team_data_trails.h"
#include "unit.h"

struct AiTeamFsm {
    void *slots[3];
    int state;
};

extern "C" {

// External data (bound in config/bindings.json or proposed)
extern int g_aiInitialized;                              // 0x1eb7e4
extern int g_aiFsmInitialized;                           // 0x1eb7fc
extern AiTeamFsm g_aiTeamFsms[9];                        // 0x30cae0
extern unsigned g_gameTick;                              // 0x3275bc
extern char *g_ordersSyncFormatCursor;                   // 0x3182c8

// Retail string symbols
extern const char retail_source_path_001ec49c[];         // 0x1ec49c: "D:\\Dev\\Projects\\DarkReign\\Ai.c"
extern const char g_aiBuildingRemoveUnderConstructionFmt[]; // 0x1ec4bc: "AI_BuildingRemoveUnderConstruction Team %d Building %d\n"
extern const char retail_source_path_001ed5b0[];         // 0x1ed5b0: "D:\\Dev\\Projects\\DarkReign\\Ai.c"
extern const char g_aiFsmInitAssertCond[];               // 0x1ed5a0: "fsm_initialised"
extern const char g_igiPopupSetPendingRangeCond[];       // 0x1f8a4c: "zd>=0 && zd<ZD_MAXIMUM"
extern const char g_igiPopupSetPendingRangeFile[];       // 0x1f8a64: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiPopupSetPendingCond[];            // 0x1f8a88: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern const char g_igiPopupSetPendingFile[];            // 0x1f8ab0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"

// External callees
void __fastcall Aibuild_CompletePendingUnit(int team, unsigned short prereqId); // 0x4a4f0
void __fastcall Game_FreeSlot(void **slot);                                     // 0x262e0
void __fastcall Game_Assert(int line, const char *file, const char *cond);      // 0x28740
void __fastcall Unit_StopMotion(SquadMember *unit);                             // 0x42430

// 0x898b0 (107 B) @AI_BuildingRemoveUnderConstruction@4

// 0xa1e40 (99 B) @UnitAct_SetMoveToTileOrder@12 (provisional: provisional_sub_a1e40)
void __fastcall UnitAct_SetMoveToTileOrder(SquadMember *unit, unsigned moveRequest, int globalTrailIndex) {
    unit->moveRequest = moveRequest;
    unit->order = 9;
    unit->destinationY = 0;
    TrailList *trailList = &g_teamData[unit->teamIndex].globalTrails[globalTrailIndex];
    *reinterpret_cast<TrailList **>(&unit->field6c) = trailList;
    unit->trailWaypoint = provisional_sub_56630(trailList, 0, 0, 0, 0);
    *(unsigned char *)&unit->destinationX = 1;
    Unit_StopMotion(unit);
    unit->orderTick = g_gameTick;
}

// 0xa7400 (105 B) @Orders_FormatSyncInt@4 (provisional: provisional_sub_a7400)
char * __fastcall Orders_FormatSyncInt(int value) {
    *g_ordersSyncFormatCursor-- = '\0';
    int absVal = value;
    if (value < 0) {
        absVal = -value;
    }
    do {
        *g_ordersSyncFormatCursor-- = (char)((absVal % 10) + '0');
        absVal /= 10;
    } while (absVal != 0);
    if (value < 0) {
        *g_ordersSyncFormatCursor-- = '-';
    }
    return g_ordersSyncFormatCursor + 1;
}

// 0xacd80 (95 B) @IgiPopup_SetPending@8
void __fastcall IgiPopup_SetPending(int zd, int pendingValue) {
    if (zd < 0 || zd >= 98) {
        DR_ASSERT_AT(999, g_igiPopupSetPendingRangeFile, g_igiPopupSetPendingRangeCond, "zd>=0 && zd<ZD_MAXIMUM");
    }
    if (zones[zd].type != 3) {
        DR_ASSERT_AT(1000, g_igiPopupSetPendingFile, g_igiPopupSetPendingCond, "igi_nfo.zone.data[zd].type == ZT_POPUP");
    }
    zones[zd].popupValue = pendingValue;
}

// 0xb2790 (101 B) @_dr_dup_IgiZone_RefreshSlider@4
void __fastcall _dr_dup_IgiZone_RefreshSlider(int zd) {
    Zone *z = &zones[zd];
    unsigned short trackWidth = z->slider.trackWidth;
    if (trackWidth != 0) {
        z->slider.value = (unsigned short)(((int)z->slider.maxValue * (int)z->slider.thumbPos) / (int)trackWidth);
    } else {
        z->slider.value = 0;
    }
    if (z->slider.callback != 0) {
        z->slider.callback(z->slider.value);
    }
}

// 0xbdb20 (101 B) @_dr_dup_IgiEvnt_InitButton@28
void __fastcall _dr_dup_IgiEvnt_InitButton(int zd, unsigned long argument,
    unsigned short x, unsigned short y, unsigned short width, unsigned short height,
    unsigned short value) {
    IgiZone_Init(zd, 0, x, y, (unsigned short)(x + width - 1), (unsigned short)(y + height - 1), value, argument);
    zones[zd].button.state = 0;
    zones[zd].button.selector = 3;
    zones[zd].button.active = 1;
}

} // extern "C"
