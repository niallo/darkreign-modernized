// GOG 2.1.0.46 DKREIGN.EXE RVA 0x49fc0 (provisional_sub_49fc0, Tfparse.c).
// Three distinct empty diagnostic strings at RVAs 0x1d72ac, 0x1d72b0, 0x1d72b4
// have independent retail identities; do not merge their addresses.
#include <stdlib.h>
#include <string.h>

#include "game_report.h"
#include "tfparse.h"

struct TextReader {
    char name[0x104];
    unsigned size;
    unsigned char *buffer;
    unsigned char *last;
    int line;
    unsigned char *cursor;
    unsigned char atEnd;
    unsigned char inComment;
};

extern "C" {
unsigned __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int capacity);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...);
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity);
extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;
extern const char g_tfparseExpectedFile[];
extern const char g_tfparseExpectedFormat[];
extern const char g_tfparseTruncatedFile[];
extern const char g_tfparseTruncatedFormat[];
extern const char g_tfparseOpen[];
extern const char g_tfparseOpenReport[];
extern const char g_tfparseClose[];
extern const char g_tfparseCloseReport[];
extern const char g_tfparseNamedStringIntKeywordReport[];
extern const char g_tfparseNamedStringIntStringReport[];
extern const char g_tfparseNamedStringIntValueReport[];
}

static inline void reportExpected(TextReader *reader, const char *expected, const char *token) {
    g_tfparseErrorFile = g_tfparseExpectedFile;
    g_tfparseErrorLine = 648;
    Tfparse_ReportError(reader, g_tfparseExpectedFormat, expected, token);
}

static inline unsigned expectToken(TextReader *reader, const char *expected, char *token) {
    if (Tfparse_ReadToken(reader, token, 64)) {
        if (_stricmp(token, expected) != 0) {
            reportExpected(reader, expected, token);
            return 0;
        }
        return 1;
    } else {
        token[0] = '\0';
    }
    return 0;
}

static inline unsigned expectOpenParen(TextReader *reader) {
    char delimiter[64];
    if (!expectToken(reader, g_tfparseOpen, delimiter)) {
        reportExpected(reader, g_tfparseOpenReport, delimiter);
        return 0;
    }
    return 1;
}

static inline unsigned expectCloseParen(TextReader *reader) {
    char delimiter[64];
    if (!expectToken(reader, g_tfparseClose, delimiter)) {
        reportExpected(reader, g_tfparseCloseReport, delimiter);
        return 0;
    }
    return 1;
}

static inline unsigned readString(TextReader *reader, char *value, int capacity) {
    char token[1024];
    if (Tfparse_ReadToken(reader, token, sizeof(token))) {
        String_CopyBounded(value, token, capacity);
        if (static_cast<int>(strlen(token)) > capacity - 1) {
            g_reportFile = g_tfparseTruncatedFile;
            g_reportLine = 631;
            Game_Report(2, g_tfparseTruncatedFormat, token, value, reader->name);
        }
        return 1;
    }
    *value = '\0';
    return 0;
}

static inline unsigned readInteger(TextReader *reader, char *token, int *value) {
    unsigned result = Tfparse_ReadToken(reader, token, 64);
    if (result)
        *value = atoi(token);
    return result;
}

extern "C" unsigned __fastcall Tfparse_ReadNamedStringInteger(TextReader *reader,
                                                              const char *keyword,
                                                              char *stringValue,
                                                              int *intValue,
                                                              int capacity) {
    char token[64];
    if (!expectToken(reader, keyword, token)) {
        reportExpected(reader, g_tfparseNamedStringIntKeywordReport, token);
        return 0;
    }
    if (!expectOpenParen(reader))
        return 0;
    if (!readString(reader, stringValue, capacity)) {
        reportExpected(reader, g_tfparseNamedStringIntStringReport, stringValue);
        return 0;
    }
    if (!readInteger(reader, token, intValue)) {
        reportExpected(reader, g_tfparseNamedStringIntValueReport, token);
        return 0;
    }
    return expectCloseParen(reader);
}
