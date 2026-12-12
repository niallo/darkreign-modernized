#include <string.h>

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
 * Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0x22650..0x226e4 (148 bytes),
 * previously bound as @shell_copy_string_22650@16, belonging to
 * D:\Dev\Projects\DarkReign\Parse_it.c.
 */
extern "C" char *__fastcall ParseIt_LookupString(ParseItParser *parser,
                                                 const char *name,
                                                 int *status,
                                                 char *outBuf) {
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
    return strcpy(outBuf, symbol->stringValue);
}
