// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x4190, 0x421d) (141 bytes).
// Provisional Textfile.c parser for SetImageSortHeight(int).
// Original function name (queue symbol @provisional_sub_4190@12) remains
// provisional; callers in Tfbuild.c (0x3afd3) and Tfovl.c (0x60f24) pass
// reader, keywordRead=1, and a pointer to the destination int.
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *value);

extern const char g_textImageSortHeightToken[];
extern const char g_textImageSortHeightExpectedToken[];
extern const char g_textImageSortHeightValueExpected[];
}

extern "C" unsigned __fastcall Textfile_ParseImageSortHeight(
    TextReader *reader, int keywordRead, int *sortHeight) {
    char token[64];

    if (!keywordRead &&
        !Tfparse_ExpectToken(
            reader, DR_STR(g_textImageSortHeightToken, "SetImageSortHeight"), token)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_textImageSortHeightExpectedToken, "SetImageSortHeight"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, sortHeight)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_textImageSortHeightValueExpected, ""), token);
        return 0;
    }
    return Tfparse_ExpectCloseParen(reader) != 0;
}
