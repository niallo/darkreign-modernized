#include <string.h>

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x20980, 0x209d9) (89 bytes),
// belonging to D:\Dev\Projects\DarkReign\Parse_it.c.
// Descriptive name inferred from caller at RVA 0x20719 and ParseRecord layout.
struct ParseField;

struct ParseRecord {
    char *name;
    int size;
    ParseField *fields;
    ParseRecord *next;
};

extern "C" void *__fastcall Game_Allocate(unsigned size);

extern "C" ParseRecord *__fastcall ParseIt_CreateRecord(const char *name) {
    ParseRecord *record = (ParseRecord *)Game_Allocate(sizeof(ParseRecord));
    char *copy = (char *)Game_Allocate(strlen(name) + 1);
    strcpy(copy, name);
    record->name = copy;
    record->size = 0;
    record->fields = 0;
    record->next = 0;
    return record;
}
