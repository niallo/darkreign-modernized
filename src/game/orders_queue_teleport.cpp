// GOG 2.1.0.46 DKREIGN.EXE [0xd3870, 0xd3912) (162 bytes)
// Provisional queue symbol: @provisional_sub_d3870@16
// Orders.c QTELEPORT (opcode 20 / 0x14 in retail order-name table at
// RVA 0x1fbc48, entry 20 at 0x1fbc98 -> "QTELEPORT" at 0x1fbe94).
//
// Retail initializes allocated FileRecord fields before testing the pointer
// for null. This reconstruction relies on the pinned VC4.2 compiler profile
// preserving those stores and the subsequent null check; other compilers or
// profiles require separate verification.

#include "orders_payload_views.h"
#include "retail_strings.h"

extern "C" {
extern const char g_ordersBuildingIdValidAssert[]; // RVA 0x1fc9c0: "buildingid != -1"
extern const char g_ordersQueueTeleportAssertFile[];   // RVA 0x1fc9d4: "D:\\Dev\\Projects\\DarkReign\\Orders.c"
}

namespace {

static inline FileRecord *allocateRecord(unsigned char kind,
                                         unsigned char payloadSize,
                                         unsigned char owner)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = record->next;
    } else {
        record = static_cast<FileRecord *>(Game_Allocate(sizeof(FileRecord)));
    }
    record->next = 0;
    record->kind = kind;
    record->payloadSize = payloadSize;
    record->flags = owner;
    return record;
}

static inline void appendRecord(FileRecord *record)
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

} // namespace

extern "C" void __fastcall Orders_QueueTeleport(unsigned owner,
                                                int buildingId,
                                                int x,
                                                int y)
{
    if (buildingId == -1) {
        DR_ASSERT_FILE_AT(3061,
                          g_ordersQueueTeleportAssertFile,
                          "D:\\Dev\\Projects\\DarkReign\\Orders.c",
                          g_ordersBuildingIdValidAssert,
                          "buildingid != -1");
    }

    FileRecord *record = allocateRecord(20, sizeof(OrdersValueXY),
                                        static_cast<unsigned char>(owner));
    if (record) {
        ORDERS_PAYLOAD(OrdersValueXY, record).value = buildingId;
        ORDERS_PAYLOAD(OrdersValueXY, record).x = static_cast<short>(x);
        ORDERS_PAYLOAD(OrdersValueXY, record).y = static_cast<short>(y);
        appendRecord(record);
    }
}
