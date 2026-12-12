// GOG 2.1.0.46 DKREIGN.EXE RVA [0x98e00, 0x98f31) (305 bytes).
// Legacy queue/binding symbol: @provisional_read_alliance_98e00@4 -> Tfendcnd_ReadAlliances.
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (.data strings at 0x1f2d08..0x1f2e44).

#include "tfparse.h"
#include "retail_strings.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_Assert(int line, const char *file, const char *expr);
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...);
void __cdecl Game_Error(int level, const char *format, ...);

extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;
extern const char *g_errorFile;
extern int g_errorLine;

// Externally bound retail .data diagnostic strings (0x1f2d08..0x1f2e44).
extern const char g_tfendcndAlliancesAssertExpr[];
extern const char retail_source_path_001f2d14[];
extern const char retail_source_path_001f2d3c[];
extern const char g_tfendcndAlliancesOpenError[];
extern const char retail_source_path_001f2d7c[];
extern const char g_tfendcndAlliancesValueError[];
extern const char retail_source_path_001f2dbc[];
extern const char g_tfendcndAlliancesStateError[];
extern const char retail_source_path_001f2e1c[];
extern const char g_tfendcndAlliancesCloseError[];
}

extern "C" int *__fastcall Tfendcnd_ReadAlliances(TextReader *reader)
{
    int *alliances;
    int state;
    char token[64];

    alliances = (int *)Game_Allocate(8 * sizeof(int));
    if (!alliances) {
        DR_ASSERT_FILE_AT(
            435,
            retail_source_path_001f2d14,
            "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c",
            g_tfendcndAlliancesAssertExpr,
            "alliances");
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        g_tfparseErrorFile = DR_STR(retail_source_path_001f2d3c, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_tfparseErrorLine = 439;
        Tfparse_ReportError(reader, DR_STR(g_tfendcndAlliancesOpenError, "Text file syntax error"));
    }

    for (int i = 0; i < 8; i++) {
        if (!Tfparse_ReadIntegerToken(reader, token, &state)) {
            g_tfparseErrorFile = DR_STR(retail_source_path_001f2d7c, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
            g_tfparseErrorLine = 447;
            Tfparse_ReportError(reader, DR_STR(g_tfendcndAlliancesValueError, "Text file syntax error"));
        }

        switch (state) {
        case 0:
            state = 1;
            break;
        case 1:
            state = 2;
            break;
        case 2:
            state = 4;
            break;
        default:
            g_errorFile = DR_STR(retail_source_path_001f2dbc, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
            g_errorLine = 462;
            Game_Error(2, DR_STR(g_tfendcndAlliancesStateError, "Invalid alliance state [%d] 0=enemy, 1=neutral, 2=ally"), state);
            break;
        }

        alliances[i] = state;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        g_tfparseErrorFile = DR_STR(retail_source_path_001f2e1c, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_tfparseErrorLine = 471;
        Tfparse_ReportError(reader, DR_STR(g_tfendcndAlliancesCloseError, "Text file syntax error"));
    }

    return alliances;
}
