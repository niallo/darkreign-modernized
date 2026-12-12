// GOG 2.1.0.46 DKREIGN.EXE RVA 0x610f0 (185 B), formerly provisional_sub_610f0.
// Source file clue: D:\Dev\Projects\DarkReign\Tfovl.c (line 587).
// Semantic names are reconstructed, not recovered original identifiers.
#include "tfparse.h"
#include "retail_strings.h"

extern "C" {
TextReader *__fastcall Tfparse_OpenReader(const char *path, int fromPack);
void __fastcall Tfparse_DestroyReader(TextReader *reader);
int __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int maxLen);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *fmt, ...);
int __fastcall Tfovl_ParseEffectType(TextReader *reader, int haveToken);
int __fastcall Tfovl_ParseTerrainOffense(TextReader *reader, int haveToken);
__declspec(dllimport) int __cdecl _stricmp(const char *, const char *);

extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;

extern const char g_tfovlDefineEffectTypeToken[];
extern const char g_tfovlSetTerrainOffenseToken[];
extern const char g_tfovlSourceFile[];
extern const char g_tfovlUnknownStringFormat[];
}

extern "C" int __fastcall Tfovl_LoadFile(const char *path, int fromPack) {
    char token[64];
    TextReader *reader = Tfparse_OpenReader(path, fromPack);
    if (!reader) {
        return 0;
    }

    while (Tfparse_ReadToken(reader, token, sizeof(token))) {
        if (_stricmp(token, DR_STR(g_tfovlDefineEffectTypeToken, "DefineEffectType")) == 0) {
            Tfovl_ParseEffectType(reader, 1);
        } else if (_stricmp(token, DR_STR(g_tfovlSetTerrainOffenseToken, "SetTerrainOffense")) == 0) {
            Tfovl_ParseTerrainOffense(reader, 1);
        } else {
            g_tfparseErrorFile = DR_STR(g_tfovlSourceFile, "D:\\Dev\\Projects\\DarkReign\\Tfovl.c");
            g_tfparseErrorLine = 587;
            Tfparse_ReportError(reader, DR_STR(g_tfovlUnknownStringFormat, "Unknown string [%s]"), token);
        }
    }

    Tfparse_DestroyReader(reader);
    return 1;
}
