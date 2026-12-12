// GOG 2.1.0.46 DKREIGN.EXE RVA [0xd14d0, 0xd1551) (129 bytes).
// Orders.c routine at 0xd14d0 (symbol @Orders_QueueGlobalClear@8).
// Enqueues opcode 12 (0x0c, QGLOBALCLEAR) with a 1-byte global trail index
// payload, reusing the established Orders.c FileRecord free pool and output
// chain. Retail initializes allocated FileRecord fields before testing for
// null; this source depends on pinned VC 4.2 preserving those stores/tests.
// Other compilers/profiles require separate review.

#include "orders_payload_views.h"

struct OrdersGlobalTrailClearPayload {
    unsigned char trailnum;
};

static inline FileRecord *allocateOrderRecord(unsigned char kind, unsigned char payloadSize, unsigned char owner)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    } else {
        record = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    }
    record->next = 0;
    record->kind = kind;
    record->payloadSize = payloadSize;
    record->flags = owner;
    return record;
}

static inline void appendOrderRecord(FileRecord *record)
{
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

extern "C" void __fastcall Orders_QueueGlobalClear(unsigned owner, int trailnum)
{
    FileRecord *clearRecord = allocateOrderRecord(12, 1, (unsigned char)owner);
    if (clearRecord) {
        ORDERS_PAYLOAD(OrdersGlobalTrailClearPayload, clearRecord).trailnum = (unsigned char)trailnum;
        appendOrderRecord(clearRecord);
    }
}
