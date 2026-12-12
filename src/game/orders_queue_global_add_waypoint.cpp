// GOG 2.1.0.46 DKREIGN.EXE RVA [0xd1560, 0xd1600) (160 bytes).
// Orders.c enqueuer for opcode 11 (0x0b, QGLOBALADDWAYPOINT) immediately
// preceding Orders_QueueGlobalTrailWaypoints at 0xd1600 (src/game_d1600.cpp).
// Reuses the established Orders.c FileRecord free pool and output chain.
// Retail initializes allocated FileRecord fields before testing for null;
// this source depends on pinned VC 4.2 preserving those stores and null test.
// Other compilers/profiles require separate review.

#include "orders_payload_views.h"

struct OrdersGlobalTrailWaypointPayload {
    unsigned char trailnum;
    unsigned char kind;
    short param;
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

extern "C" void __fastcall Orders_QueueGlobalAddWaypoint(
    unsigned owner,
    int trailnum,
    int kind,
    int param,
    int x,
    int y)
{
    FileRecord *record = allocateOrderRecord(11, 8, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(OrdersGlobalTrailWaypointPayload, record).trailnum = (unsigned char)trailnum;
        ORDERS_PAYLOAD(OrdersGlobalTrailWaypointPayload, record).kind = (unsigned char)kind;
        ORDERS_PAYLOAD(OrdersGlobalTrailWaypointPayload, record).param = (short)param;
        ORDERS_PAYLOAD(OrdersGlobalTrailWaypointPayload, record).x = (short)x;
        ORDERS_PAYLOAD(OrdersGlobalTrailWaypointPayload, record).y = (short)y;
        appendOrderRecord(record);
    }
}
