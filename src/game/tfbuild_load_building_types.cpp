// GOG 2.1.0.46 DKREIGN.EXE (decoded sha256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Source unit: D:\Dev\Projects\DarkReign\Tfbuild.c
// Target span: [0x3a1a0, 0x3a264) (196 bytes)
// Legacy binding at RVA 0x3a1a0: @provisional_sub_3a1a0@8 -> proposed semantic name @Tfbuild_LoadBuildingTypes@8

#include "retail_strings.h"

struct TextReader;

extern "C" {
TextReader *__fastcall Tfparse_OpenReader(const char *path, int fromPack);
void __fastcall Tfparse_DestroyReader(TextReader *reader);
int __fastcall Tfparse_ExpectToken(TextReader *reader, const char *expected, char *outToken);
unsigned __fastcall Tfbuild_DefineBuildingType(TextReader *reader, int keywordRead);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *fmt, ...);
void __fastcall Mp_ResolveDefinitionNames(void);
void __cdecl Game_Report(int level, const char *fmt, ...);

extern int g_gridBuildingTypeCount;
extern const char *g_reportFile;
extern int g_reportLine;
extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;

extern const char g_tfbuildSourcePathMaxTypes[];
extern const char g_tfbuildMaxTypesReachedMsg[];
extern const char g_tfbuildDefineBuildingTypeToken[];
extern const char g_tfbuildSourcePathParseError[];
extern const char g_tfbuildDefineBuildingTypeFailedMsg[];
}

extern "C" int __fastcall Tfbuild_LoadBuildingTypes(const char *path, int fromPack) {
    char token[64];
    TextReader *reader = Tfparse_OpenReader(path, fromPack);
    int done;
    if (!reader) {
        return 0;
    }

    done = 0;
    do {
        if (g_gridBuildingTypeCount == 200) {
            g_reportFile = DR_STR(g_tfbuildSourcePathMaxTypes, "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c");
            g_reportLine = 1800;
            Game_Report(4, DR_STR(g_tfbuildMaxTypesReachedMsg, "Max of [%d] building types reached"), 200);
            done = 1;
        } else if (!Tfparse_ExpectToken(
                       reader,
                       DR_STR(g_tfbuildDefineBuildingTypeToken, "DefineBuildingType"),
                       token)) {
            done = 1;
        } else if (!Tfbuild_DefineBuildingType(reader, 1)) {
            g_tfparseErrorFile = DR_STR(g_tfbuildSourcePathParseError, "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c");
            g_tfparseErrorLine = 1812;
            Tfparse_ReportError(
                reader,
                DR_STR(g_tfbuildDefineBuildingTypeFailedMsg, "Failed on parsing of DefineBuildingType()"));
        }
    } while (!done);

    Tfparse_DestroyReader(reader);
    Mp_ResolveDefinitionNames();
    return 1;
}
