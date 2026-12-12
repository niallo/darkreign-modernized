#include <stdlib.h>
#include <string.h>

typedef struct GenList GenList;

typedef struct TextReader {
    char name[0x104];
    unsigned size;
    unsigned char *buffer;
    unsigned char *last;
    int line;
    unsigned char *cursor;
    unsigned char atEnd;
    unsigned char inComment;
} TextReader;

unsigned __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int capacity);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...);
int __fastcall GLL_Insert(GenList *list, int value);
extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;
extern const char g_tfparseExpectedFile[];
extern const char g_tfparseExpectedFormat[];
extern const char g_tfparseOpenBrace[];
extern const char g_tfparseOpenBraceReport[];
extern const char g_tfparseLinkedIntegersEnd[2];
extern const char g_tfparseLinkedIntegersEndCheck[2];
static __inline void reportExpected(TextReader *reader, const char *expected, const char *token) {
    g_tfparseErrorFile = g_tfparseExpectedFile;
    g_tfparseErrorLine = 648;
    Tfparse_ReportError(reader, g_tfparseExpectedFormat, expected, token);
}

static __inline unsigned expectToken(TextReader *reader, const char *expected, char *token) {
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

static __inline unsigned expectOpenBrace(TextReader *reader) {
    char token[64];
    if (!expectToken(reader, g_tfparseOpenBrace, token)) {
        reportExpected(reader, g_tfparseOpenBraceReport, token);
        return 0;
    }
    return 1;
}

unsigned __fastcall Tfparse_ReadLinkedIntegers(TextReader *reader, GenList *list) {
    char token[64];
    if (!expectOpenBrace(reader))
        return 0;
    while (Tfparse_ReadToken(reader, token, sizeof(token)) &&
           memcmp(token, g_tfparseLinkedIntegersEnd, sizeof(g_tfparseLinkedIntegersEnd)))
        GLL_Insert(list, atoi(token));
    return memcmp(token, g_tfparseLinkedIntegersEndCheck, sizeof(g_tfparseLinkedIntegersEndCheck)) == 0;
}

static __inline unsigned validateExpectedToken(TextReader *reader, const char *expected, char *token) {
    if (_stricmp(token, expected) != 0) {
        reportExpected(reader, expected, token);
        return 0;
    }
    return 1;
}

unsigned __fastcall Tfparse_ExpectToken(TextReader *reader, const char *expected, char *token) {
    if (Tfparse_ReadToken(reader, token, 64))
        return validateExpectedToken(reader, expected, token);
    token[0] = '\0';
    return 0;
}


unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *expected) {
    char token[64];
    if (!keywordRead && !expectToken(reader, expected, token)) {
        if (!reader->atEnd)
            reportExpected(reader, expected, token);
        return 0;
    }
    return 1;
}
