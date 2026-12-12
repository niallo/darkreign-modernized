// Retail RVA 0x89df0 [0x89df0, 0x89e31) (65 B)
// Source unit: D:\Dev\Projects\DarkReign\Ai.c
// Semantic symbol: @AI_SpecialForcesInit@0 (replaces legacy @provisional_sub_89df0@0)

#include "game_report.h"
#include "linklist.h"
#include "retail_strings.h"

extern "C" {

extern int g_aiSpecialForcesActive;               // RVA 0x1eb7ec
LinkList g_aiSpecialForces = {};                // RVA 0x318a90
extern const char retail_source_path_001ec8c0[];  // RVA 0x1ec8c0: "D:\\Dev\\Projects\\DarkReign\\Ai.c"
extern const char g_aiSpecialForcesInitTwiceMsg[]; // RVA 0x1ec8e0: "AI_SpecialForcesInit called twice without matching Close\n"

void __fastcall AI_SpecialForcesInit()
{
    if (g_aiSpecialForcesActive) {
        g_reportFile = DR_STR(retail_source_path_001ec8c0, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 1435;
        Game_Report(1, DR_STR(g_aiSpecialForcesInitTwiceMsg, "AI_SpecialForcesInit called twice without matching Close\n"));
    }
    List_Init(&g_aiSpecialForces);
    g_aiSpecialForcesActive = 1;
}

}
