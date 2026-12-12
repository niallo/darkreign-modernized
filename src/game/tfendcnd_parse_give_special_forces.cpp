// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x98ad0, 0x98bd0) (256 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (lines 284, 290, 296, 300).
// Former queue symbol: @provisional_read_give_98ad0@4.
// Parses GiveSpecialForces(specialForcesId, teamId) action parameters.

#include "retail_strings.h"
#include "tfparse.h"

struct TfendcndGiveSpecialForcesAction {
    int specialForcesId;
    int teamId;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned int size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __cdecl Game_Error(int level, const char *format, ...);
void *__fastcall Ai_FindSpecialForces(int specialForcesId);
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);

extern const char *g_errorFile;
extern int g_errorLine;

// Externally bound retail .data strings in Tfendcnd.c (0x1f29f0..0x1f2ae4).
extern const char retail_source_path_001f29f0[];
extern const char g_tfendcndGiveSpecialForcesParseError[];
extern const char retail_source_path_001f2a3c[];
extern const char g_tfendcndGiveSpecialForcesMissingIdError[];
extern const char retail_source_path_001f2a8c[];
extern const char g_tfendcndGiveSpecialForcesInvalidTeamError[];
extern const char g_tfendcndGiveSpecialForcesAllocAssert[];
extern const char retail_source_path_001f2ae4[];

TfendcndGiveSpecialForcesAction *__fastcall Tfendcnd_ParseGiveSpecialForces(TextReader *reader)
{
    int teamId;
    int specialForcesId;
    char token[64];
    TfendcndGiveSpecialForcesAction *givesfptr;

    if (!Tfparse_ExpectOpenParen(reader) ||
        !Tfparse_ReadIntegerToken(reader, token, &specialForcesId) ||
        !Tfparse_ReadIntegerToken(reader, token, &teamId) ||
        !Tfparse_ExpectCloseParen(reader)) {
        g_errorFile = DR_STR(retail_source_path_001f29f0, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_errorLine = 284;
        Game_Error(
            2,
            DR_STR(g_tfendcndGiveSpecialForcesParseError, "Unable to parse GiveSpecialForces"));
    }

    if (!Ai_FindSpecialForces(specialForcesId)) {
        g_errorFile = DR_STR(retail_source_path_001f2a3c, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_errorLine = 290;
        Game_Error(
            4,
            DR_STR(g_tfendcndGiveSpecialForcesMissingIdError, "No special forces with ID %d to give"),
            specialForcesId);
    }

    if (teamId < 0 || teamId > 7) {
        g_errorFile = DR_STR(retail_source_path_001f2a8c, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_errorLine = 296;
        Game_Error(
            4,
            DR_STR(g_tfendcndGiveSpecialForcesInvalidTeamError, "No team %d to give special force to"),
            teamId);
    }

    givesfptr = (TfendcndGiveSpecialForcesAction *)Game_Allocate(sizeof(TfendcndGiveSpecialForcesAction));
    if (!givesfptr) {
        DR_ASSERT_FILE_AT(
            300,
            retail_source_path_001f2ae4,
            "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c",
            g_tfendcndGiveSpecialForcesAllocAssert,
            "givesfptr");
    }

    givesfptr->specialForcesId = specialForcesId;
    givesfptr->teamId = teamId;
    return givesfptr;
}
}
