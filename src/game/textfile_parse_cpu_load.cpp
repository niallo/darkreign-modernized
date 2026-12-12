// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x42b0, 0x433d) (141 bytes).
// Textfile.c parser for the SetCPULoad(int) directive, situated
// between Textfile_ParseDescription (0x4220) and Textfile_ParseCost (0x4340).
// Queue placeholder / legacy binding: @tfmap_helper_03@12.
// Caller at RVA 0x3aa49 (Tfbuild_DefineBuildingType) passes reader in ECX,
// keywordRead = 1 in EDX, and &building->cpuLoad (+0x140) on the stack.
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *value);

extern const char g_textCpuLoadToken[];
extern const char g_textCpuLoadExpectedToken[];
extern const char g_textCpuLoadValueExpected[];
}

extern "C" unsigned __fastcall Textfile_ParseCPULoad(
    TextReader *reader, int keywordRead, int *cpuLoad) {
    char token[64];

    if (!keywordRead &&
        !Tfparse_ExpectToken(
            reader, DR_STR(g_textCpuLoadToken, "SetCPULoad"), token)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_textCpuLoadExpectedToken, "SetCPULoad"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, cpuLoad)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_textCpuLoadValueExpected, ""), token);
        return 0;
    }
    return Tfparse_ExpectCloseParen(reader) != 0;
}
