// GOG 2.1.0.46 DKREIGN.EXE RVA [0xd4160, 0xd41e9) (137 bytes).
// @Orders_GiveMoney@12: allocates a FileRecord (kind 0x16 = 22, payloadSize 8,
// owner/flags = fromTeam) from g_fileRecordFreeList or Game_Allocate, stores
// toTeam and amount in its 8-byte payload, and appends it to g_fileRecordChain1.
// Retail initializes allocated FileRecord fields before testing for null; this
// source depends on pinned VC 4.2 preserving those stores/tests. Other
// compilers/profiles require separate review.

#include "orders_payload_views.h"

namespace Orders_GiveMoney_Unit {

struct OrdersGiveMoneyPayload {
    unsigned char toTeam;
    int amount;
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

extern "C" void __fastcall Orders_GiveMoney(int fromTeam, int toTeam, int amount)
{
    FileRecord *record = allocateOrderRecord(22, 8, static_cast<unsigned>(fromTeam));
    if (record) {
        ORDERS_PAYLOAD(OrdersGiveMoneyPayload, record).toTeam = static_cast<unsigned char>(toTeam);
        ORDERS_PAYLOAD(OrdersGiveMoneyPayload, record).amount = amount;
        appendOrderRecord(record);
    }
}

}
