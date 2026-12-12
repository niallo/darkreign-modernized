// GOG 2.1.0.46 DKREIGN.EXE RVA [0x228f0, 0x22962) (114 B), Parseit.c.
// Queue/existing binding: @ParseIt_GetArrayCount@12 (legacy alias @provisional_sub_228f0@12).
#include <string.h>

// Layout shared with parse_it_lookup_record_field.cpp.
struct ParseRecord;
struct ParseItSymbol {
    int type;
    char *name;
    char *stringValue;
    int intValue;
    double doubleValue;
    ParseRecord *record;
    int arrayCount;
    int unused20;
    ParseItSymbol *next;
};

struct ParseItParser {
    int symbolCount;
    ParseItSymbol *symbols;
};

// Fastcall, stack status pointer, callee pops four bytes.
// Search compares names without type/range validation.
extern "C" int __fastcall ParseIt_GetArrayCount(ParseItParser *parser,
                                                const char *name, int *status)
{
    ParseItSymbol *symbol = parser->symbols;
    int found = 0;
    while (symbol && !found) {
        found = strcmp(name, symbol->name) == 0;
        if (!found) symbol = symbol->next;
    }
    if (!symbol) {
        *status = -1;
        return -1;
    }
    *status = 0;
    return symbol->arrayCount;
}
