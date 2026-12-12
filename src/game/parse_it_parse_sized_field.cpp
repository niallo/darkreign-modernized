#include <string.h>
#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x21610, 0x216de) (206 bytes),
// belonging to D:\Dev\Projects\DarkReign\Parse_it.c.
// Direct caller: ParseIt_ParseField at RVA 0x214ad (src/parse_it.cpp).
// Shared ParseField / ParseRecord layouts match src/parse_it.cpp.

typedef char ParseItToken[80];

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

extern "C" {
extern const char g_parseItTerminator[];
void *__fastcall Game_Allocate(unsigned size);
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

static inline void appendField(ParseRecord *record, ParseField *field, int size) {
    record->size += size;
    field->size = size;
    if (!record->fields) {
        record->fields = field;
    } else {
        ParseField *tail = record->fields;
        while (tail->next)
            tail = tail->next;
        tail->next = field;
    }
}

static inline void skipToTerminator(int *index, ParseItToken *tokens) {
    while (memcmp(tokens[(*index)++], DR_STR(g_parseItTerminator, ";"), 2) != 0) {}
}

extern "C" void __fastcall ParseIt_ParseSizedField(ParseRecord *record, int *index,
                                                   int count, ParseItToken *tokens,
                                                   int kind, int size) {
    (void)count;
    appendField(record, newField(kind, tokens[*index + 1]), size);
    skipToTerminator(index, tokens);
}
