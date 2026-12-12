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
double __fastcall ParseIt_EvalExpr(ParseItParser *parser, int startIndex, int endIndex,
                                   int *tokenTypes, double *tokenValues,
                                   ParseItToken *tokens, int *tokenInts,
                                   int *outIsInt, int *outIntValue, int *outError);
}

/*
 * Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0x20d00..0x20ea1 (417 bytes),
 * provisional_sub_20d00, belonging to D:\Dev\Projects\DarkReign\Parse_it.c.
 */
extern "C" int __fastcall ParseIt_AssignSymbol(ParseItParser *parser, const char *name,
                                               int tokenCount, int *tokenTypes,
                                               double *tokenValues, ParseItToken *tokens,
                                               int *tokenInts) {
    int evalError = 0;
    int isInt;
    ParseItSymbol *sym = parser->symbols;
    int found;

    while (sym != 0) {
        found = (strcmp(name, sym->name) == 0);
        if (!found) {
            sym = sym->next;
        }
        if (found) {
            break;
        }
    }

    if (sym == 0) {
        return -2;
    }

    switch (sym->type) {
    case 1:
        sym->doubleValue = ParseIt_EvalExpr(parser, 1, tokenCount - 1, tokenTypes,
                                            tokenValues, tokens, tokenInts,
                                            &isInt, &sym->intValue, &evalError);
        break;
    case 2:
        sym->doubleValue = ParseIt_EvalExpr(parser, 1, tokenCount - 1, tokenTypes,
                                            tokenValues, tokens, tokenInts,
                                            &isInt, &sym->intValue, &evalError);
        break;
    case 3:
        sym->doubleValue = ParseIt_EvalExpr(parser, 1, tokenCount - 1, tokenTypes,
                                            tokenValues, tokens, tokenInts,
                                            &isInt, &sym->intValue, &evalError);
        break;
    case 4:
        sym->intValue = (unsigned char)tokens[2][0];
        break;
    case 10:
        strncpy(sym->stringValue, &tokens[1][1], strlen(tokens[1]) - 2);
        sym->stringValue[strlen(tokens[1]) - 2] = '\0';
        break;
    default:
        evalError = -1;
        break;
    }

    return evalError;
}
