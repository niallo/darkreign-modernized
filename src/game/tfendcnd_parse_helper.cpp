// GOG 2.1.0.46 DKREIGN.EXE RVA [0x986a0, 0x987c2) (290 bytes).
// Queue symbol: @fn_986a0@4.
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (lines 110, 115, 119).

#include <stdlib.h>
#include <string.h>
#include "tfparse.h"
#include "retail_strings.h"

struct AiSpecialForces;

extern "C" {
int __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int maxLen);
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
int __fastcall Tfparse_ExpectOpenBrace(TextReader *reader);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...);

AiSpecialForces *__fastcall Ai_CreateSpecialForces(int ownerParam, int specialForcesId);
void __fastcall Ai_AddSpecialForcesMember(AiSpecialForces *specialForces, int unitId);

extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;

extern const char g_tfendcndSourcePathLine110[];
extern const char g_tfendcndDefineSpecialForcesParseError[];
extern const char g_tfendcndSourcePathLine115[];
extern const char g_tfendcndCreateSpecialForcesError[];
extern const char g_tfendcndSourcePathLine119[];
extern const char g_tfendcndCreateSpecialForcesOpenBraceError[];
extern const char g_tfendcndCloseBraceToken[];

int __fastcall Tfendcnd_ReadDefineSpecialForces(TextReader *reader)
{
    int specialForcesId;
    AiSpecialForces *specialForces;
    int ownerParam;
    char token[64];

    if (!Tfparse_ExpectOpenParen(reader) ||
        !Tfparse_ReadIntegerToken(reader, token, &specialForcesId) ||
        !Tfparse_ReadIntegerToken(reader, token, &ownerParam) ||
        !Tfparse_ExpectCloseParen(reader)) {
        g_tfparseErrorFile = DR_STR(g_tfendcndSourcePathLine110, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_tfparseErrorLine = 110;
        Tfparse_ReportError(reader, DR_STR(g_tfendcndDefineSpecialForcesParseError, "Unable to parse DefineSpecialForces"));
    }

    specialForces = Ai_CreateSpecialForces(ownerParam, specialForcesId);
    if (!specialForces) {
        g_tfparseErrorFile = DR_STR(g_tfendcndSourcePathLine115, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_tfparseErrorLine = 115;
        Tfparse_ReportError(reader, DR_STR(g_tfendcndCreateSpecialForcesError, "Unable to create special forces (ID=%d)"), specialForcesId);
    }

    if (!Tfparse_ExpectOpenBrace(reader)) {
        g_tfparseErrorFile = DR_STR(g_tfendcndSourcePathLine119, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_tfparseErrorLine = 119;
        Tfparse_ReportError(reader, DR_STR(g_tfendcndCreateSpecialForcesOpenBraceError, "Unable to create special forces (ID=%d)"), specialForcesId);
    }

    while (Tfparse_ReadToken(reader, token, 64)) {
        if (!memcmp(token, DR_STR(g_tfendcndCloseBraceToken, "}"), 2)) {
            break;
        }
        Ai_AddSpecialForcesMember(specialForces, atoi(token));
    }

    return 1;
}
}
