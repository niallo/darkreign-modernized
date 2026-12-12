// GOG 2.1.0.46 DKREIGN.EXE (decoded sha256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Source unit: D:\Dev\Projects\DarkReign\Tfunit.c
// Target span: [0x90f90, 0x91030) (160 bytes)
// Queue symbol: @provisional_sub_90f90@8 -> semantic name @Tfunit_LoadUnitTypes@8
// Callee 0x91030: claimed as @provisional_sub_91030@4 -> semantic name @provisional_sub_91030@4

#include <string.h>

#include "retail_strings.h"

struct TextReader;

extern "C" {
TextReader *__fastcall Tfparse_OpenReader(const char *path, int fromPack);
void __fastcall Tfparse_DestroyReader(TextReader *reader);
int __fastcall Tfparse_ReadToken(TextReader *reader, char *outToken, int maxLen);
void __fastcall Tfparse_ReportExpected(TextReader *reader, const char *expected, const char *got);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *fmt, ...);
int __fastcall provisional_sub_91030(TextReader *reader);

extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;

extern const char g_tfunitDefineUnitTypeToken[];
extern const char retail_source_path_001efdb0[];
extern const char g_tfunitUnableToParseMsg[];
extern const char g_tfunitExpectedDefineUnitTypeToken[];
}

extern "C" int __fastcall Tfunit_LoadUnitTypes(const char *path, int fromPack) {
    char token[64];
    TextReader *reader = Tfparse_OpenReader(path, fromPack);
    if (!reader) {
        return 0;
    }

    while (Tfparse_ReadToken(reader, token, 64)) {
        if (memcmp(token, DR_STR(g_tfunitDefineUnitTypeToken, "DefineUnitType"), 15) == 0) {
            if (!provisional_sub_91030(reader)) {
                g_tfparseErrorFile = DR_STR(retail_source_path_001efdb0, "D:\\Dev\\Projects\\DarkReign\\Tfunit.c");
                g_tfparseErrorLine = 194;
                Tfparse_ReportError(
                    reader,
                    DR_STR(g_tfunitUnableToParseMsg, "Unable to parse unit type definition"));
            }
        } else {
            Tfparse_ReportExpected(
                reader,
                DR_STR(g_tfunitExpectedDefineUnitTypeToken, "DefineUnitType"),
                token);
        }
    }

    Tfparse_DestroyReader(reader);
    return 1;
}
