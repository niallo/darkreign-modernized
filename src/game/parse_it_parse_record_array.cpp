#include <string.h>

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x216e0, 0x219db) (763 bytes),
// belonging to D:\Dev\Projects\DarkReign\Parse_it.c.
// Former queue symbol: provisional_sub_216e0.
// Descriptive name inferred from ParseIt record/symbol structures and caller at RVA 0x207c1.

typedef char ParseItToken[80];

struct ParseField {
    int kind;
    char *name;
    int size;
    ParseField *next;
};

struct ParseRecord {
    char *name;
    int size;
    ParseField *fields;
    ParseRecord *next;
};

struct ParseItSymbol {
    int type;
    char *name;
    char *stringValue;
    int intValue;
    double doubleValue;
    ParseRecord *record;
    int entryCount;
    int unused20;
    ParseItSymbol *next;
};

struct ParseItParser {
    int symbolCount;
    ParseItSymbol *symbols;
    int recordCount;
    ParseRecord *records;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
double __fastcall ParseIt_EvalExpr(ParseItParser *parser, int startIndex, int endIndex,
                                   int *tokenTypes, double *tokenValues,
                                   ParseItToken *tokens, int *tokenInts,
                                   int *outIsInt, int *outIntValue, int *outError);
}

static inline ParseItSymbol *createSymbol(int type, const char *name) {
    ParseItSymbol *sym = (ParseItSymbol *)Game_Allocate(sizeof(ParseItSymbol));
    char *copy = (char *)Game_Allocate(strlen(name) + 1);
    strcpy(copy, name);
    sym->name = copy;
    sym->type = type;
    sym->record = 0;
    sym->stringValue = 0;
    sym->unused20 = 0;
    sym->next = 0;
    sym->entryCount = 0;
    return sym;
}

extern "C" int __fastcall ParseIt_ParseRecordArray(ParseItParser *parser,
                                                   const char *recordTypeName,
                                                   int tokenCount, int *tokenTypes,
                                                   double *tokenValues,
                                                   ParseItToken *tokens,
                                                   int *tokenInts) {
    ParseRecord *record = parser->records;
    int tokenIndex = 3;
    int error = 0;
    int found = 0;
    while (record && !found) {
        found = strcmp(recordTypeName, record->name) == 0;
        if (!found) {
            record = record->next;
        }
    }

    while (tokens[tokenIndex][0] != ']') {
        tokenIndex++;
    }

    int countIsInt;
    int arrayCount;
    ParseIt_EvalExpr(parser, 2, tokenIndex - 1, tokenTypes, tokenValues,
                     tokens, tokenInts, &countIsInt, &arrayCount, &error);

    ParseItSymbol *sym = createSymbol(8, tokens[0]);
    sym->record = record;
    char *cursor = (char *)Game_Allocate(record->size * arrayCount);
    sym->stringValue = cursor;

    tokenIndex += 4;
    while (tokenIndex < tokenCount - 1) {
        ParseField *field = record->fields;
        while (field) {
            int exprEnd = tokenIndex;
            while (tokens[exprEnd][0] != ';' && tokens[exprEnd][0] != ',') {
                exprEnd++;
            }
            int fieldIsInt;
            int fieldIntValue;
            int fieldError;
            switch (field->kind) {
            case 1:
                ParseIt_EvalExpr(parser, tokenIndex, exprEnd - 1, tokenTypes, tokenValues,
                                 tokens, tokenInts, &fieldIsInt, &fieldIntValue, &fieldError);
                tokenIndex = exprEnd + 1;
                *(int *)cursor = fieldIntValue;
                break;
            case 2: {
                float value = (float)ParseIt_EvalExpr(parser, tokenIndex, exprEnd - 1,
                                                      tokenTypes, tokenValues, tokens,
                                                      tokenInts, &fieldIsInt,
                                                      &fieldIntValue, &fieldError);
                tokenIndex = exprEnd + 1;
                *(float *)cursor = value;
                break;
            }
            case 3:
                ParseIt_EvalExpr(parser, tokenIndex, exprEnd - 1, tokenTypes, tokenValues,
                                 tokens, tokenInts, &fieldIsInt, &fieldIntValue, &fieldError);
                *(double *)cursor = tokenValues[tokenIndex];
                tokenIndex = exprEnd + 1;
                break;
            case 4:
                tokenIndex++;
                *cursor = tokens[tokenIndex][0];
                tokenIndex += 3;
                break;
            case 10:
                strncpy(cursor, &tokens[tokenIndex][1], strlen(tokens[tokenIndex]) - 2);
                cursor[strlen(tokens[tokenIndex]) - 2] = '\0';
                tokenIndex += 2;
                break;
            }
            cursor += field->size;
            field = field->next;
        }
        sym->entryCount++;
    }

    sym->next = parser->symbols;
    parser->symbols = sym;
    parser->symbolCount++;
    return error;
}
