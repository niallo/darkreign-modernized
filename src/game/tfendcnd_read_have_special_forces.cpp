// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x987d0, 0x9890c) (316 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (lines 158, 164, 169, 175).
// Former queue symbol: @provisional_read_have_987d0@4.
// Parses HaveSpecialForces(specialForcesId, unitName, requiredCount) end-condition data.

#include <string.h>

#include "retail_strings.h"
#include "tfparse.h"

struct TfendcndHaveSpecialForces {
    int specialForcesId;
    char unitName[64];
    void *unitType;
    int requiredCount;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned int size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __cdecl Game_Error(int severity, const char *format, ...);
void *__fastcall Ai_FindSpecialForces(int specialForcesId);
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
int __fastcall Tfparse_ReadStringToken(TextReader *reader, char *buffer, int maxLength);

extern const char *g_errorFile;
extern int g_errorLine;

// Externally bound retail .data strings in Tfendcnd.c (0x1f26b0..0x1f2798).
extern const char retail_source_path_001f26b0[];
extern const char g_tfendcndUnableToParseHaveSpecialForces[];
extern const char retail_source_path_001f26fc[];
extern const char g_tfendcndNoSpecialForcesWithId[];
extern const char g_tfendcndHaveSfPtrAssert[];
extern const char retail_source_path_001f2758[];
extern const char g_tfendcndBufferLengthAssert[];
extern const char retail_source_path_001f2798[];

TfendcndHaveSpecialForces *__fastcall Tfendcnd_ReadHaveSpecialForces(TextReader *reader)
{
    int specialForcesId;
    int requiredCount;
    char buffer[64];
    char token[64];
    TfendcndHaveSpecialForces *havesfptr;

    if (!Tfparse_ExpectOpenParen(reader) ||
        !Tfparse_ReadIntegerToken(reader, token, &specialForcesId) ||
        !Tfparse_ReadStringToken(reader, buffer, 64) ||
        !Tfparse_ReadIntegerToken(reader, token, &requiredCount) ||
        !Tfparse_ExpectCloseParen(reader)) {
        g_errorFile = DR_STR(retail_source_path_001f26b0, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_errorLine = 158;
        Game_Error(
            2,
            DR_STR(g_tfendcndUnableToParseHaveSpecialForces, "Unable to parse HaveSpecialForces"));
    }

    if (!Ai_FindSpecialForces(specialForcesId)) {
        g_errorFile = DR_STR(retail_source_path_001f26fc, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_errorLine = 164;
        Game_Error(
            4,
            DR_STR(g_tfendcndNoSpecialForcesWithId, "No special forces with ID %d to trigger"),
            specialForcesId);
    }

    havesfptr = (TfendcndHaveSpecialForces *)Game_Allocate(sizeof(TfendcndHaveSpecialForces));
    if (!havesfptr) {
        DR_ASSERT_FILE_AT(
            169,
            retail_source_path_001f2758,
            "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c",
            g_tfendcndHaveSfPtrAssert,
            "havesfptr");
    }

    havesfptr->specialForcesId = specialForcesId;
    havesfptr->requiredCount = requiredCount;
    havesfptr->unitType = 0;

    if (!(strlen(buffer) < 64)) {
        DR_ASSERT_FILE_AT(
            175,
            retail_source_path_001f2798,
            "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c",
            g_tfendcndBufferLengthAssert,
            "strlen (buffer) < 64");
    }

    strcpy(havesfptr->unitName, buffer);
    return havesfptr;
}
}
