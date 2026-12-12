// GOG 2.1.0.46 DKREIGN.EXE RVA [0x98c80, 0x98d5b) (219 bytes).
// Queue symbol: @provisional_read_flag_98c80@8.
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (lines 370, 378, 382).

#include "tfparse.h"
#include "retail_strings.h"

struct TfendcndSetFlag {
    int flagId;
    int flagValue;
};

extern const char *g_errorFile;
extern int g_errorLine;

extern "C" {
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
int __fastcall Tfparse_ReadStringToken(TextReader *reader, char *token, int maxLen);
void *__fastcall Game_Allocate(int size);
void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __cdecl Game_Error(int level, const char *format, ...);

extern const char g_tfendcndSourcePathLine370[];
extern const char g_tfendcndSetFlagParseError[];
extern const char g_tfendcndSourcePathLine378[];
extern const char g_tfendcndSetFlagBoolError[];
extern const char g_tfendcndSetFlagAssertExpr[];
extern const char g_tfendcndSourcePathLine382[];

TfendcndSetFlag *__fastcall Tfendcnd_ReadSetFlag(TextReader *reader, void *unusedContext)
{
    TfendcndSetFlag *setflagptr;
    int flagId;
    int flagValue;
    char token[64];

    (void)unusedContext;

    if (!Tfparse_ExpectOpenParen(reader) ||
        !Tfparse_ReadIntegerToken(reader, token, &flagId) ||
        !Tfparse_ReadStringToken(reader, token, 64) ||
        !Tfparse_ExpectCloseParen(reader)) {
        g_errorFile = DR_STR(g_tfendcndSourcePathLine370, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_errorLine = 370;
        Game_Error(2, DR_STR(g_tfendcndSetFlagParseError, "Unable to parse SetFlag"));
    }

    if (token[0] == 'F' || token[0] == 'f') {
        flagValue = 0;
    } else if (token[0] == 'T' || token[0] == 't') {
        flagValue = 1;
    } else {
        g_errorFile = DR_STR(g_tfendcndSourcePathLine378, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_errorLine = 378;
        Game_Error(2, DR_STR(g_tfendcndSetFlagBoolError, "Unable to parse SetFlag, TRUE or FALSE required"));
    }

    setflagptr = (TfendcndSetFlag *)Game_Allocate(sizeof(TfendcndSetFlag));
    if (!setflagptr) {
        DR_ASSERT_AT(382, g_tfendcndSourcePathLine382, g_tfendcndSetFlagAssertExpr, "setflagptr");
    }

    setflagptr->flagId = flagId;
    setflagptr->flagValue = flagValue;
    return setflagptr;
}
}
