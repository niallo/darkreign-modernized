// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x4850, 0x4908) (184 bytes).
// Textfile.c parser for the SetHitpoints(firstValue, secondValue) directive,
// situated between Textfile_ParseRequirements (0x4420) and
// Textfile_ParseVulnerability (0x4930).
// Queue/provisional symbol: @provisional_sub_4850@16.
// Original function name and second integer role remain provisional; callers at
// RVA 0x3af9d (Tfbuild_DefineBuildingType) and RVA 0x60f63 (Tfovl definition
// parser) pass reader in ECX, keywordRead = 1 in EDX, and two int pointers on
// the stack.

#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *value);

extern const char g_textHitpointsKey[];
extern const char g_textHitpointsError[];
extern const char g_textHitpointsFirstValueExpected[];
extern const char g_textHitpointsSecondValueExpected[];
}

extern "C" unsigned __fastcall Textfile_ParseHitpoints(
    TextReader *reader, int keywordRead, int *hitpoints, int *secondaryValue) {
    char token[64];

    if (!keywordRead && !Tfparse_ExpectToken(reader, DR_STR(g_textHitpointsKey, "SetHitpoints"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_textHitpointsError, "SetHitpoints"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, hitpoints)) {
        Tfparse_ReportExpected(reader, DR_STR(g_textHitpointsFirstValueExpected, ""), token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, secondaryValue)) {
        Tfparse_ReportExpected(reader, DR_STR(g_textHitpointsSecondValueExpected, ""), token);
        return 0;
    }
    return Tfparse_ExpectCloseParen(reader) != 0;
}
