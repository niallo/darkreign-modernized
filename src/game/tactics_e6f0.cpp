// GOG 2.1.0.46 DKREIGN.EXE RVA [0xe6f0, 0xee03) (1811 bytes).
// Behavioral reconstruction candidate for provisional_sub_e6f0
// (reported as "InitGameSpecifics()" in Tactics.c).
// No receiver or incoming arguments are consumed; return value is unused by
// the sole observed caller at RVA 0xefe9. Fastcall is provisional.
#include "game_report.h"
#include "graph.h"
#include "graph_blit.h"
#include "graph_fill.h"
#include "team_data.h"

extern "C" {
// Claimed engine routines
void __fastcall Display_CreateTerrainBuffer();
void __fastcall Tactics_InitLoadingBar(int steps, int x, int y, const char *name);
const unsigned char *__fastcall Text_LookUp(const char *key, int reportMissing, const char *fallback);
void __fastcall provisional_sub_55330();
void __fastcall Mouse_ShowCursor();
GraphBitmap *__fastcall Graph_GetDrawBitmap();
void __fastcall BackBuffer_Present();
void __fastcall File_InitRecords();

// Bound external routines
int __fastcall NetSession_IsActive();
void __fastcall Orders_ResetSnapshotState();
int __fastcall Save_GetDeferredLoadMask();
void *__fastcall Save_GetLastPath();
void __fastcall Save_LoadGame(void *handle, int flag);

// Unbound external routines (recorded in missing_bindings)
void __fastcall RegionGrid_LoadFromMapCache();
void __cdecl Debug_Log(const char *format, ...);
void __fastcall Palette_ApplyEffectPalette();
void __fastcall meterrain_helper_08();
void __fastcall Tactics_ReportLoadingProgress(const char *label);
void __fastcall Tactics_FinalizeScenarioEntities();
void __fastcall Tactics_ResetTiming(unsigned char flag);
void __fastcall IgiInit_Open();
void __fastcall Ap_Init();
void __fastcall Team_ResetAlertCounters();
void __fastcall Team_ClearAlertTimers();
void __fastcall Endcond_InitTeamCounts();
void __fastcall Endcond_StartInitialStates();
void __fastcall Endcond_LoadAIPs();
void __fastcall AI_Init();
void __fastcall Ai_EnableTeam(int teamIndex);
void __fastcall Tfscen_LoadScenario(void (__fastcall *progressCallback)(const char *));
void __fastcall NetRound_Init();
void __fastcall NetRound_StopThread();

// Bound globals
extern int g_loadingBarStep;
extern int g_loadingBarSteps;
extern int g_loadingBarX;
extern int g_loadingBarY;
extern int g_loadingBarReady;
GraphBitmap g_loadingBarBitmap = {};
extern int g_gameSpeed;
extern int g_runMode;
extern char g_scenarioBaseName[];
extern unsigned char g_tacticsSpecificsInitialized;
extern unsigned char g_teamLockRelationships;
extern unsigned char g_tacticsPhaseSearchPending;
extern unsigned char g_tacticsHasPhaseUnitType;
extern unsigned char g_tacticsPhaseOnline;
extern int g_tacticsPhaseUnitType;
extern int g_tacticsTeamPermissionError;
extern int accountErrorBase;
extern int accountErrorExpansion;
extern unsigned char g_paletteRgb555[];
extern const char retail_source_path_001c55d4[];
extern const char provisional_loading_progress_format[];

// Unbound globals and string literals (recorded in missing_bindings)
extern int g_tacticsMaxUpdatesPerFrame;
extern int g_tacticsConfiguredSpeed;
extern const char retail_source_path_001c6028[];
extern const char provisional_str_1c604c[];
extern const char retail_source_path_001c606c[];
extern const char provisional_str_1c6090[];
extern const char provisional_str_1c60b4[];
extern const char provisional_str_1c60c0[];
extern const char provisional_str_1c60c4[];
extern const char retail_source_path_001c60c8[];
extern const char provisional_str_1c60ec[];
extern const char provisional_str_1c6104[];
extern const char provisional_str_1c6108[];
extern const char provisional_str_1c610c[];
extern const char provisional_str_1c6110[];
extern const char provisional_str_1c6114[];
extern const char provisional_str_1c6118[];
extern const char provisional_str_1c611c[];
extern const char provisional_str_1c6120[];
extern const char provisional_str_1c6124[];
extern const char retail_source_path_001c6128[];
extern const char provisional_str_1c614c[];
extern const char provisional_str_1c6150[];
extern const char provisional_str_1c6154[];
extern const char retail_source_path_001c6170[];
extern const char provisional_str_1c6194[];
extern const char provisional_str_1c61a8[];
extern const char provisional_str_1c61bc[];
extern const char provisional_str_1c61d0[];
extern const char provisional_str_1c61e4[];
extern const char provisional_str_1c61f8[];
extern const char provisional_str_1c6210[];
}

static inline void stepLoadingBar(const char *label)
{
    g_reportFile = retail_source_path_001c55d4;
    g_reportLine = 264;
    Game_Report(0x1000, provisional_loading_progress_format, label);
    if (g_loadingBarReady) {
        ++g_loadingBarStep;
        Graph_BlitBitmap(
            Graph_GetDrawBitmap(), 0, 0,
            g_loadingBarX, g_loadingBarY,
            &g_loadingBarBitmap,
            0, 0,
            (g_loadingBarBitmap.width * g_loadingBarStep) / g_loadingBarSteps,
            g_loadingBarBitmap.height);
        BackBuffer_Present();
    }
}

extern "C" void __fastcall provisional_sub_e6f0()
{
    g_reportFile = retail_source_path_001c6028;
    g_reportLine = 1322;
    Game_Report(16, provisional_str_1c604c);

    if (g_tacticsSpecificsInitialized == 1) {
        g_reportFile = retail_source_path_001c606c;
        g_reportLine = 1326;
        Game_Report(16, provisional_str_1c6090);
    }

    if (NetSession_IsActive()) {
        g_tacticsConfiguredSpeed = g_gameSpeed;
        NetRound_Init();
    }

    g_tacticsSpecificsInitialized = 1;
    Team_ResetAlertCounters();
    Team_ClearAlertTimers();
    Tactics_InitLoadingBar(29, 71, 418, provisional_str_1c60b4);

    if (!NetSession_IsActive()) {
        g_teamLockRelationships = 0;
    }

    stepLoadingBar(provisional_str_1c60c0);
    File_InitRecords();
    Orders_ResetSnapshotState();
    Display_CreateTerrainBuffer();

    stepLoadingBar(provisional_str_1c60c4);
    g_reportFile = retail_source_path_001c60c8;
    g_reportLine = 1361;
    Game_Report(4, provisional_str_1c60ec, g_scenarioBaseName);
    Tfscen_LoadScenario(Tactics_ReportLoadingProgress);
    RegionGrid_LoadFromMapCache();

    stepLoadingBar(provisional_str_1c6104);
    provisional_sub_55330();

    stepLoadingBar(provisional_str_1c6108);
    Tactics_FinalizeScenarioEntities();

    stepLoadingBar(provisional_str_1c610c);
    Ap_Init();

    stepLoadingBar(provisional_str_1c6110);
    IgiInit_Open();

    stepLoadingBar(provisional_str_1c6114);
    Tactics_ResetTiming(1);
    Endcond_InitTeamCounts();

    stepLoadingBar(provisional_str_1c6118);
    AI_Init();

    int teamIndex = 0;
    for (TeamData *team = g_teamData; team < g_teamData + 9; ++team, ++teamIndex) {
        if (team->type == 2) {
            Ai_EnableTeam(teamIndex);
        }
    }

    Tactics_ReportLoadingProgress(provisional_str_1c611c);
    Endcond_LoadAIPs();
    Tactics_ReportLoadingProgress(provisional_str_1c6120);
    Endcond_StartInitialStates();
    Tactics_ReportLoadingProgress(provisional_str_1c6124);

    if (Save_GetDeferredLoadMask()) {
        Save_LoadGame(Save_GetLastPath(), 1);
        g_runMode = 2;
    }

    meterrain_helper_08();
    Mouse_ShowCursor();

    if (NetSession_IsActive()) {
        g_reportFile = retail_source_path_001c6128;
        g_reportLine = 1427;
        Game_Report(0x1000, provisional_str_1c6154,
                    g_teamLockRelationships ? provisional_str_1c614c : provisional_str_1c6150);
    } else {
        g_reportFile = retail_source_path_001c6170;
        g_reportLine = 1431;
        Game_Report(0x1000, provisional_str_1c6194);
        g_teamLockRelationships = 1;
    }

    if (g_loadingBarReady) {
        Graph_FreeBitmap(&g_loadingBarBitmap);
    }

    Graph_FillBitmap(Graph_GetDrawBitmap(), 0, 0, g_paletteRgb555[0]);
    BackBuffer_Present();
    Palette_ApplyEffectPalette();

    g_tacticsPhaseOnline = 0;
    g_tacticsPhaseSearchPending = 1;
    g_tacticsPhaseUnitType = 0;
    g_tacticsHasPhaseUnitType = 0;
    g_tacticsMaxUpdatesPerFrame = 2;

    if (NetSession_IsActive()) {
        NetRound_StopThread();
    }

    if (g_tacticsTeamPermissionError) {
        Debug_Log(reinterpret_cast<const char *>(
            Text_LookUp(provisional_str_1c61bc, 1, provisional_str_1c61a8)));
    } else if (accountErrorBase) {
        Debug_Log(reinterpret_cast<const char *>(
            Text_LookUp(provisional_str_1c61e4, 1, provisional_str_1c61d0)));
    } else if (accountErrorExpansion) {
        Debug_Log(reinterpret_cast<const char *>(
            Text_LookUp(provisional_str_1c6210, 1, provisional_str_1c61f8)));
    }
}
