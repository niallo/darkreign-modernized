// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x8b160, 0x8b1eb) (139 bytes)
// Source unit: D:\Dev\Projects\DarkReign\Ai.c (Game_Report lines 2452, 2454)
// Legacy queue/binding symbol: @provisional_sub_8b160@8
// Proposed semantic symbol: @Ai_SwitchAip@8
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller evidence:
// - 0x7fcf5 calls 0x8b160 with ECX = team index, EDX = aip descriptor,
//   0 stack args, void return.

#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"

extern "C" {
extern void **creditTeams;                              // RVA 0x1eb7e8
extern const char retail_source_path_001ed100[];        // RVA 0x1ed100: "D:\\Dev\\Projects\\DarkReign\\Ai.c"
extern const char g_aiSwitchStartFmt[];                 // RVA 0x1ed120: "AIPSwitch %d to %0x\n"
extern const char retail_source_path_001ed138[];        // RVA 0x1ed138: "D:\\Dev\\Projects\\DarkReign\\Ai.c"
extern const char g_aiSwitchOverFmt[];                  // RVA 0x1ed158: "AIPSwitch over\n"

int __fastcall NetSession_IsActive(void);               // RVA 0x18d400
void __fastcall AiTeam_SetProfile(void *teamAi, void *aip); // RVA 0x77cd0
}

enum {
    TEAM_CONTROL_REMOTE = 1,
    TEAM_CONTROL_AI     = 2
};

extern "C" void __fastcall Ai_SwitchAip(int team, void *aip) {
    int controlType = g_teamData[team].type;
    if (controlType == TEAM_CONTROL_AI ||
        (controlType == TEAM_CONTROL_REMOTE && NetSession_IsActive())) {
        g_reportFile = DR_STR(retail_source_path_001ed100, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2452;
        Game_Report(0x100, DR_STR(g_aiSwitchStartFmt, "AIPSwitch %d to %0x\n"), team, aip);
        AiTeam_SetProfile(creditTeams[team], aip);
        g_reportFile = DR_STR(retail_source_path_001ed138, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2454;
        Game_Report(0x100, DR_STR(g_aiSwitchOverFmt, "AIPSwitch over\n"));
    }
}
