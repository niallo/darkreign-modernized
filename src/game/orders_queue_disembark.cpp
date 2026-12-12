// GOG 2.1.0.46 DKREIGN.EXE RVA 0xd3e60..0xd3efa (154 bytes), Orders.c.
// Provisional symbol: provisional_sub_d3e60.
// Enqueues order opcode 0x10 (16 = "QDISEMBARK" in the retail Orders.c
// order-name pointer table at RVA 0x1fbc48, entry 16 at 0x1fbc88 -> 0x1fbe58)
// with an 8-byte payload carrying a mode byte and target unit ID.
// Retail writes record fields before testing allocation success; this source
// relies on pinned VC4.2 (vc42-squad) preserving those stores and subsequent
// null test. Allocation failure is UB in C++ and other compilers/profiles
// require separate verification.

#include "orders_payload_views.h"
#include "retail_strings.h"

static const unsigned char ORDER_DISEMBARK = 0x10;

struct OrdersDisembarkPayload {
    unsigned char mode;
    int targetId;
};

extern "C" {
extern const char retail_source_path_001fca08[];
extern const char g_ordersDisembarkUnitIdAssert[];
}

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

extern "C" void __fastcall Orders_QueueDisembark(unsigned team,
                                                 int unitId,
                                                 unsigned char mode)
{
    if (unitId == -1) {
        DR_ASSERT_FILE_AT(3147,
                          retail_source_path_001fca08,
                          "D:\\Dev\\Projects\\DarkReign\\Orders.c",
                          g_ordersDisembarkUnitIdAssert,
                          "unitid != -1");
    }

    FileRecord *record = allocateOrderRecord(ORDER_DISEMBARK,
                                             sizeof(OrdersDisembarkPayload),
                                             static_cast<unsigned char>(team));
    if (record) {
        ORDERS_PAYLOAD(OrdersDisembarkPayload, record).targetId = unitId;
        ORDERS_PAYLOAD(OrdersDisembarkPayload, record).mode = mode;
        appendOrderRecord(record);
    }
}
