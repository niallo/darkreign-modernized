#include "vfs.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int capacity);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...);
const char *g_tfparseErrorFile;
int g_tfparseErrorLine;
extern const char g_tfparseExpectedFile[] = "D:\\Dev\\Projects\\DarkReign\\Tfparse.c";
extern const char g_tfparseExpectedFormat[] = "Expected [%s] but found [%s]";
extern const char g_tfparseIntListClose[] = ")";
extern const char g_tfparseFloatListClose[] = ")";
extern const char g_tfparseOpen[] = "(";
extern const char g_tfparseOpenReport[] = "(";
extern const char g_tfparseClose[] = ")";
extern const char g_tfparseCloseReport[] = ")";
extern const char g_tfparseOpenBrace[] = "{";
extern const char g_tfparseOpenBraceReport[] = "{";
extern const char g_tfparseCloseBrace[] = "}";
extern const char g_tfparseCloseBraceReport[] = "}";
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

struct PackClass;

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
PackClass *g_tfparsePackClass;
extern const char g_tfparsePackClassCondition[] = "pclass";
extern const char g_tfparsePackClassFile[] = "D:\\Dev\\Projects\\DarkReign\\Tfparse.c";
}

extern "C" int g_singleByteText;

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

extern "C" void __fastcall Game_FreeSlot(void *slot);

static inline unsigned char advance(TextReader *reader) {
    ++reader->cursor;
    if (reader->cursor > reader->last) {
        reader->atEnd = 1;
        --reader->cursor;
    }
    return *reader->cursor;
}

static inline int isTextSpace(const TextReader *reader) {
#ifdef DR_NATIVE_ARCHIVE
    return isspace(*reader->cursor);
#else
    int result;
    if (MB_CUR_MAX > 1)
        result = _isctype(*reader->cursor, _SPACE);
    else
        result = _pctype[*reader->cursor] & _SPACE;
    return result;
#endif
}

static inline void skipWhitespace(TextReader *reader) {
    while (!reader->atEnd) {
        if (!reader->inComment) {
            int space = isTextSpace(reader);
            if (!space && *reader->cursor != ';')
                break;
        }
        unsigned char current = *reader->cursor;
        if (current == '\n') {
            reader->inComment = 0;
            ++reader->line;
        } else if (current == ';') {
            reader->inComment = 1;
        }
        advance(reader);
    }
}

extern "C" void __fastcall Tfparse_SetPackClass(PackClass *packClass) {
    if (!packClass)
        Game_Assert(24, g_tfparsePackClassFile, g_tfparsePackClassCondition);
    g_tfparsePackClass = packClass;
}

extern "C" void __fastcall Tfparse_DestroyReader(TextReader *reader) {
    Game_FreeSlot(&reader->buffer);
    Game_FreeSlot(&reader);
}

#ifdef DR_NATIVE_ARCHIVE
extern "C" const unsigned char *Tfparse_ReaderBytes(const TextReader *reader, unsigned *size) {
    *size = reader->size;
    return reader->buffer;
}
#endif

extern "C" unsigned char __fastcall Tfparse_Advance(TextReader *reader) {
    return advance(reader);
}

extern "C" void __fastcall Tfparse_NormalizeLeadingSpace(unsigned char *text) {
    if (g_singleByteText || *text <= 0x7f || (*text >= 0xa0 && *text <= 0xdf)) {
        if (*text == '_')
            *text = ' ';
    }
}

extern "C" unsigned __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int capacity) {
    unsigned count = 0;
    skipWhitespace(reader);
    if (*reader->cursor == '"') {
        advance(reader);
        unsigned char current = *reader->cursor;
        while (static_cast<int>(count) < capacity - 1 && !reader->atEnd && current != '"') {
            token[count++] = current;
            current = advance(reader);
        }
        token[count] = '\0';
        advance(reader);
        return 1;
    }
    while (static_cast<int>(count) < capacity - 1 && !reader->atEnd) {
        int space = isTextSpace(reader);
        if (space)
            break;
        unsigned char current = *reader->cursor;
        int delimiter = current == ')' || current == '(' || current == '}' || current == '{';
        if (!delimiter || !count) {
            token[count++] = current;
            advance(reader);
        }
        if (delimiter)
            break;
    }
    token[count] = '\0';
    return count != 0;
}

static inline unsigned peekToken(TextReader *reader, char *token, int capacity) {
    TextReader saved = *reader;
    unsigned result = Tfparse_ReadToken(reader, token, capacity);
    *reader = saved;
    return result;
}

extern "C" unsigned __fastcall Tfparse_PeekToken(TextReader *reader, char *token, int capacity) {
    return peekToken(reader, token, capacity);
}

extern "C" void __fastcall Tfparse_ReportExpected(TextReader *reader, const char *expected, const char *token) {
    reportExpected(reader, expected, token);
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

static inline unsigned readDouble(TextReader *reader, char *token, double *value) {
    unsigned result = Tfparse_ReadToken(reader, token, 64);
    if (result)
        *value = atof(token);
    return result;
}

// The list readers keep separate delimiter buffers. The fixed-size readers reuse one.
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

extern "C" unsigned __fastcall Tfparse_ExpectOpenParen(TextReader *reader) {
    return expectOpenParen(reader);
}

extern "C" unsigned __fastcall Tfparse_ExpectCloseParen(TextReader *reader) {
    return expectCloseParen(reader);
}

static inline unsigned expectOpenBrace(TextReader *reader) {
    char token[64];
    if (!expectToken(reader, g_tfparseOpenBrace, token)) {
        reportExpected(reader, g_tfparseOpenBraceReport, token);
        return 0;
    }
    return 1;
}

extern "C" unsigned __fastcall Tfparse_ExpectOpenBrace(TextReader *reader) {
    return expectOpenBrace(reader);
}

extern "C" unsigned __fastcall Tfparse_ExpectCloseBrace(TextReader *reader) {
    char token[64];
    if (!expectToken(reader, g_tfparseCloseBrace, token)) {
        reportExpected(reader, g_tfparseCloseBraceReport, token);
        return 0;
    }
    return 1;
}

extern "C" unsigned __fastcall Tfparse_ExpectEmptyParens(TextReader *reader) {
    char delimiter[64];
    if (!expectOpenParen(reader, delimiter))
        return 0;
    return expectCloseParen(reader, delimiter);
}

extern "C" {
extern const char g_tfparseLinkedIntegersEnd[] = "}";
extern const char g_tfparseLinkedIntegersEndCheck[] = "}";
}

extern "C" int __fastcall Tfparse_ReadIntegerList(TextReader *reader, int *values, int capacity) {
    char token[64];
    if (!expectOpenParen(reader))
        return 0;
    int count = 0;
    while (count < capacity) {
        if (peekToken(reader, token, sizeof(token)) &&
            !memcmp(token, g_tfparseIntListClose, sizeof(g_tfparseIntListClose)))
            break;
        if (!readInteger(reader, token, values))
            return 0;
        ++values;
        ++count;
    }
    if (!expectCloseParen(reader))
        return 0;
    return count;
}

extern "C" unsigned __fastcall Tfparse_ReadInteger(TextReader *reader, int *value) {
    char delimiter[64];
    char token[64];
    if (!expectOpenParen(reader, delimiter))
        return 0;
    if (!readInteger(reader, token, value))
        return 0;
    return expectCloseParen(reader, delimiter);
}

extern "C" unsigned __fastcall Tfparse_ReadIntegerPair(TextReader *reader, int *first, int *second) {
    char delimiter[64];
    char token[64];
    if (!expectOpenParen(reader, delimiter))
        return 0;
    if (!readInteger(reader, token, first))
        return 0;
    if (!readInteger(reader, token, second))
        return 0;
    return expectCloseParen(reader, delimiter);
}

extern "C" unsigned __fastcall Tfparse_ReadIntegerTriple(TextReader *reader, int *first, int *second, int *third) {
    char delimiter[64];
    char token[64];
    if (!expectOpenParen(reader, delimiter))
        return 0;
    if (!readInteger(reader, token, first))
        return 0;
    if (!readInteger(reader, token, second))
        return 0;
    if (!readInteger(reader, token, third))
        return 0;
    return expectCloseParen(reader, delimiter);
}

extern "C" unsigned __fastcall Tfparse_ReadIntegerQuad(TextReader *reader, int *first, int *second, int *third, int *fourth) {
    char delimiter[64];
    char token[64];
    if (!expectOpenParen(reader, delimiter))
        return 0;
    if (!readInteger(reader, token, first))
        return 0;
    if (!readInteger(reader, token, second))
        return 0;
    if (!readInteger(reader, token, third))
        return 0;
    if (!readInteger(reader, token, fourth))
        return 0;
    return expectCloseParen(reader, delimiter);
}

extern "C" unsigned __fastcall Tfparse_ReadDoubleTriple(TextReader *reader, double *first, double *second, double *third) {
    char delimiter[64];
    char token[64];
    if (!expectOpenParen(reader, delimiter))
        return 0;
    if (!readDouble(reader, token, first))
        return 0;
    if (!readDouble(reader, token, second))
        return 0;
    if (!readDouble(reader, token, third))
        return 0;
    return expectCloseParen(reader, delimiter);
}

extern "C" int __fastcall Tfparse_ReadFloatList(TextReader *reader, float *values, int capacity) {
    char token[64];
    if (!expectOpenParen(reader))
        return 0;
    int count = 0;
    while (count < capacity) {
        if (peekToken(reader, token, sizeof(token)) &&
            !memcmp(token, g_tfparseFloatListClose, sizeof(g_tfparseFloatListClose)))
            break;
        double value;
        if (!readDouble(reader, token, &value))
            return 0;
        *values++ = static_cast<float>(value);
        ++count;
    }
    if (!expectCloseParen(reader))
        return 0;
    return count;
}

extern "C" unsigned __fastcall Tfparse_ReadDoubleToken(TextReader *reader, char *token, double *value) {
    return readDouble(reader, token, value);
}

extern "C" unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *value) {
    return readInteger(reader, token, value);
}

extern "C" unsigned __fastcall Tfparse_ReadIntegerToken_48790(TextReader *reader, char *token, int *value) {
    return readInteger(reader, token, value);
}

#include "game_report.h"

extern "C" {
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity);
extern const char g_tfparseStringListClose[] = ")";
extern const char g_tfparseTruncatedFile[] = "D:\\Dev\\Projects\\DarkReign\\Tfparse.c";
extern const char g_tfparseTruncatedFormat[] = "Truncated [%s] to [%s] in %s";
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

extern "C" unsigned __fastcall Tfparse_ReadString(TextReader *reader, char *value, int capacity) {
    if (!expectOpenParen(reader))
        return 0;
    if (!readString(reader, value, capacity))
        return 0;
    return expectCloseParen(reader);
}

extern "C" int __fastcall Tfparse_ReadStringList(TextReader *reader, char **values, int countLimit, int capacity) {
    char token[64];
    if (!expectOpenParen(reader))
        return 0;
    int count = 0;
    while (count < countLimit) {
        if (peekToken(reader, token, sizeof(token)) &&
            !memcmp(token, g_tfparseStringListClose, sizeof(g_tfparseStringListClose)))
            break;
        if (!readString(reader, values[count], capacity))
            return 0;
        ++count;
    }
    if (!expectCloseParen(reader))
        return 0;
    return count;
}

#include <sys/stat.h>

#include "file_io.h"
#include "game_error.h"
#include "packman.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);

extern const char g_tfparsePackReadFile[] = "D:\\Dev\\Projects\\DarkReign\\Tfparse.c";
extern const char g_tfparsePackReadFormat[] = "Error reading %d bytes of %s";
extern const char g_tfparseBinaryMode[] = "rb";
extern const char g_tfparseShortReadFile[] = "D:\\Dev\\Projects\\DarkReign\\Tfparse.c";
extern const char g_tfparseShortReadFormat[] = "Only read %d/%d bytes for file %s";
}

extern "C" TextReader *__fastcall Tfparse_OpenReader(const char *path, int fromPack) {
#ifdef DR_NATIVE_ARCHIVE
    if (!fromPack)
        return nullptr;
#else
    struct _stat status;
#endif
    PackEntry entry;
    TextReader *reader;
    if (fromPack) {
        if (Packman_FindEntry(path, g_tfparsePackClass, &entry)) {
            reader = static_cast<TextReader *>(Game_Allocate(sizeof(TextReader)));
#ifdef DR_NATIVE_ARCHIVE
            if (!reader)
                return nullptr;
#endif
            reader->size = entry.size;
            reader->buffer = static_cast<unsigned char *>(Game_Allocate(reader->size));
#ifdef DR_NATIVE_ARCHIVE
            if (!reader->buffer) {
                Game_FreeSlot(&reader);
                return nullptr;
            }
#endif
            if (!Packman_ReadEntry(reader->buffer, &entry)) {
                Game_FreeSlot(&reader->buffer);
                Game_FreeSlot(&reader);
                g_errorFile = g_tfparsePackReadFile;
                g_errorLine = 54;
#ifdef DR_NATIVE_ARCHIVE
                Game_Error(4, "could not read all %u bytes of member '%s'", entry.size, path);
                return nullptr;
#else
                Game_Error(4, g_tfparsePackReadFormat, reader->size, path);
#endif
            }
        } else {
#ifdef DR_NATIVE_ARCHIVE
            Game_Error(4, "member '%s' not found in archive", path);
#endif
            return 0;
        }
#ifndef DR_NATIVE_ARCHIVE
    } else {
        std::string resolvedPath = dr_vfs_resolve_read(path);
        if (_stat(resolvedPath.c_str(), &status) != 0)
            return 0;
        reader = static_cast<TextReader *>(Game_Allocate(sizeof(TextReader)));
        reader->size = status.st_size;
        reader->buffer = static_cast<unsigned char *>(Game_Allocate(reader->size));
        FILE *stream = Game_FOpen(path, g_tfparseBinaryMode);
        if (!stream) {
            Game_FreeSlot(&reader->buffer);
            Game_FreeSlot(&reader);
            return 0;
        }
        unsigned read = fread(reader->buffer, 1, reader->size, stream);
        if (read != reader->size) {
            g_errorFile = g_tfparseShortReadFile;
            g_errorLine = 78;
            Game_Error(4, g_tfparseShortReadFormat, read, reader->size, path);
        }
        fclose(stream);
#endif
    }
    reader->line = 1;
    reader->cursor = reader->buffer;
#ifdef DR_NATIVE_ARCHIVE
    reader->atEnd = reader->size == 0;
    reader->last = reader->atEnd ? reader->buffer : reader->buffer + reader->size - 1;
#else
    reader->last = reader->buffer + reader->size - 1;
    reader->atEnd = 0;
#endif
    reader->inComment = 0;
    strncpy(reader->name, path, sizeof(reader->name));
    return reader;
}

extern "C" unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *value, int capacity) {
    return readString(reader, value, capacity);
}


extern "C" {
extern const char g_tfparseNamedTripleKeywordReport[] = "";
extern const char g_tfparseNamedTripleFirstReport[] = "";
extern const char g_tfparseNamedTripleSecondReport[] = "";
extern const char g_tfparseNamedTripleThirdReport[] = "";
}

extern "C" unsigned __fastcall provisional_sub_49590(TextReader *reader, const char *keyword,
                                                      int *first, int *second, int *third) {
    char token[64];
    char delimiter[64];
    if (!expectToken(reader, keyword, token)) {
        reportExpected(reader, g_tfparseNamedTripleKeywordReport, token);
        return 0;
    }
    if (!expectOpenParen(reader, delimiter))
        return 0;
    if (!readInteger(reader, token, first)) {
        reportExpected(reader, g_tfparseNamedTripleFirstReport, token);
        return 0;
    }
    if (!readInteger(reader, token, second)) {
        reportExpected(reader, g_tfparseNamedTripleSecondReport, token);
        return 0;
    }
    if (!readInteger(reader, token, third)) {
        reportExpected(reader, g_tfparseNamedTripleThirdReport, token);
        return 0;
    }
    return expectCloseParen(reader, delimiter);
}

#ifndef DR_NATIVE_ARCHIVE
#include <stdarg.h>

extern "C" {
int __cdecl Game_AppendErrorNote(const char *format, ...);
char g_tfparseErrorBuffer[1024];
va_list g_tfparseErrorArguments;

extern const char g_tfparseNoteFileFormat[] = "File : %s";
extern const char g_tfparseNoteLineFormat[] = "Line : %d";
extern const char g_tfparseReportErrorFile[] = "D:\\Dev\\Projects\\DarkReign\\Tfparse.c";
}

extern "C" void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...) {
    Game_AppendErrorNote(g_tfparseNoteFileFormat, reader->name);
    Game_AppendErrorNote(g_tfparseNoteLineFormat, reader->line);

    va_list arguments;
    va_start(arguments, format);
    g_tfparseErrorArguments = arguments;
    vsprintf(g_tfparseErrorBuffer, format, arguments);
    va_end(arguments);
    g_tfparseErrorArguments = 0;
    g_errorFile = g_tfparseReportErrorFile;
    g_errorLine = 1054;
    Game_Error(2, g_tfparseErrorBuffer);
}
#endif

extern "C" const char g_tfparseNamedStringExpected[] = "";

extern "C" unsigned __fastcall provisional_sub_48bb0(TextReader *reader, const char *keyword,
                                                      char *value, int capacity) {
    char token[64];
    if (!expectToken(reader, keyword, token)) {
        reportExpected(reader, keyword, token);
        return 0;
    }
    if (!expectOpenParen(reader))
        return 0;
    if (!readString(reader, value, capacity)) {
        reportExpected(reader, g_tfparseNamedStringExpected, value);
        return 0;
    }
    return expectCloseParen(reader);
}


extern "C" {
extern const char retail_source_path_001d7344[] = "D:\\Dev\\Projects\\DarkReign\\Tfparse.c";
extern const char retail_source_path_001d72b8[] = "D:\\Dev\\Projects\\DarkReign\\Tfparse.c";
extern const char g_tfparseLongFilename[] = "Filename [%s] too long - truncated";
extern const char g_tfparseFileLine[] = "Error in file [%s] at line [%d]";
extern const char g_tfparseExpectedFilename[] = "_filename_";
}

extern "C" unsigned __fastcall Tfparse_ReadFilename(TextReader *reader, char *destination,
                                                     int capacity) {
    char filename[64];
    if (!readString(reader, filename, capacity)) {
        reportExpected(reader, g_tfparseExpectedFilename, filename);
        return 0;
    }
    if (strlen(filename) >= 13) {
        g_reportFile = retail_source_path_001d7344;
        g_reportLine = 1073;
        Game_Report(2, g_tfparseLongFilename, filename);
        g_reportFile = retail_source_path_001d72b8;
        g_reportLine = 1026;
        Game_Report(1, g_tfparseFileLine, reader->name, reader->line);
        filename[12] = '\0';
    }
    strcpy(destination, filename);
    return 1;
}
// Provisional named integer reader. GOG 2.1.0.46 RVA 0x48e40.
// Retail consumes ECX/EDX and one stack pointer and returns with RET 4.
// No original name or direct caller has been established.
extern "C" {
extern const char g_tfparseNamedIntegerKeywordReport[] = "";
extern const char g_tfparseNamedIntegerValueReport[] = "";
}
extern "C" unsigned __fastcall provisional_sub_48e40(TextReader *reader, const char *keyword, int *value) {
    char token[64];
    char delimiter[64];
    if (!expectToken(reader, keyword, token)) {
        reportExpected(reader, g_tfparseNamedIntegerKeywordReport, token);
        return 0;
    }
    if (!expectOpenParen(reader, delimiter))
        return 0;
    if (!readInteger(reader, token, value)) {
        reportExpected(reader, g_tfparseNamedIntegerValueReport, token);
        return 0;
    }
    return expectCloseParen(reader, delimiter);
}
