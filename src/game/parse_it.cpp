#include <string.h>
#include "game_report.h"
#include "game_error.h"

struct ParseField {
    int kind;
    char *name;
    int size;
    ParseField *next;
};

struct ParseRecord {
    int unknown;
    int size;
    ParseField *fields;
};

typedef char Token[80];
extern "C" {
extern const char g_parseItCharType[] = "char";
extern const char g_parseItBracket[] = "[";
extern const char g_parseItTerminator[] = ";";
extern const char g_parseItIntType[] = "int";
extern const char g_parseItFloatType[] = "float";
extern const char g_parseItDoubleType[] = "double";
extern const char g_parseItFile201[] = "D:\\Dev\\Projects\\DarkReign\\Parse_it.c";
extern const char g_parseItBadField[] = "Bad field name";
extern const char g_parseItFormat201[] = "IParse: %s";
extern const char g_parseItFile186[] = "D:\\Dev\\Projects\\DarkReign\\Parse_it.c";
extern const char g_parseItFormat186[] = "IParse: %s";
extern const char g_parseItFile191[] = "D:\\Dev\\Projects\\DarkReign\\Parse_it.c";
extern const char g_parseItFormat191[] = "IParse: %s";
extern const char g_parseItFile196[] = "D:\\Dev\\Projects\\DarkReign\\Parse_it.c";
extern const char g_parseItFormat196[] = "IParse: %s";

void *__fastcall Game_Allocate(unsigned);
ParseField *__fastcall ParseIt_CreateField(int, const char *);
void __fastcall ParseIt_ParseSizedField(ParseRecord *, int *, int, Token *, int, int);
}

static inline ParseField *newField(int kind, const char *name) {
    ParseField *field = (ParseField *)Game_Allocate(sizeof(ParseField));
    char *copy = (char *)Game_Allocate(strlen(name) + 1);
    strcpy(copy, name);
    field->name = copy;
    field->kind = kind;
    field->next = 0;
    return field;
}

static inline void append(ParseRecord *record, ParseField *field, int size) {
    record->size += size;
    field->size = size;
    ParseField *tail = record->fields;
    if (tail) {
        while (tail->next)
            tail = tail->next;
        tail->next = field;
    } else {
        record->fields = field;
    }
}

static inline void insertField(ParseRecord *record, ParseField *field) {
    ParseField *tail = record->fields;
    if (tail) {
        while (tail->next)
            tail = tail->next;
        tail->next = field;
    } else {
        record->fields = field;
    }
}

static inline void appendSplit(ParseRecord *record, ParseField *field, int size) {
    record->size += size;
    field->size = size;
    insertField(record, field);
}

static inline void finish(int *index, Token *tokens) {
    while (memcmp(tokens[(*index)++], g_parseItTerminator, 2) != 0) {}
}

static inline void diagnostic(int level, const char *message) {
    switch (level) {
    case 0:
        g_reportFile = g_parseItFile186;
        g_reportLine = 186;
        Game_Report(2, g_parseItFormat186, message);
        break;
    case 1:
        g_reportFile = g_parseItFile191;
        g_reportLine = 191;
        Game_Report(1, g_parseItFormat191, message);
        break;
    case 2:
        g_errorFile = g_parseItFile196;
        g_errorLine = 196;
        Game_Error(4, g_parseItFormat196, message);
        break;
    default:
        g_reportFile = g_parseItFile201;
        g_reportLine = 201;
        Game_Report(4, g_parseItFormat201, message);
    }
}

extern "C" int __fastcall ParseIt_ParseField(ParseRecord *record, int *index,
                                                 int count, int *values, Token *tokens) {
    if (memcmp(tokens[*index], g_parseItCharType, 5) == 0) {
        if (memcmp(tokens[*index + 2], g_parseItBracket, 2) == 0) {
            int length = values[*index + 3];
            append(record, newField(10, tokens[*index + 1]), length);
            finish(index, tokens);
        } else {
            append(record, newField(4, tokens[*index + 1]), 1);
            finish(index, tokens);
        }
    } else if (memcmp(tokens[*index], g_parseItIntType, 4) == 0) {
        appendSplit(record, newField(1, tokens[*index + 1]), 4);
        finish(index, tokens);
    } else if (memcmp(tokens[*index], g_parseItFloatType, 6) == 0) {
        append(record, ParseIt_CreateField(2, tokens[*index + 1]), 4);
        finish(index, tokens);
    } else if (memcmp(tokens[*index], g_parseItDoubleType, 7) == 0) {
        ParseIt_ParseSizedField(record, index, count, tokens, 3, 8);
    } else {
        diagnostic(1, g_parseItBadField);
    }
    return *index;
}
