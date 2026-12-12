// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x98910, 0x98a36) (294 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (lines 204, 210, 217, 222, 227).
// Former queue symbol: @provisional_read_trigger_98910@4.

#include "retail_strings.h"
#include "tfparse.h"

struct TfendcndRegion {
    int id;
    unsigned char type;
};

struct TfendcndTriggerSpecialForces {
    int specialForcesId;
    int regionId;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __cdecl Game_Error(int level, const char *format, ...);
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
void *__fastcall Ai_FindSpecialForces(int specialForcesId);
TfendcndRegion *__fastcall Region_FindById(int regionId);

extern const char *g_errorFile;
extern int g_errorLine;

extern const char retail_source_path_001f27c0[];
extern const char retail_source_path_001f2810[];
extern const char retail_source_path_001f2860[];
extern const char retail_source_path_001f28b8[];
extern const char retail_source_path_001f2928[];

extern const char g_tfendcndTriggerSpecialForcesParseError[];
extern const char g_tfendcndTriggerSpecialForcesNotFound[];
extern const char g_tfendcndTriggerSpecialForcesNoRegion[];
extern const char g_tfendcndTriggerSpecialForcesNonRectRegion[];
extern const char g_tfendcndTriggerSpecialForcesAssertExpr[];

TfendcndTriggerSpecialForces *__fastcall Tfendcnd_ReadTriggerSpecialForces(TextReader *reader)
{
    int regionId;
    int specialForcesId;
    char token[64];

    if (!Tfparse_ExpectOpenParen(reader) ||
        !Tfparse_ReadIntegerToken(reader, token, &specialForcesId) ||
        !Tfparse_ReadIntegerToken(reader, token, &regionId) ||
        !Tfparse_ExpectCloseParen(reader)) {
        g_errorFile = DR_STR(retail_source_path_001f27c0, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_errorLine = 204;
        Game_Error(2, DR_STR(g_tfendcndTriggerSpecialForcesParseError, "Unable to parse TriggerSpecialForces"));
    }

    if (!Ai_FindSpecialForces(specialForcesId)) {
        g_errorFile = DR_STR(retail_source_path_001f2810, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_errorLine = 210;
        Game_Error(4, DR_STR(g_tfendcndTriggerSpecialForcesNotFound, "No special forces with ID %d to trigger"), specialForcesId);
    }

    TfendcndRegion *region = Region_FindById(regionId);
    if (!region) {
        g_errorFile = DR_STR(retail_source_path_001f2860, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_errorLine = 217;
        Game_Error(4, DR_STR(g_tfendcndTriggerSpecialForcesNoRegion, "No region with ID %d to send special force to"), regionId);
    } else if (region->type != 0) {
        g_errorFile = DR_STR(retail_source_path_001f28b8, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_errorLine = 222;
        Game_Error(4, DR_STR(g_tfendcndTriggerSpecialForcesNonRectRegion, "Special force must be sent to a rectangular region - ID %d"), regionId);
    }

    TfendcndTriggerSpecialForces *trigsfptr =
        (TfendcndTriggerSpecialForces *)Game_Allocate(sizeof(TfendcndTriggerSpecialForces));
    if (!trigsfptr) {
        DR_ASSERT_FILE_AT(
            227,
            retail_source_path_001f2928,
            "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c",
            g_tfendcndTriggerSpecialForcesAssertExpr,
            "trigsfptr");
    }

    trigsfptr->specialForcesId = specialForcesId;
    trigsfptr->regionId = regionId;
    return trigsfptr;
}
}
