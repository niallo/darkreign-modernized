#include <string.h>

extern "C" void *__fastcall Game_Allocate(int size);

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

/*
 * Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0x226f0..0x22796 (166 bytes),
 * queue symbol provisional_sub_226f0, belonging to
 * D:\Dev\Projects\DarkReign\Parse_it.c.
 */
extern "C" char *__fastcall ParseIt_DupString(ParseItParser *parser,
                                              const char *name,
                                              int *status) {
    ParseItSymbol *symbol = parser->symbols;
    int found;

    do {
        if (symbol == 0) {
            break;
        }
        found = (strcmp(name, symbol->name) == 0);
        if (!found) {
            symbol = symbol->next;
        }
    } while (!found);

    if (symbol == 0) {
        *status = -1;
        return 0;
    }

    *status = 0;
    char *copy = (char *)Game_Allocate(strlen(symbol->stringValue));
    return strcpy(copy, symbol->stringValue);
}
