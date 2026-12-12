#include "retail_strings.h"

// GOG 2.1.0.46 decoded DKREIGN.EXE RVA 0x60580 (extent [0x60580, 0x60605), 133 bytes).
// Queue placeholder: provisional_sub_60580.
// Parses and ignores a "SetMaxThingLevels(<int>)" directive using Tfparse helpers.

extern "C" {
int __fastcall Tfparse_ExpectToken(void *parser, const char *expected, char *tokenBuf);
int __fastcall Tfparse_ReadIntegerToken(void *parser, char *tokenBuf, int *outValue);
void __fastcall Tfparse_ReportExpected(void *parser, const char *expected, const char *found);
int __fastcall Tfparse_ExpectOpenParen(void *parser);
int __fastcall Tfparse_ExpectCloseParen(void *parser);

extern const char g_61a10MaxToken[];
extern const char g_61a10MaxExpected[];
extern const char g_61a10IntegerExpected[];
}

extern "C" int __fastcall Thing_ParseSetMaxThingLevels(void *parser, int skipKeyword)
{
    int maxLevels;
    char tokenBuf[64];

    if (!skipKeyword) {
        if (!Tfparse_ExpectToken(
                parser,
                DR_STR(g_61a10MaxToken, "SetMaxThingLevels"),
                tokenBuf)) {
            Tfparse_ReportExpected(
                parser,
                DR_STR(g_61a10MaxExpected, "SetMaxThingLevels"),
                tokenBuf);
            return 0;
        }
    }

    if (!Tfparse_ExpectOpenParen(parser))
        return 0;

    if (!Tfparse_ReadIntegerToken(parser, tokenBuf, &maxLevels)) {
        Tfparse_ReportExpected(
            parser,
            DR_STR(g_61a10IntegerExpected, ""),
            tokenBuf);
        return 0;
    }

    return Tfparse_ExpectCloseParen(parser) ? 1 : 0;
}
