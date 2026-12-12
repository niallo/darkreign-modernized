// LP64 override for src/parse_it_lookup_record_field.cpp (ParseIt_LookupRecordField, RVA 0x1f020).
// Fixes ParseRecord::name to be `char *` (8 bytes on LP64, not `int`) so `size` (+8)
// and `fields` (+16) match ParseIt_CreateRecord and ParseIt_ParseRecordArray.

#include <string.h>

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
    int unused1c;
    int unused20;
    ParseItSymbol *next;
};
struct ParseItParser {
    int symbolCount;
    ParseItSymbol *symbols;
};
typedef char ParseItToken[80];
typedef int (__fastcall *ClassifyChar)(char);
extern "C" {
void *__fastcall Game_Allocate(unsigned);
void __fastcall Game_FreeSlot(void *);
void __fastcall ParseIt_Normalize(char **, ClassifyChar);
int __fastcall ParseIt_ClassifyChar(char);
void __fastcall ParseIt_Tokenize(const char *, int *, int *, double *, ParseItToken *, int *);
}

extern "C" char *__fastcall ParseIt_LookupRecordField(ParseItParser *parser, const char *key) {
    char *text = (char *)Game_Allocate((unsigned)strlen(key) + 1);
    int tokenCount;
    int tokenInts[30];
    int tokenTypes[30];
    double tokenValues[30];
    ParseItToken tokens[30];
    strcpy(text, key);
    ParseIt_Normalize(&text, ParseIt_ClassifyChar);
    ParseIt_Tokenize(text, &tokenCount, tokenInts, tokenValues, tokens, tokenTypes);

    ParseItSymbol *symbol = parser->symbols;
    int found = 0;
    while (symbol && !found) {
        found = strcmp(tokens[0], symbol->name) == 0;
        if (!found)
            symbol = symbol->next;
    }
    if (!symbol || !symbol->record) {
        Game_FreeSlot(&text);
        return 0;
    }
    unsigned offset = (unsigned)symbol->record->size * (unsigned)tokenInts[2];
    ParseField *field = symbol->record->fields;
    found = 0;
    while (field && !found) {
        found = strcmp(field->name, tokens[5]) == 0;
        if (!found) {
            offset += (unsigned)field->size;
            field = field->next;
        }
    }
    if (field) {
        Game_FreeSlot(&text);
        return symbol->stringValue + offset;
    }
    Game_FreeSlot(&text);
    return 0;
}
