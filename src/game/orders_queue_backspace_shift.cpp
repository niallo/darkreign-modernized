// GOG 2.1.0.46 DKREIGN.EXE RVA 0xd69c0..0xd6a49 (137 bytes), Orders.c.
// Existing config/bindings.json symbol: @Orders_QueueBackspaceShift@16.
// Enqueues order opcode 0x47 (71 = "QFLAGMAP" in the retail Orders.c
// order-name pointer table at RVA 0x1fbc48, entry 71) with an 8-byte
// OrdersValueXY payload (flag/value + tile x, y).
// Retail writes record fields before testing allocation success; this source
// relies on pinned VC4.2 (vc42-squad) preserving those stores and subsequent
// null test. Allocation failure is UB in C++ and other compilers/profiles
// require separate verification.

#include "orders_payload_views.h"

static const unsigned char ORDER_FLAG_MAP = 0x47;

static inline FileRecord *allocateOrderRecord(unsigned char kind,
                                              unsigned char payloadSize,
                                              unsigned char team)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    } else {
        record = static_cast<FileRecord *>(Game_Allocate(sizeof(FileRecord)));
    }
    record->next = 0;
    record->kind = kind;
    record->payloadSize = payloadSize;
    record->flags = team;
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

extern "C" void __fastcall Orders_QueueBackspaceShift(unsigned team,
                                                      int flagValue,
                                                      int x,
                                                      int y)
{
    FileRecord *record = allocateOrderRecord(ORDER_FLAG_MAP,
                                             sizeof(OrdersValueXY),
                                             static_cast<unsigned char>(team));
    if (record) {
        ORDERS_PAYLOAD(OrdersValueXY, record).value = flagValue;
        ORDERS_PAYLOAD(OrdersValueXY, record).x = static_cast<short>(x);
        ORDERS_PAYLOAD(OrdersValueXY, record).y = static_cast<short>(y);
        appendOrderRecord(record);
    }
}
