// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0xd41f0,0xd4274).
// Queue label is descriptive; original spelling is unknown.
#include "orders_payload_views.h"

extern "C" int __fastcall Orders_TryBeginSnapshot(void);
extern "C" unsigned __fastcall Orders_GetSnapshotValue(void);

extern "C" void __fastcall Orders_EnqueueValidatedByteCommand(unsigned owner)
{
    if (!Orders_TryBeginSnapshot())
        return;
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    } else {
        record = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    }
    // Retail writes before the null test. Pinned VC4.2 preserves this sequence;
    // a returning null allocator faults on initialization, not a clean exit.
    record->next = 0;
    record->kind = 0x17;
    record->payloadSize = 4;
    record->flags = (unsigned char)owner;
    if (record) {
        ORDERS_PAYLOAD(unsigned, record) = Orders_GetSnapshotValue();
        record->next = 0;
        if (!g_fileRecordChain1.tail) {
            g_fileRecordChain1.head = record;
        } else {
            g_fileRecordChain1.tail->next = record;
            record = g_fileRecordChain1.tail->next;
        }
        g_fileRecordChain1.tail = record;
        ++g_fileRecordChain1.count;
    }
}
