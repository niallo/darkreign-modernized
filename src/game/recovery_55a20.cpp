/*
 * Clean-room reconstruction of RVA 0x55a20 (74 B, queue provisional_sub_55a20)
 * Target: GOG 2.1.0.46 DKREIGN.EXE
 */

struct BlipCreateRecord {
    int reserved[6];
    BlipCreateRecord *prev;
    BlipCreateRecord *next;
};

extern "C" {
extern BlipCreateRecord *blipRecordCreateHead;
void __fastcall Game_FreeSlot(void **slot);
}

extern "C" void __fastcall Blip_DestroyCreateRecord(BlipCreateRecord *record)
{
    if (record->prev) {
        record->prev->next = record->next;
    }
    if (record->next) {
        record->next->prev = record->prev;
    }
    if (record == blipRecordCreateHead) {
        blipRecordCreateHead = record->next;
    }
    Game_FreeSlot((void **)&record);
}
