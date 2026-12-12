// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x4100, 0x418d) (141 bytes).
// Textfile.c parser for SetSide(int); sibling of Textfile_ParseImageSortHeight
// at 0x4190. Replaces legacy binding @tfmap_helper_01@12.
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *value);

extern const char g_textSetSideToken[];
extern const char g_textSetSideExpectedToken[];
extern const char g_textSetSideValueExpected[];
}

extern "C" unsigned __fastcall Textfile_ParseSide(
    TextReader *reader, int keywordRead, int *side) {
    char token[64];

    if (!keywordRead &&
        !Tfparse_ExpectToken(
            reader, DR_STR(g_textSetSideToken, "SetSide"), token)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_textSetSideExpectedToken, "SetSide"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, side)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_textSetSideValueExpected, ""), token);
        return 0;
    }
    return Tfparse_ExpectCloseParen(reader) != 0;
}
