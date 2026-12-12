// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x9c6d0, 0x9c750) (128 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (lines 2217, 2226).
// Former queue symbol: provisional_sub_9c6d0.
// Parses a parenthesized description string and duplicates it into ct->description.

#include "retail_strings.h"
#include "tfparse.h"

struct TfendcndContext {
    int reserved[4];
    char *description;
};

extern "C" {
char *__fastcall Game_DuplicateString(const char *source);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Tfparse_ReadStringToken(TextReader *reader, char *token, int capacity);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...);

extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;

// Existing retail .data string bindings in config/bindings.json (0x1f4294..0x1f42fc).
extern const char data_1f4294[];
extern const char data_1f42ac[];
extern const char data_1f42d4[];
extern const char data_1f42fc[];

void __fastcall Tfendcnd_ParseDescription(TfendcndContext *ct, TextReader *reader)
{
    char token[64];

    if (ct->description != 0) {
        DR_ASSERT_FILE_AT(
            2217,
            data_1f42ac,
            "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c",
            data_1f4294,
            "ct->description == NULL");
    }

    if (!Tfparse_ExpectOpenParen(reader) ||
        !Tfparse_ReadStringToken(reader, token, 64) ||
        !Tfparse_ExpectCloseParen(reader)) {
        g_tfparseErrorFile = DR_STR(data_1f42d4, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_tfparseErrorLine = 2226;
        Tfparse_ReportError(reader, DR_STR(data_1f42fc, "Text file syntax error"));
    }

    ct->description = Game_DuplicateString(token);
}
}
