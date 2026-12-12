// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x8b1f0, 0x8b311) (289 bytes), source unit Ai.c.
// Queue symbol provenance: @provisional_sub_8b1f0@0 (lane label Ai_TeamUpdateHelper).
// Semantic name AI_AIPClose is established by the Game_Report format strings at
// RVAs 0x1ed188 ("AIPClose BEGINS\n"), 0x1ed1bc ("AI_AIPClose called without matching Init\n"),
// and 0x1ed2a8 ("AIPClose ENDS\n"), along with the Ai.c source paths at lines 2470..2494.

#include "game_report.h"
#include "linklist.h"
#include "retail_strings.h"

struct Aip;

extern "C" {

extern int g_aiAipInitialized;    // RVA 0x1eb7f8
extern LinkList g_aiLoadedAips;   // RVA 0x318ab0 (.count at 0x318ab8)

// Externally bound retail .data strings for Ai.c Game_Report and Game_Assert sites.
extern const char g_aiAipCloseFileBegins[];     // RVA 0x1ed168
extern const char g_aiAipCloseFmtBegins[];      // RVA 0x1ed188
extern const char g_aiAipCloseFileNoInit[];     // RVA 0x1ed19c
extern const char g_aiAipCloseFmtNoInit[];      // RVA 0x1ed1bc
extern const char g_aiAipCloseCondAip[];        // RVA 0x1ed1e8
extern const char g_aiAipCloseFileAssertAip[];  // RVA 0x1ed1ec
extern const char g_aiAipCloseFileDeleting[];   // RVA 0x1ed20c
extern const char g_aiAipCloseFmtDeleting[];    // RVA 0x1ed22c
extern const char g_aiAipCloseFileFreeList[];   // RVA 0x1ed244
extern const char g_aiAipCloseFmtFreeList[];    // RVA 0x1ed264
extern const char g_aiAipCloseFileEnds[];       // RVA 0x1ed288
extern const char g_aiAipCloseFmtEnds[];        // RVA 0x1ed2a8

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
// Semantic alias proposed for the admitted Aip.c destructor at RVA 0x12a80
// (currently claimed as @provisional_sub_12a80@4 in src/aip.cpp).
void __fastcall provisional_sub_12a80(Aip *aip);

void __fastcall AI_AIPClose(void)
{
    g_reportFile = DR_STR(g_aiAipCloseFileBegins, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 2470;
    Game_Report(0x100, DR_STR(g_aiAipCloseFmtBegins, "AIPClose BEGINS\n"));

    if (!g_aiAipInitialized) {
        g_reportFile = DR_STR(g_aiAipCloseFileNoInit, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2474;
        Game_Report(1, DR_STR(g_aiAipCloseFmtNoInit, "AI_AIPClose called without matching Init\n"));
    } else {
        for (int index = 0; index < g_aiLoadedAips.count; index++) {
            Aip *aip = (Aip *)List_At(&g_aiLoadedAips, index);
            if (!aip) {
                DR_ASSERT_FILE_AT(2481,
                                  g_aiAipCloseFileAssertAip,
                                  "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                                  g_aiAipCloseCondAip,
                                  "aip");
            }
            g_reportFile = DR_STR(g_aiAipCloseFileDeleting, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
            g_reportLine = 2482;
            Game_Report(0x100, DR_STR(g_aiAipCloseFmtDeleting, "   deleting aip #%08x\n"), aip);
            provisional_sub_12a80(aip);
        }
    }

    g_aiAipInitialized = 0;

    g_reportFile = DR_STR(g_aiAipCloseFileFreeList, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 2491;
    Game_Report(0x100, DR_STR(g_aiAipCloseFmtFreeList, "freeing list of pointers to aip's\n"));

    List_Clear(&g_aiLoadedAips);

    g_reportFile = DR_STR(g_aiAipCloseFileEnds, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 2494;
    Game_Report(0x100, DR_STR(g_aiAipCloseFmtEnds, "AIPClose ENDS\n"));
}

} // extern "C"
