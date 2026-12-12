// GOG 2.1.0.46 DKREIGN.EXE RVA [0xd5290, 0xd5321) (145 bytes).
// Provisional queue symbol: provisional_sub_d5290 (Orders.c routine at 0xd5290).
// Orders_EnqueueCommand51 is an inferred descriptive name, not an original.
// Reuses the established Orders.c FileRecord free pool and output chain to
// enqueue a 12-byte payload command record with kind 51 (0x33).
// Retail initializes allocated FileRecord header fields before testing for null;
// this source depends on pinned VC 4.2 preserving those stores and test. Other
// compilers/profiles require separate verification.

#include "orders_payload_views.h"

struct OrdersCommand51Payload {
    unsigned firstValue;
    unsigned secondValue;
    short x;
    short y;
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

extern "C" void __fastcall Orders_EnqueueCommand51(
    unsigned owner,
    unsigned firstValue,
    unsigned secondValue,
    int x,
    int y)
{
    FileRecord *record = allocateOrderRecord(0x33, sizeof(OrdersCommand51Payload), (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(OrdersCommand51Payload, record).firstValue = firstValue;
        ORDERS_PAYLOAD(OrdersCommand51Payload, record).secondValue = secondValue;
        ORDERS_PAYLOAD(OrdersCommand51Payload, record).x = (short)x;
        ORDERS_PAYLOAD(OrdersCommand51Payload, record).y = (short)y;
        appendOrderRecord(record);
    }
}
