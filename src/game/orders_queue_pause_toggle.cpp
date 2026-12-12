// GOG 2.1.0.46 DKREIGN.EXE RVA [0xd6830, 0xd68a2) (114 B), Orders.c.
// Queue/existing binding: @Orders_QueuePauseToggle@0.
#include "orders_payload_views.h"

extern "C" {
extern int g_viewTeam;
}

// RVA 0xd6830. Retail's write-before-null-check relies on pinned VC4.2,
// as in the shared Orders enqueuers; no allocator failure recovery is added.
extern "C" void __fastcall Orders_QueuePauseToggle()
{
    FileRecord *record;
    int owner = g_viewTeam;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    } else {
        record = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    }
    record->next = 0;
    record->kind = 66;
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
