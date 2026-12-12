#include <string.h>

typedef char ParseItToken[80];

struct ParseItSymbol {
    int type;
    char *name;
    char *stringValue;
    int intValue;
    double doubleValue;
    int unused18;
    int unused1c;
    int unused20;
    ParseItSymbol *next;
};

struct ParseItParser {
    int symbolCount;
    ParseItSymbol *symbols;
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
    sym->unused18 = 0;
    sym->stringValue = 0;
    sym->unused20 = 0;
    sym->next = 0;
    sym->unused1c = 0;
    return sym;
}

/*
 * Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0x20ed0..0x21088 (440 bytes),
 * provisional_sub_20ed0, belonging to D:\Dev\Projects\DarkReign\Parse_it.c.
 */
extern "C" int __fastcall ParseIt_ParseDefine(ParseItParser *parser, int tokenCount,
                                              int *tokenTypes, double *tokenValues,
                                              ParseItToken *tokens, int *tokenInts) {
    int evalError = 0;
    int isInt;
    ParseItSymbol *sym;

    if (tokens[1][0] == '"') {
        sym = createSymbol(10, tokens[0]);
        sym->stringValue = (char *)Game_Allocate(strlen(tokens[1]) - 1);
        sym->intValue = strlen(tokens[1]) - 1;
        strncpy(sym->stringValue, &tokens[1][1], strlen(tokens[1]) - 2);
        sym->stringValue[strlen(tokens[1]) - 2] = '\0';
    } else {
        sym = createSymbol(3, tokens[0]);
        sym->doubleValue = ParseIt_EvalExpr(parser, 1, tokenCount - 1, tokenTypes,
                                            tokenValues, tokens, tokenInts,
                                            &isInt, &sym->intValue, &evalError);
        if (isInt != 0) {
            sym->type = 1;
        }
    }

    sym->next = parser->symbols;
    parser->symbols = sym;
    parser->symbolCount++;
    return evalError;
}
