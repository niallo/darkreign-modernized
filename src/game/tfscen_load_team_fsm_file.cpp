// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0xa76d0..0xa77a6 (214 bytes).
// Provisional symbol: provisional_sub_a76d0
// Reconstructed Tfscen.c routine: Tfscen_LoadTeamFsmFile (lines 214..230).

#include <string.h>
#include "game_error.h"
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
TextReader *__fastcall Tfparse_OpenReader(const char *path, int fromPack);
void __fastcall Tfparse_DestroyReader(TextReader *reader);
unsigned __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int capacity);
int __fastcall provisional_Tfendcnd_c_routine_at_0x9c750(TextReader *reader, int selector, int team);

// Bound Tfscen.c current-team context global at 0x317a88
extern int g_tfscenCurrentTeam;

// Bound retail .data strings
extern const char retail_source_path_001f69f4[]; // 0x1f69f4: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenOpenFsmErrorFmt[];     // 0x1f6a18: "fsm file [%s]"
extern const char retail_source_path_001f6a28[]; // 0x1f6a28: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenNotAiCondTreeReadFmt[]; // 0x1f6a4c: "Not an aicondtree fsm [%s]"
extern const char g_tfscenDefineAiCondTreeKeyword[17]; // 0x1f6a68: "DefineAICondTree"
extern const char retail_source_path_001f6a7c[]; // 0x1f6a7c: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenNotAiCondTreeKeywordFmt[]; // 0x1f6aa0: "Not an aicondtree fsm [%s]"
}

extern "C" void __fastcall Tfscen_LoadTeamFsmFile(int team, const char *fsmPath) {
    char token[64];
    TextReader *reader = Tfparse_OpenReader(fsmPath, 0);
    if (!reader) {
        g_errorFile = DR_STR(retail_source_path_001f69f4, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_errorLine = 214;
        Game_Error(0, DR_STR(g_tfscenOpenFsmErrorFmt, "fsm file [%s]"), fsmPath);
    }
    g_tfscenCurrentTeam = team;
    if (!Tfparse_ReadToken(reader, token, 64)) {
        g_errorFile = DR_STR(retail_source_path_001f6a28, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_errorLine = 222;
        Game_Error(4, DR_STR(g_tfscenNotAiCondTreeReadFmt, "Not an aicondtree fsm [%s]"), fsmPath);
    }
    if (memcmp(token, DR_STR(g_tfscenDefineAiCondTreeKeyword, "DefineAICondTree"), 17) == 0) {
        provisional_Tfendcnd_c_routine_at_0x9c750(reader, 1, team);
    } else {
        g_errorFile = DR_STR(retail_source_path_001f6a7c, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_errorLine = 230;
        Game_Error(4, DR_STR(g_tfscenNotAiCondTreeKeywordFmt, "Not an aicondtree fsm [%s]"), fsmPath);
    }
    Tfparse_DestroyReader(reader);
}
