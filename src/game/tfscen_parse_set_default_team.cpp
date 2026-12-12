/*
 * GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0xa8c30..0xa8d0b (219 bytes).
 * Queue symbol: provisional_sub_a8c30.
 * Original unit: D:\Dev\Projects\DarkReign\Tfscen.c
 * Parses: SetDefaultTeam(team side)
 * Sets g_prereqTeams[team].side = side % 3 and returns 1 on success, 0 on parse error.
 */

#include "retail_strings.h"
#include "team_data.h"
#include "text_reader.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);

extern const char g_tfscenSetDefaultTeamKeyword[];      /* RVA 0x1f74bc: "SetDefaultTeam" */
extern const char g_tfscenSetDefaultTeamExpected[];     /* RVA 0x1f74cc: "SetDefaultTeam" */
extern const char g_tfscenSetDefaultTeamTeamExpected[]; /* RVA 0x1f74dc: "" */
extern const char g_tfscenSetDefaultTeamSideExpected[]; /* RVA 0x1f74e0: "" */

int __fastcall Tfscen_ParseSetDefaultTeam(TextReader *reader, int skipKeyword) {
    char token[64];
    int side;
    int team;

    if (!skipKeyword &&
        !Tfparse_ExpectToken(reader, DR_STR(g_tfscenSetDefaultTeamKeyword, "SetDefaultTeam"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfscenSetDefaultTeamExpected, "SetDefaultTeam"), token);
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &team)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfscenSetDefaultTeamTeamExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &side)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfscenSetDefaultTeamSideExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    g_teamData[team].side = side % 3;
    return 1;
}
}
