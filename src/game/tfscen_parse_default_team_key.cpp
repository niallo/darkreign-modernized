// RVA 0xa8ba0 (134 B), profile vc42-squad, Tfscen.c (queue symbol: provisional_sub_a8ba0).
// Parses the SetDefaultTeam(teamIndex) scenario directive into g_tfscenCurrentTeam.

#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *value); // RVA 0x487c0

extern int g_tfscenCurrentTeam; // RVA 0x317a88
extern const char g_tfscenSetDefaultTeamKey[]; // RVA 0x1f7498: "SetDefaultTeam"
extern const char g_tfscenSetDefaultTeamError[]; // RVA 0x1f74a8: "SetDefaultTeam"
extern const char text_1f74b8[]; // RVA 0x1f74b8: "" (existing binding _text_1f74b8)
}

extern "C" unsigned __fastcall Tfscen_ParseDefaultTeamKey(TextReader *reader, int keywordRead) {
    char token[64];

    if (!keywordRead &&
        !Tfparse_ExpectToken(reader, DR_STR(g_tfscenSetDefaultTeamKey, "SetDefaultTeam"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfscenSetDefaultTeamError, "SetDefaultTeam"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &g_tfscenCurrentTeam)) {
        Tfparse_ReportExpected(reader, DR_STR(text_1f74b8, ""), token);
        return 0;
    }
    return Tfparse_ExpectCloseParen(reader) != 0;
}
