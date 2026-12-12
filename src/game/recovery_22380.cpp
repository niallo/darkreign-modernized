// Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x22380 (52 bytes)
// Existing binding: @ParseIt_FreeFieldList@4

struct ParseItField {
    int reserved0;
    void *text;
    int reserved1;
    ParseItField *next;
};

extern "C" void __fastcall Game_FreeSlot(void **slot);

extern "C" void __fastcall ParseIt_FreeFieldList(ParseItField *field) {
    if (field != 0) {
        ParseIt_FreeFieldList(field->next);
        if (field->text != 0) {
            Game_FreeSlot(&field->text);
        }
        Game_FreeSlot((void **)&field);
    }
}
