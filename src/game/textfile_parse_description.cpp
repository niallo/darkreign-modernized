// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x4220, 0x42ad) (141 bytes).
// Textfile.c parser for the SetDescription(string) directive, situated
// between Textfile_ParseImageSortHeight (0x4190) and Textfile_ParseCPULoad (0x42b0).
// Queue placeholder / legacy binding: @tfmap_helper_02@16.
// Caller at RVA 0x3a620 (Tfbuild_DefineBuildingType) passes reader in ECX,
// keywordRead = 1 in EDX, destination char buffer, and buffer capacity 0x40.
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *output, int maxLen);

extern const char g_textDescriptionToken[];
extern const char g_textDescriptionExpectedToken[];
extern const char g_textDescriptionValueExpected[];
}

extern "C" unsigned __fastcall Textfile_ParseDescription(
    TextReader *reader, int keywordRead, char *description, int maxLen) {
    char token[64];

    if (!keywordRead &&
        !Tfparse_ExpectToken(
            reader, DR_STR(g_textDescriptionToken, "SetDescription"), token)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_textDescriptionExpectedToken, "SetDescription"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadStringToken(reader, description, maxLen)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_textDescriptionValueExpected, ""), token);
        return 0;
    }
    return Tfparse_ExpectCloseParen(reader) != 0;
}
