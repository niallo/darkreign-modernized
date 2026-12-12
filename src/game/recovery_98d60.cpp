// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x98d60, 0x98df2) (146 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (lines 401, 405, 413).
// Former queue symbol: provisional_sub_98d60.
// Allocates a 64-byte string buffer and parses a parenthesized string token.

#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned int size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Tfparse_ReadStringToken(TextReader *reader, char *token, int capacity);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...);

extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;

// Existing retail .data string bindings in config/bindings.json (0x1f2c58..0x1f2cf0).
extern const char provisional_data_1f2c58[];
extern const char provisional_data_1f2c60[];
extern const char provisional_data_1f2c88[];
extern const char provisional_data_1f2cb0[];
extern const char provisional_data_1f2cc8[];
extern const char provisional_data_1f2cf0[];

char *__fastcall Tfendcnd_ParseStringArgument(TextReader *reader)
{
    char *data;

    data = (char *)Game_Allocate(64);
    if (!data) {
        DR_ASSERT_FILE_AT(
            401,
            provisional_data_1f2c60,
            "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c",
            provisional_data_1f2c58,
            "data");
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        g_tfparseErrorFile = DR_STR(provisional_data_1f2c88, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_tfparseErrorLine = 405;
        Tfparse_ReportError(reader, DR_STR(provisional_data_1f2cb0, "Text file syntax error"));
    }

    Tfparse_ReadStringToken(reader, data, 64);

    if (!Tfparse_ExpectCloseParen(reader)) {
        g_tfparseErrorFile = DR_STR(provisional_data_1f2cc8, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_tfparseErrorLine = 413;
        Tfparse_ReportError(reader, DR_STR(provisional_data_1f2cf0, "Text file syntax error"));
    }

    return data;
}
}
