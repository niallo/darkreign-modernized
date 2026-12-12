// Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x223c0 (96 bytes)
// Existing binding: @ParseIt_FreeRecordList@4

struct ParseItField {
    int reserved0;
    void *text;
    int reserved1;
    ParseItField *next;
};

struct ParseItRecord {
    void *name;
    int reserved0;
    ParseItField *fields;
    ParseItRecord *next;
};

extern "C" {
    void __fastcall Game_FreeSlot(void **slot);
    void __fastcall ParseIt_FreeFieldList(ParseItField *field);
}

extern "C" void __fastcall ParseIt_FreeRecordList(ParseItRecord *record) {
    if (record != 0) {
        ParseIt_FreeRecordList(record->next);
        if (record->name != 0) {
            Game_FreeSlot(&record->name);
        }
        if (record->fields != 0) {
            ParseItField *field = record->fields;
            ParseIt_FreeFieldList(field->next);
            if (field->text != 0) {
                Game_FreeSlot(&field->text);
            }
            Game_FreeSlot((void **)&field);
        }
        Game_FreeSlot((void **)&record);
    }
}
