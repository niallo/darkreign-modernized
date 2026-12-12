// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x98a40, 0x98acd) (141 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (lines 253, 258).
// Former queue symbol: provisional_sub_98a40.
// Parses ReleaseSpecialForces(specialForcesId) action parameter.

#include "game_error.h"
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
void *__fastcall Ai_FindSpecialForces(int specialForcesId);
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);

// Existing retail .data string bindings in config/bindings.json (0x1f2950..0x1f29c8).
extern const char provisional_data_1f2950[];
extern const char provisional_data_1f2978[];
extern const char provisional_data_1f29a0[];
extern const char provisional_data_1f29c8[];

int __fastcall Tfendcnd_ParseReleaseSpecialForces(TextReader *reader)
{
    int specialForcesId;
    char token[64];

    if (!Tfparse_ExpectOpenParen(reader) ||
        !Tfparse_ReadIntegerToken(reader, token, &specialForcesId) ||
        !Tfparse_ExpectCloseParen(reader)) {
        g_errorFile = DR_STR(provisional_data_1f2950, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_errorLine = 253;
        Game_Error(
            2,
            DR_STR(provisional_data_1f2978, "Unable to parse ReleaseSpecialForces"));
    }

    if (!Ai_FindSpecialForces(specialForcesId)) {
        g_errorFile = DR_STR(provisional_data_1f29a0, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_errorLine = 258;
        Game_Error(
            4,
            DR_STR(provisional_data_1f29c8, "No special forces with ID %d to release"),
            specialForcesId);
    }

    return specialForcesId;
}
}
