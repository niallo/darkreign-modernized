// GOG 2.1.0.46 DKREIGN.EXE, RVA 0x80690. Names and helper types provisional.
#include <string.h>
extern "C" {
const char * __fastcall Ai_GetTeamFsmSlotName(int, int);
extern const char *endcond_paths[];
int __fastcall Ai_ResolveAipPath(char *, const char *);
void * __fastcall Tfparse_OpenReader(const char *, int);
int __fastcall Tfparse_ReadToken(void *, char *, int);
void __fastcall Tfparse_DestroyReader(void *);
int __fastcall Tfparse_ExpectOpenParen(void *);
int __fastcall Tfparse_ExpectCloseParen(void *);
int __fastcall Tfparse_ExpectOpenBrace(void *);
int __fastcall Tfparse_ReadIntegerToken(void *, char *, int *);
int __fastcall Tfparse_ReadStringToken(void *, char *, int);
char * __fastcall Game_DuplicateString(const char *);
extern const char *g_reportFile;
extern int g_reportLine;
void __cdecl Game_Report(int, const char *, ...);
char * __fastcall provisional_Endcond_c_routine_at_0x80690(int index, int ai, int *special)
{
    char path[260];
    char token[64];
    int value;
    const char *name;
    *special = 0;
    if (ai) {
        name = Ai_GetTeamFsmSlotName(index, 0);
        if (!name) { *special = 1; return "FSMNone"; }
    } else {
        name = endcond_paths[index];
        if (!name) { *special = 1; return "EndCondNone"; }
    }
    if (!Ai_ResolveAipPath(path, name)) return 0;
    void *file = Tfparse_OpenReader(path, 0);
    if (!file) {
        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Endcond.c";
        g_reportLine = 2656;
        Game_Report(2, "fsm file [%s] not found", path);
        return 0;
    }
    if (!Tfparse_ReadToken(file, token, 64)) { Tfparse_DestroyReader(file); return 0; }
    if (ai) {
        if (!memcmp(token, "DefineAICondTree", 17)) {
            if (!Tfparse_ExpectOpenParen(file)) { Tfparse_DestroyReader(file); return 0; }
            if (!Tfparse_ExpectCloseParen(file)) { Tfparse_DestroyReader(file); return 0; }
        } else { Tfparse_DestroyReader(file); return 0; }
    } else {
        if (!memcmp(token, "DefineEndCondTree", 18)) {
            if (!Tfparse_ExpectOpenParen(file)) { Tfparse_DestroyReader(file); return 0; }
            if (!Tfparse_ReadIntegerToken(file, token, &value)) { Tfparse_DestroyReader(file); return 0; }
            if (!Tfparse_ExpectCloseParen(file)) { Tfparse_DestroyReader(file); return 0; }
        } else { Tfparse_DestroyReader(file); return 0; }
    }
    if (!Tfparse_ExpectOpenBrace(file)) { Tfparse_DestroyReader(file); return 0; }
    if (!Tfparse_ReadToken(file, token, 64)) { Tfparse_DestroyReader(file); return 0; }
    if (memcmp(token, "Description", 12)) { Tfparse_DestroyReader(file); return 0; }
    if (!Tfparse_ExpectOpenParen(file)) { Tfparse_DestroyReader(file); return 0; }
    if (!Tfparse_ReadStringToken(file, token, 64)) { Tfparse_DestroyReader(file); return 0; }
    Tfparse_DestroyReader(file);
    return Game_DuplicateString(token);
}
}
