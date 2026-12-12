// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x39aa0, 0x39b42) (162 bytes).
// Provisional parser for the SetForbiddenRange(int) directive; the owner
// object (ECX) receives the parsed integer at offset 0x280. Original name
// (queue symbol provisional_sub_39aa0) is unknown. EDX = reader, stack arg =
// keywordRead (directive keyword already consumed by the caller).
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *value);

extern const char g_textForbiddenRangeToken[];         // RVA 0x1d3480
extern const char g_textForbiddenRangeExpectedToken[]; // RVA 0x1d3494
extern const char g_textForbiddenRangeValueExpected[]; // RVA 0x1d34a8
}

struct ForbiddenRangeOwner {
    char fields[0x280];
    int forbiddenRange;
};

extern "C" unsigned __fastcall Textfile_ParseForbiddenRange(
    ForbiddenRangeOwner *owner, TextReader *reader, int keywordRead) {
    char token[64];
    int value;

    if (!keywordRead &&
        !Tfparse_ExpectToken(
            reader, DR_STR(g_textForbiddenRangeToken, "SetForbiddenRange"), token)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_textForbiddenRangeExpectedToken, "SetForbiddenRange"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &value)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_textForbiddenRangeValueExpected, "SetForbiddenRange"), token);
        return 0;
    }
    owner->forbiddenRange = value;
    return Tfparse_ExpectCloseParen(reader) != 0;
}
