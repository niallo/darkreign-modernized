// GOG 2.1.0.46 DKREIGN.EXE RVA 0x49090 (queue symbol @proposed_read_one@12, Tfparse.c).
// Two distinct empty diagnostic strings at RVAs 0x1d725c and 0x1d7260 have
// independent retail identities; do not merge their addresses.
#include <stdlib.h>
#include <string.h>

#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int capacity);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...);
extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;
extern const char g_tfparseExpectedFile[];
extern const char g_tfparseExpectedFormat[];
extern const char g_tfparseOpen[];
extern const char g_tfparseOpenReport[];
extern const char g_tfparseClose[];
extern const char g_tfparseCloseReport[];
extern const char g_tfparseNamedIntKeywordReport[];
extern const char g_tfparseNamedIntValueReport[];
}

static inline void reportExpected(TextReader *reader, const char *expected, const char *token) {
    g_tfparseErrorFile = DR_STR(g_tfparseExpectedFile, "D:\\Dev\\Projects\\DarkReign\\Tfparse.c");
    g_tfparseErrorLine = 648;
    Tfparse_ReportError(reader, DR_STR(g_tfparseExpectedFormat, "Expected [%s] but found [%s]"),
                        expected, token);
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

static inline unsigned expectOpenParen(TextReader *reader, char *token) {
    if (!expectToken(reader, DR_STR(g_tfparseOpen, "("), token)) {
        reportExpected(reader, DR_STR(g_tfparseOpenReport, "("), token);
        return 0;
    }
    return 1;
}

static inline unsigned expectCloseParen(TextReader *reader, char *token) {
    if (!expectToken(reader, DR_STR(g_tfparseClose, ")"), token)) {
        reportExpected(reader, DR_STR(g_tfparseCloseReport, ")"), token);
        return 0;
    }
    return 1;
}

static inline unsigned readInteger(TextReader *reader, char *token, int *value) {
    unsigned result = Tfparse_ReadToken(reader, token, 64);
    if (result)
        *value = atoi(token);
    return result;
}

extern "C" unsigned __fastcall Tfparse_ReadNamedInteger(TextReader *reader,
                                                        const char *keyword,
                                                        int *value) {
    char token[64];
    char delimiter[64];
    if (!expectToken(reader, keyword, token)) {
        reportExpected(reader, DR_STR(g_tfparseNamedIntKeywordReport, ""), token);
        return 0;
    }
    if (!expectOpenParen(reader, delimiter))
        return 0;
    if (!readInteger(reader, token, value)) {
        reportExpected(reader, DR_STR(g_tfparseNamedIntValueReport, ""), token);
        return 0;
    }
    return expectCloseParen(reader, delimiter);
}
