#include <string.h>
#include "retail_strings.h"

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
extern const char g_parseItCharAssignOp[];
extern const char g_parseItCharArrayOpen[];
extern const char g_parseItCharArrayInitOpen[];
void *__fastcall Game_Allocate(unsigned size);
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
 * Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x20a60, 0x20cf6) (662 bytes),
 * queue symbol provisional_sub_20a60, belonging to D:\Dev\Projects\DarkReign\Parse_it.c.
 * Parses `char` scalar and array declarations (with optional initializers) into parser->symbols.
 */
extern "C" int __fastcall ParseIt_ParseCharDecl(ParseItParser *parser, int tokenCount,
                                                int *tokenInts, double *tokenValues,
                                                ParseItToken *tokens, int *tokenTypes) {
    ParseItSymbol *sym;
    (void)tokenValues;
    (void)tokenTypes;

    if (memcmp(tokens[1], DR_STR(g_parseItCharAssignOp, "="), 2) == 0) {
        sym = createSymbol(4, tokens[0]);
        sym->intValue = (unsigned char)tokens[3][0];
    } else if (tokenCount == 1) {
        sym = createSymbol(4, tokens[0]);
    } else if (memcmp(tokens[1], DR_STR(g_parseItCharArrayOpen, "["), 2) == 0 && tokenCount == 4) {
        sym = createSymbol(10, tokens[0]);
        sym->stringValue = (char *)Game_Allocate(tokenInts[2]);
        sym->intValue = tokenInts[2];
    } else if (memcmp(tokens[1], DR_STR(g_parseItCharArrayInitOpen, "["), 2) == 0 && tokenCount == 6) {
        sym = createSymbol(10, tokens[0]);
        sym->stringValue = (char *)Game_Allocate(tokenInts[2]);
        sym->intValue = tokenInts[2];
        strncpy(sym->stringValue, &tokens[5][1], strlen(tokens[5]) - 2);
        sym->stringValue[strlen(tokens[5]) - 2] = '\0';
    } else {
        return -1;
    }

    sym->next = parser->symbols;
    parser->symbols = sym;
    parser->symbolCount++;
    return 0;
}
