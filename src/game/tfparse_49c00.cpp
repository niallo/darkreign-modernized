// GOG 2.1.0.46 DKREIGN.EXE RVA 0x49c00. Six distinct empty diagnostic strings
// have independent retail identities; do not merge their addresses.
#include <stdlib.h>
#include <string.h>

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

static inline unsigned expectOpenParen(TextReader *reader, char *token) {
    if (!expectToken(reader, g_tfparseOpen, token)) {
        reportExpected(reader, g_tfparseOpenReport, token);
        return 0;
    }
    return 1;
}

static inline unsigned expectCloseParen(TextReader *reader, char *token) {
    if (!expectToken(reader, g_tfparseClose, token)) {
        reportExpected(reader, g_tfparseCloseReport, token);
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

extern "C" {
extern const char g_tfparseNamedQuintKeywordReport[];
extern const char g_tfparseNamedQuintFirstReport[];
extern const char g_tfparseNamedQuintSecondReport[];
extern const char g_tfparseNamedQuintThirdReport[];
extern const char g_tfparseNamedQuintFourthReport[];
extern const char g_tfparseNamedQuintFifthReport[];
}

extern "C" unsigned __fastcall provisional_sub_49c00(TextReader *reader, const char *keyword,
                                                      int *first, int *second, int *third,
                                                      int *fourth, int *fifth) {
    char token[64];
    char delimiter[64];
    if (!expectToken(reader, keyword, token)) {
        reportExpected(reader, g_tfparseNamedQuintKeywordReport, token);
        return 0;
    }
    if (!expectOpenParen(reader, delimiter))
        return 0;
    if (!readInteger(reader, token, first)) {
        reportExpected(reader, g_tfparseNamedQuintFirstReport, token);
        return 0;
    }
    if (!readInteger(reader, token, second)) {
        reportExpected(reader, g_tfparseNamedQuintSecondReport, token);
        return 0;
    }
    if (!readInteger(reader, token, third)) {
        reportExpected(reader, g_tfparseNamedQuintThirdReport, token);
        return 0;
    }
    if (!readInteger(reader, token, fourth)) {
        reportExpected(reader, g_tfparseNamedQuintFourthReport, token);
        return 0;
    }
    if (!readInteger(reader, token, fifth)) {
        reportExpected(reader, g_tfparseNamedQuintFifthReport, token);
        return 0;
    }
    return expectCloseParen(reader, delimiter);
}
