// GOG 2.1.0.46 DKREIGN.EXE RVA 0xd3f00..0xd3f9a (154 bytes), Orders.c.
// Provisional symbol: provisional_sub_d3f00.
// Enqueues order opcode 0x11 (17 = "QDISEMBARKBLD" in the retail Orders.c
// order-name pointer table at RVA 0x1fbc48, entry 17 at 0x1fbc8c -> 0x1fbe64)
// with an 8-byte payload carrying a mode byte and target building ID.
// Retail writes record fields before testing allocation success; this source
// relies on pinned VC4.2 (vc42-squad) preserving those stores and subsequent
// null test. Allocation failure is UB in C++ and other compilers/profiles
// require separate verification.

#include "orders_payload_views.h"
#include "retail_strings.h"

static const unsigned char ORDER_DISEMBARK_BUILDING = 0x11;

struct OrdersDisembarkPayload {
    unsigned char mode;
    int targetId;
};

extern "C" {
extern const char retail_source_path_001fca3c[];
extern const char g_ordersDisembarkBuildingIdAssert[];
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

extern "C" void __fastcall Orders_QueueDisembarkBuilding(unsigned team,
                                                         int buildId,
                                                         unsigned char mode)
{
    if (buildId == -1) {
        DR_ASSERT_FILE_AT(3168,
                          retail_source_path_001fca3c,
                          "D:\\Dev\\Projects\\DarkReign\\Orders.c",
                          g_ordersDisembarkBuildingIdAssert,
                          "buildid != -1");
    }

    FileRecord *record = allocateOrderRecord(ORDER_DISEMBARK_BUILDING,
                                             sizeof(OrdersDisembarkPayload),
                                             static_cast<unsigned char>(team));
    if (record) {
        ORDERS_PAYLOAD(OrdersDisembarkPayload, record).targetId = buildId;
        ORDERS_PAYLOAD(OrdersDisembarkPayload, record).mode = mode;
        appendOrderRecord(record);
    }
}
