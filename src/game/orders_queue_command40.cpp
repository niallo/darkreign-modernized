// GOG 2.1.0.46 DKREIGN.EXE RVA [0xd4b60, 0xd4be9) (137 bytes).
// Semantic name Orders_QueueCommand40 (queue provenance: provisional_sub_d4b60).
// Allocates a FileRecord (kind 0x28 = 40, payloadSize 8, owner/flags = team)
// from g_fileRecordFreeList or Game_Allocate, stores value and tile coordinates
// (x, y) in its 8-byte payload, and appends it to g_fileRecordChain1.
// Retail initializes allocated FileRecord fields before testing for null; this
// source depends on pinned VC 4.2 preserving those stores/tests. Other
// compilers/profiles require separate review.

#include "orders_payload_views.h"

namespace Orders_QueueCommand40_Unit {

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

extern "C" void __fastcall Orders_QueueCommand40(int team, int value, int x, int y)
{
    FileRecord *record = allocateOrderRecord(40, 8, static_cast<unsigned>(team));
    if (record) {
        ORDERS_PAYLOAD(OrdersValueXY, record).value = value;
        ORDERS_PAYLOAD(OrdersValueXY, record).x = static_cast<short>(x);
        ORDERS_PAYLOAD(OrdersValueXY, record).y = static_cast<short>(y);
        appendOrderRecord(record);
    }
}

}
