#include "game_report.h"
#include "linklist.h"
#include "retail_strings.h"

// Proposed semantic name for provisional_sub_8b020, GOG 2.1.0.46 DKREIGN.EXE.
// The caller supplies an AI context in ECX; this body never reads it.
struct AiContext;
struct Aip;
extern "C" {
extern int g_aiAipInitialized;
extern LinkList g_aiLoadedAips;
extern char g_scenarioDirectory[], g_aiDirectory[];
extern const char g_aiAipInitializedCondition[];
extern const char g_aiAipAssertFile[], g_aiAipLoadingFile[];
extern const char g_aiAipLoadedFile[], g_aiAipFailedFile[];
extern const char g_aiAipLoadingMessage[], g_aiAipLoadedMessage[], g_aiAipFailedMessage[];
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
__declspec(dllimport) int __cdecl _access(const char *, int);
// Semantic alias proposed for the admitted Aip.c parser at RVA 0x12610.
Aip *__fastcall provisional_sub_12610(const char *path);
}

static inline int Ai_FindAipPath(char *path, const char *name)
{
    Path_JoinParts(path, g_scenarioDirectory, 0, 0, name, 0);
    if (_access(path, 0) != -1)
        return 1;
    Path_JoinParts(path, g_aiDirectory, 0, 0, name, 0);
    if (_access(path, 0) != -1)
        return 1;
    path[0] = 0;
    return 0;
}

extern "C" Aip *__fastcall Ai_LoadAip(AiContext *context, const char *name)
{
    char path[260];
    if (!g_aiAipInitialized)
        DR_ASSERT_AT(2408, g_aiAipAssertFile, g_aiAipInitializedCondition, "aip_initialised");
    Aip *aip = 0;
    if (Ai_FindAipPath(path, name)) {
        g_reportFile = DR_STR(g_aiAipLoadingFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2416;
        Game_Report(256, DR_STR(g_aiAipLoadingMessage, "Loading AIP '%s'\n"), path);
        aip = provisional_sub_12610(path);
        if (aip) {
            List_Prepend(&g_aiLoadedAips, aip);
            g_reportFile = DR_STR(g_aiAipLoadedFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
            g_reportLine = 2422;
            Game_Report(256, DR_STR(g_aiAipLoadedMessage, "  Loaded OK"));
        }
    }
    if (!aip) {
        g_reportFile = DR_STR(g_aiAipFailedFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2427;
        Game_Report(1, DR_STR(g_aiAipFailedMessage, "Could not find / could not load AIP '%s'"), name);
    }
    return aip;
}
