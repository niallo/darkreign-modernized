// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x88bc0, 0x88c6a) (170 bytes).
// Queue symbol provenance: @provisional_sub_88bc0@0 (bound semantic alias: @Ai_Close@0).
// Source unit: D:\Dev\Projects\DarkReign\Ai.c (diagnostic reports at lines 408, 429, 436).
// Callers at RVAs 0xee74 and 0xf47f invoke Ai_Close with no arguments and ignore the return value.

#include "game_report.h"
#include "retail_strings.h"

extern "C" {
extern int g_aiInitialized;              // RVA 0x1eb7e4
extern void *creditTeams;   // RVA 0x1eb7e8 (AI team/stratmap root pointer)

extern const char g_aiCloseBeginsFile[];    // RVA 0x1ebbe0 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiCloseBeginsMsg[];     // RVA 0x1ebc00 ("AI::AI_Close Begins")
extern const char g_aiCloseUnmatchedFile[]; // RVA 0x1ebc14 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiCloseUnmatchedMsg[];  // RVA 0x1ebc34 ("AI::AI_Close CALLED WITHOUT MATCHING OPEN !!!")
extern const char g_aiCloseEndsFile[];      // RVA 0x1ebc64 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiCloseEndsMsg[];       // RVA 0x1ebc84 ("AI::AI_Close Ends")

// Semantic alias for claimed @provisional_sub_25750@4 (RVA 0x25750, src/stratmap_free.cpp).
void __fastcall provisional_sub_25750(void *map);

// Unbound thunk at RVA 0x4f1e0 -> claimed @provisional_Aibuild_c_routine_at_0x4b2b0@0
// (RVA 0x4b2b0, src/aibuild_resources.cpp).
void __fastcall Aibuild_FreeResourceLists(void);

// Semantic alias for claimed @provisional_src_ai_match_cpp_routine_at_0x5baa0@0
// (RVA 0x5baa0, src/ai_match.cpp).
void __fastcall provisional_src_ai_match_cpp_routine_at_0x5baa0(void);

// Semantic alias for claimed @provisional_sub_62780@0 (RVA 0x62780, src/tfweapon_storage_free.cpp).
void __fastcall provisional_sub_62780(void);

void __fastcall Ai_Close(void)
{
    g_reportFile = DR_STR(g_aiCloseBeginsFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 408;
    Game_Report(256, DR_STR(g_aiCloseBeginsMsg, "AI::AI_Close Begins"));

    if (g_aiInitialized) {
        g_aiInitialized = 0;
        if (creditTeams) {
            provisional_sub_25750(creditTeams);
            creditTeams = 0;
            Aibuild_FreeResourceLists();
            provisional_src_ai_match_cpp_routine_at_0x5baa0();
        }
    } else {
        g_reportFile = DR_STR(g_aiCloseUnmatchedFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 429;
        Game_Report(2, DR_STR(g_aiCloseUnmatchedMsg, "AI::AI_Close CALLED WITHOUT MATCHING OPEN !!!"));
    }

    provisional_sub_62780();

    g_reportFile = DR_STR(g_aiCloseEndsFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 436;
    Game_Report(256, DR_STR(g_aiCloseEndsMsg, "AI::AI_Close Ends"));
}
}
