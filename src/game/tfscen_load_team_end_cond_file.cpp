// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0xa7ad0..0xa7ba3 (211 bytes).
// Provisional symbol: provisional_sub_a7ad0
// Reconstructed Tfscen.c routine: Tfscen_LoadTeamEndCondFile (lines 385..401).

#include <string.h>
#include "game_error.h"
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
TextReader *__fastcall Tfparse_OpenReader(const char *path, int fromPack);
void __fastcall Tfparse_DestroyReader(TextReader *reader);
unsigned __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int capacity);
int __fastcall provisional_Tfendcnd_c_routine_at_0x9c750(TextReader *reader, int selector, int team);

extern int g_tfscenCurrentTeam;                           // 0x317a88 (_g_tfscenCurrentTeam)
extern const char g_tfscenEndCondOpenFile[];              // 0x1f6c20: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenEndCondOpenFmt[];               // 0x1f6c44: "endcond file [%s]"
extern const char g_tfscenEndCondReadFile[];              // 0x1f6c58: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenEndCondReadFmt[];               // 0x1f6c7c: "Not an aicondtree fsm [%s]"
extern const char g_tfscenDefineEndCondTreeKeyword[18];   // 0x1f6c98: "DefineEndCondTree"
extern const char g_tfscenEndCondKeywordFile[];           // 0x1f6cac: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenEndCondKeywordFmt[];            // 0x1f6cd0: "Not an aicondtree fsm [%s]"
}

extern "C" void __fastcall Tfscen_LoadTeamEndCondFile(int team, const char *endcondPath) {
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
