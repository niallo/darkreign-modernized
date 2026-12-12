// GOG 2.1.0.46 DKREIGN.EXE RVA [0xd4280, 0xd4309) (137 bytes).
// Semantic name Orders_QueueRelationship (queue provenance: provisional_sub_d4280).
// Allocates a FileRecord (kind 0x18 = 24, payloadSize 2, owner/flags = team)
// from g_fileRecordFreeList or Game_Allocate, stores targetTeam and relationship
// (1, 2, or 4) in its 2-byte payload, and appends it to g_fileRecordChain1.
// Counterpart to Orders_ApplyRelationship (0xcfa00).
// Retail initializes allocated FileRecord fields before testing for null; this
// source depends on pinned VC 4.2 preserving those stores/tests. Other
// compilers/profiles require separate review.

#include "orders_payload_views.h"

namespace Orders_QueueRelationship_Unit {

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

extern "C" void __fastcall Orders_QueueRelationship(int team, int targetTeam, int relationship)
{
    FileRecord *record = allocateOrderRecord(24, 2, static_cast<unsigned>(team));
    if (record) {
        ORDERS_PAYLOAD(OrdersBytePair, record).first = static_cast<unsigned char>(targetTeam);
        ORDERS_PAYLOAD(OrdersBytePair, record).second = static_cast<unsigned char>(relationship);
        appendOrderRecord(record);
    }
}

}
