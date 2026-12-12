// Retail RVA 0x8afd0 [0x8afd0, 0x8b011) (65 B)
// Source unit: D:\Dev\Projects\DarkReign\Ai.c
// Semantic symbol: @AI_AIPInit@0 (replaces legacy @provisional_sub_8afd0@0)

#include "game_report.h"
#include "linklist.h"
#include "retail_strings.h"

extern "C" {

extern int g_aiAipInitialized;                    // RVA 0x1eb7f8
extern LinkList g_aiLoadedAips;                   // RVA 0x318ab0
extern const char retail_source_path_001ecfd4[];  // RVA 0x1ecfd4: "D:\\Dev\\Projects\\DarkReign\\Ai.c"
extern const char g_aiAipInitTwiceMsg[];          // RVA 0x1ecff4: "AI_AIPInit called twice without matching Close\n"

void __fastcall AI_AIPInit()
{
    if (g_aiAipInitialized) {
        g_reportFile = DR_STR(retail_source_path_001ecfd4, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2385;
        Game_Report(1, DR_STR(g_aiAipInitTwiceMsg, "AI_AIPInit called twice without matching Close\n"));
    }
    List_Init(&g_aiLoadedAips);
    g_aiAipInitialized = 1;
}

}
