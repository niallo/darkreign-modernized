// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0x55ec0,0x55f26).
// Provisional name and int output types: caller 0xbd46d supplies two locals,
// then tests EAX and reads both 32-bit outputs. Original names remain unknown.
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern char retail_source_path_001db4a0[], retail_source_path_001db4c8[];
extern char blipOutputXCondition[], blipOutputYCondition[];
extern int blipRecordCreateX, blipRecordCreateY;
int __fastcall provisional_sub_55ec0(int *x, int *y) {
    if (!x) Game_Assert(379, retail_source_path_001db4a0, blipOutputXCondition);
    if (!y) Game_Assert(380, retail_source_path_001db4c8, blipOutputYCondition);
    if (blipRecordCreateX != -1 && blipRecordCreateY != -1) {
        *x = blipRecordCreateX;
        *y = blipRecordCreateY;
        return 1;
    }
    return 0;
}
}

// Layouts copied from the existing source owners src/blip_create.cpp and
// src/blip_definition_create.cpp; no shared owner header currently exists.
// Provisional layouts and name, inferred from GOG 2.1.0.46 RVA 0x55ce0.
// Only the accessed offsets are established; original names remain unknown.
struct ProvisionalDefinition {
    int mode;
    int unknown04;
    int initial;
    int rate;
    int count;
};
struct ProvisionalBlip {
    ProvisionalDefinition *definition;
    unsigned char expired;
    float value;
    int x, y, count;
    ProvisionalBlip *previous, *next;
};

struct BlipNode55ae0 {
    int form;
    int field04;
    int field08;
    int field0c;
    int field10;
    BlipNode55ae0 *next;
};

extern "C" {
void __fastcall Game_FreeSlot(void *slot);
extern ProvisionalBlip *blipRecordCreateHead;
extern BlipNode55ae0 *provisional_blip_head;
// Provisional name; shutdown caller at RVA 0xe58c supplies no arguments.
void __fastcall provisional_sub_55f30() {
    ProvisionalBlip *record = blipRecordCreateHead;
    blipRecordCreateHead = 0;
    while (record) {
        ProvisionalBlip *old = record;
        record = record->next;
        Game_FreeSlot(&old);
    }
    BlipNode55ae0 *definition = provisional_blip_head;
    provisional_blip_head = 0;
    while (definition) {
        BlipNode55ae0 *old = definition;
        definition = definition->next;
        Game_FreeSlot(&old);
    }
    blipRecordCreateX = -1;
    blipRecordCreateY = -1;
}
}
