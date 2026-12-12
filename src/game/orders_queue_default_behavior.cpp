// GOG 2.1.0.46 DKREIGN.EXE RVA [0xd67a0, 0xd6827) (135 bytes).
// Existing binding: @Orders_QueueDefaultBehavior@16 (Orders.c routine at 0xd67a0).
// Queues a 12-byte order record with kind 65 (0x41) carrying three default
// behavior parameters into g_fileRecordChain1, allocating from g_fileRecordFreeList
// or Game_Allocate(sizeof(FileRecord)).
// Retail initializes allocated FileRecord header fields before testing for null;
// this source depends on pinned VC 4.2 preserving those stores and null check.

#include "orders_payload_views.h"

namespace Orders_QueueDefaultBehavior_Unit {

struct DefaultBehaviorPayload {
    int behaviorA;
    int behaviorC;
    int behaviorB;
};

static inline FileRecord *allocateOrderRecord(unsigned kind, unsigned payloadSize, unsigned owner)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    } else {
        record = static_cast<FileRecord *>(Game_Allocate(sizeof(FileRecord)));
    }
    record->next = 0;
    record->kind = static_cast<unsigned char>(kind);
    record->payloadSize = static_cast<unsigned char>(payloadSize);
    record->flags = static_cast<unsigned char>(owner);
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

extern "C" void __fastcall Orders_QueueDefaultBehavior(int team, int behaviorA, int behaviorC, int behaviorB)
{
    FileRecord *record = allocateOrderRecord(65, sizeof(DefaultBehaviorPayload), static_cast<unsigned>(team));
    if (record) {
        ORDERS_PAYLOAD(DefaultBehaviorPayload, record).behaviorA = behaviorA;
        ORDERS_PAYLOAD(DefaultBehaviorPayload, record).behaviorC = behaviorC;
        ORDERS_PAYLOAD(DefaultBehaviorPayload, record).behaviorB = behaviorB;
        appendOrderRecord(record);
    }
}

}
