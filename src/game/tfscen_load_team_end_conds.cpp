// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0xa7bb0..0xa7d55 (421 bytes).
// Provisional symbol: provisional_sub_a7bb0
// Reconstructed Tfscen.c routine: Tfscen_LoadTeamEndConds (line 435, inlining
// path resolution via Path_JoinParts + _access and Tfscen_LoadTeamEndCondFile
// from lines 385..401).

#include "win32_shims/io.h"
#include <string.h>
#include "game_error.h"
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
void __fastcall Path_JoinParts(char *destination, const char *root, const char *first,
                               const char *second, const char *name, const char *extension);
TextReader *__fastcall Tfparse_OpenReader(const char *path, int fromPack);
void __fastcall Tfparse_DestroyReader(TextReader *reader);
unsigned __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int capacity);
int __fastcall provisional_Tfendcnd_c_routine_at_0x9c750(TextReader *reader, int selector, int team);

// Bound retail .data globals:
extern const char *endcond_paths[9]; // 0x317a90 (_endcond_paths)
extern int g_tfscenCurrentTeam;      // 0x317a88 (_g_tfscenCurrentTeam)
extern char g_scenarioDirectory[];   // 0x34e81c (_g_scenarioDirectory)
extern char g_aiDirectory[];         // 0x34dff4 (_g_aiDirectory)

// Unbound retail .data strings (recorded in missing_bindings):
extern const char g_tfscenEndCondOpenFile[];          // 0x1f6c20: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c" (retail_source_path_001f6c20)
extern const char g_tfscenEndCondOpenFmt[];           // 0x1f6c44: "endcond file [%s]"
extern const char g_tfscenEndCondReadFile[];          // 0x1f6c58: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c" (retail_source_path_001f6c58)
extern const char g_tfscenEndCondReadFmt[];           // 0x1f6c7c: "Not an aicondtree fsm [%s]"
extern const char g_tfscenDefineEndCondTreeKeyword[18]; // 0x1f6c98: "DefineEndCondTree"
extern const char g_tfscenEndCondKeywordFile[];       // 0x1f6cac: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c" (retail_source_path_001f6cac)
extern const char g_tfscenEndCondKeywordFmt[];        // 0x1f6cd0: "Not an aicondtree fsm [%s]"
extern const char g_tfscenEndCondNotFoundFile[];      // 0x1f6cec: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c" (retail_source_path_001f6cec)
extern const char g_tfscenEndCondNotFoundFmt[];       // 0x1f6d10: "Endcondition file not found for ai team #%d '%s'"
}

static inline int __fastcall Tfscen_ResolveEndCondPath(char *outPath, const char *fileName) {
    Path_JoinParts(outPath, g_scenarioDirectory, 0, 0, fileName, 0);
    if (_access(outPath, 0) != -1) {
        return 1;
    }
    Path_JoinParts(outPath, g_aiDirectory, 0, 0, fileName, 0);
    if (_access(outPath, 0) != -1) {
        return 1;
    }
    outPath[0] = '\0';
    return 0;
}

static inline void __fastcall Tfscen_LoadTeamEndCondFile(int team, const char *endcondPath) {
    char token[64];
    TextReader *reader = Tfparse_OpenReader(endcondPath, 0);
    if (!reader) {
        g_errorFile = DR_STR(g_tfscenEndCondOpenFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_errorLine = 385;
        Game_Error(0, DR_STR(g_tfscenEndCondOpenFmt, "endcond file [%s]"), endcondPath);
    }
    g_tfscenCurrentTeam = team;
    if (!Tfparse_ReadToken(reader, token, 64)) {
        g_errorFile = DR_STR(g_tfscenEndCondReadFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_errorLine = 393;
        Game_Error(4, DR_STR(g_tfscenEndCondReadFmt, "Not an aicondtree fsm [%s]"), endcondPath);
    }
    if (memcmp(token, DR_STR(g_tfscenDefineEndCondTreeKeyword, "DefineEndCondTree"), 18) == 0) {
        provisional_Tfendcnd_c_routine_at_0x9c750(reader, 0, team);
    } else {
        g_errorFile = DR_STR(g_tfscenEndCondKeywordFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_errorLine = 401;
        Game_Error(4, DR_STR(g_tfscenEndCondKeywordFmt, "Not an aicondtree fsm [%s]"), endcondPath);
    }
    Tfparse_DestroyReader(reader);
}

extern "C" void __fastcall Tfscen_LoadTeamEndConds(void) {
    int team;
    char endcondPath[260];

    for (team = 0; team < 9; ++team) {
        const char *endcondName = endcond_paths[team];
        if (endcondName) {
            if (Tfscen_ResolveEndCondPath(endcondPath, endcondName)) {
                Tfscen_LoadTeamEndCondFile(team, endcondPath);
            } else {
                g_errorFile = DR_STR(g_tfscenEndCondNotFoundFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
                g_errorLine = 435;
                Game_Error(4, DR_STR(g_tfscenEndCondNotFoundFmt, "Endcondition file not found for ai team #%d '%s'"), team, endcondName);
            }
        }
    }
}
