#include <string.h>
#include "retail_strings.h"

/*
 * Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x20150, 0x2033d) (493 bytes),
 * belonging to D:\Dev\Projects\DarkReign\Parse_it.c.
 * Struct layouts match src/parse_it_20980.cpp, src/parse_it_parse_define.cpp,
 * and src/parse_it_lookup_record_field.cpp.
 */
struct ParseField;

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
    int unused1c;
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
extern const char g_parseItTokenInt[];
extern const char g_parseItTokenFloat[];
extern const char g_parseItTokenDouble[];
extern const char g_parseItTokenChar[];
extern const char g_parseItTokenStruct[];
extern const char g_parseItTokenDefine[];
extern const char g_parseItTokenInclude[];
extern const char g_parseItTokenIf[];
extern const char g_parseItTokenElse[];
extern const char g_parseItTokenFor[];
extern const char g_parseItTokenOpenBrace[];
}

extern "C" int __fastcall ParseIt_ClassifyToken(ParseItParser *parser, const char *token) {
    if (memcmp(token, DR_STR(g_parseItTokenInt, "int"), 4) == 0) {
        return 1;
    }
    if (memcmp(token, DR_STR(g_parseItTokenFloat, "float"), 6) == 0) {
        return 2;
    }
    if (memcmp(token, DR_STR(g_parseItTokenDouble, "double"), 7) == 0) {
        return 3;
    }
    if (memcmp(token, DR_STR(g_parseItTokenChar, "char"), 5) == 0) {
        return 4;
    }
    if (memcmp(token, DR_STR(g_parseItTokenStruct, "struct"), 7) == 0) {
        return 5;
    }
    if (memcmp(token, DR_STR(g_parseItTokenDefine, "#define"), 8) == 0) {
        return 7;
    }
    if (memcmp(token, DR_STR(g_parseItTokenInclude, "#include"), 9) == 0) {
        return 16;
    }
    if (memcmp(token, DR_STR(g_parseItTokenIf, "if"), 3) == 0) {
        return 11;
    }
    if (memcmp(token, DR_STR(g_parseItTokenElse, "else"), 5) == 0) {
        return 14;
    }
    if (memcmp(token, DR_STR(g_parseItTokenFor, "for"), 4) == 0) {
        return 12;
    }
    if (memcmp(token, DR_STR(g_parseItTokenOpenBrace, "{"), 2) == 0) {
        return 13;
    }

    ParseRecord *record = parser->records;
    int found;
    do {
        if (!record) {
            break;
        }
        found = strcmp(token, record->name) == 0;
        if (!found) {
            record = record->next;
        }
    } while (!found);
    if (record) {
        return 8;
    }

    ParseItSymbol *symbol = parser->symbols;
    do {
        if (!symbol) {
            break;
        }
        found = strcmp(token, symbol->name) == 0;
        if (!found) {
            symbol = symbol->next;
        }
    } while (!found);
    if (symbol) {
        return 9;
    }
    return -3;
}
