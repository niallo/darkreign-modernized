// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0xa77b0..0xa79a7 (503 bytes).
// Provisional symbol: provisional_sub_a77b0
// Reconstructed Tfscen.c routine: Tfscen_LoadTeamFsms (lines 265..290, inlining
// Tfscen_LoadTeamFsmFile from lines 214..230).

#include <string.h>
#include "game_error.h"
#include "retail_strings.h"
#include "team_data.h"
#include "tfparse.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
TextReader *__fastcall Tfparse_OpenReader(const char *path, int fromPack);
void __fastcall Tfparse_DestroyReader(TextReader *reader);
unsigned __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int capacity);
int __fastcall Ai_ResolveAipPath(char *outPath, const char *fileName);
int __fastcall provisional_Tfendcnd_c_routine_at_0x9c750(TextReader *reader, int selector, int team);

// Unbound Ai.c callees (recorded in missing_bindings):
// 0x08b820: returns active FSM slot index (0..2) for team from table at 0x30cae0 (+0x0c)
int __fastcall Ai_GetTeamFsmSlot(int team);
// 0x08b830: returns active FSM filename pointer for team from table at 0x30cae0
const char *__fastcall Ai_GetTeamFsmName(int team);

// Bound Tfscen.c current-team context global at 0x317a88
extern int g_tfscenCurrentTeam;

// Retail .data source path copies (unprefixed bindings exist in config/bindings.json;
// extern "C" underscore-prefixed aliases recorded in missing_bindings):
extern const char retail_source_path_001f69f4[]; // "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char retail_source_path_001f6a28[]; // "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char retail_source_path_001f6a7c[]; // "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char retail_source_path_001f6adc[]; // "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char retail_source_path_001f6b10[]; // "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char retail_source_path_001f6b34[]; // "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"

// Unbound retail .data strings (recorded in missing_bindings):
extern const char g_tfscenDefaultFsmTemplate[13];     // 0x1f6abc: "Def_nn_x.FSM"
extern const char g_tfscenTeamTypeGeZeroCond[];       // 0x1f6acc: "team_type >= 0"
extern const char g_tfscenTeamTypeLe99Cond[];         // 0x1f6b00: "team_type <= 99"
extern const char g_tfscenOpenFsmErrorFmt[];          // 0x1f6a18: "fsm file [%s]"
extern const char g_tfscenNotAiCondTreeReadFmt[];     // 0x1f6a4c: "Not an aicondtree fsm [%s]"
extern const char g_tfscenDefineAiCondTreeKeyword[17];// 0x1f6a68: "DefineAICondTree"
extern const char g_tfscenNotAiCondTreeKeywordFmt[];  // 0x1f6aa0: "Not an aicondtree fsm [%s]"
extern const char g_tfscenFsmNotFoundFmt[];           // 0x1f6b58: "FSM not found for ai team #%d fsm '%s'"
}

static inline void __fastcall Tfscen_LoadTeamFsmFile(int team, const char *fsmPath) {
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

extern "C" void __fastcall Tfscen_LoadTeamFsms(void) {
    int team;
    char defaultFsmName[13];
    char fsmPath[260];

    memcpy(defaultFsmName, DR_STR(g_tfscenDefaultFsmTemplate, "Def_nn_x.FSM"), 13);

    for (team = 0; team < 9; ++team) {
        const char *fsmName = Ai_GetTeamFsmName(team);
        if (!fsmName) {
            if (g_teamData[team].type == 2 || g_teamData[team].type == 1) {
                int team_type = g_teamData[team].side;
                if (team_type >= 6 || team_type < 0) {
                    team_type = 0;
                }
                if (!(team_type >= 0)) {
                    DR_ASSERT_AT(265, retail_source_path_001f6adc, g_tfscenTeamTypeGeZeroCond, "team_type >= 0");
                }
                if (!(team_type <= 99)) {
                    DR_ASSERT_AT(266, retail_source_path_001f6b10, g_tfscenTeamTypeLe99Cond, "team_type <= 99");
                }
                defaultFsmName[4] = (char)(team_type / 10 + '0');
                defaultFsmName[5] = (char)(team_type % 10 + '0');
                defaultFsmName[7] = (char)(Ai_GetTeamFsmSlot(team) + '0');
                fsmName = defaultFsmName;
            }
        }
        if (fsmName) {
            if (Ai_ResolveAipPath(fsmPath, fsmName)) {
                Tfscen_LoadTeamFsmFile(team, fsmPath);
            } else {
                g_errorFile = DR_STR(retail_source_path_001f6b34, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
                g_errorLine = 290;
                Game_Error(4, DR_STR(g_tfscenFsmNotFoundFmt, "FSM not found for ai team #%d fsm '%s'"), team, fsmName);
            }
        }
    }
}
