// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x4340, 0x440b) (203 bytes).
// Textfile.c parser for the SetCost(cost, buildTime) directive, situated
// between Textfile_ParseImageSortHeight (0x4190) and
// Textfile_ParseRequirements (0x4420).
// Queue placeholder: @tfmap_helper_04@16.
// Caller at RVA 0x3b114 (Tfbuild_DefineBuildingType) passes reader in ECX,
// keywordRead = 1 in EDX, &building->cost (+0x148), and &building->buildTime
// (+0x14c) on the stack.

#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *value);

extern const char g_textCostKey[];
extern const char g_textCostError[];
extern const char g_textCostValueExpected[];
extern const char g_textCostBuildTimeExpected[];
}

extern "C" unsigned __fastcall Textfile_ParseCost(
    TextReader *reader, int keywordRead, int *cost, int *buildTime) {
    char token[64];

    if (!keywordRead && !Tfparse_ExpectToken(reader, DR_STR(g_textCostKey, "SetCost"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_textCostError, "SetCost"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, cost)) {
        Tfparse_ReportExpected(reader, DR_STR(g_textCostValueExpected, ""), token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, buildTime)) {
        Tfparse_ReportExpected(reader, DR_STR(g_textCostBuildTimeExpected, ""), token);
        return 0;
    }
    *buildTime = (*buildTime > 1) ? *buildTime : 1;
    return Tfparse_ExpectCloseParen(reader) != 0;
}
