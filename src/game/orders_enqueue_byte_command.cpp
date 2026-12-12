// GOG 2.1.0.46 DKREIGN.EXE RVA 0xd6120, 110 bytes.
// Orders_EnqueueByteCommand is an inferred descriptive name, not an original.
#include "orders_payload_views.h"

extern "C" void __fastcall Orders_EnqueueByteCommand(unsigned owner)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    } else {
        record = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    }
    // Retail writes before checking for null. This relies on pinned VC4.2
    // preserving the null-path stores and test; other profiles need review.
    record->next = 0;
    record->kind = 42;
    record->payloadSize = 0;
    record->flags = (unsigned char)owner;
    if (record) {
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
