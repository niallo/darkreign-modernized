// GOG 2.1.0.46 DKREIGN.EXE RVA [0xd1600, 0xd177b) (379 bytes).
// Provisional queue symbol: provisional_sub_d1600 (Orders.c routine at 0xd1600).
// Enqueues opcode 12 (0x0c, QGLOBALCLEAR) for a global trail index, then
// iterates the optional TrailList to enqueue opcode 11 (0x0b, QGLOBALADDWAYPOINT)
// for each waypoint. Reuses the established Orders.c FileRecord free pool and
// output chain. Retail initializes allocated FileRecord fields before testing
// for null; this source depends on pinned VC 4.2 preserving those stores/tests.
// Other compilers/profiles require separate review.

#include "orders_payload_views.h"
#include "retail_strings.h"

enum {
    TACTICS_GLOBALTRAILS = 30
};

struct TrailWaypoint {
    int kind;
    int param;
    int x;
    int y;
    TrailWaypoint *next;
    TrailWaypoint *previous;
};

struct TrailList {
    TrailWaypoint *head;
    TrailWaypoint *tail;
};

struct OrdersGlobalTrailClearPayload {
    unsigned char trailnum;
};

struct OrdersGlobalTrailWaypointPayload {
    unsigned char trailnum;
    unsigned char kind;
    short param;
    short x;
    short y;
};

extern "C" {
extern const char g_ordersGlobalTrailWaypointsMinCondition[];
extern const char g_ordersGlobalTrailWaypointsMinFile[];
extern const char g_ordersGlobalTrailWaypointsMaxCondition[];
extern const char g_ordersGlobalTrailWaypointsMaxFile[];
}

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

extern "C" void __fastcall Orders_QueueGlobalTrailWaypoints(unsigned owner, int trailnum, const TrailList *trail)
{
    if (trailnum < 0) {
        DR_ASSERT_FILE_AT(
            2600,
            g_ordersGlobalTrailWaypointsMinFile,
            "D:\\Dev\\Projects\\DarkReign\\Orders.c",
            g_ordersGlobalTrailWaypointsMinCondition,
            "trailnum >= 0");
    }
    if (trailnum >= TACTICS_GLOBALTRAILS) {
        DR_ASSERT_FILE_AT(
            2601,
            g_ordersGlobalTrailWaypointsMaxFile,
            "D:\\Dev\\Projects\\DarkReign\\Orders.c",
            g_ordersGlobalTrailWaypointsMaxCondition,
            "trailnum < TACTICS_GLOBALTRAILS");
    }

    FileRecord *clearRecord = allocateOrderRecord(12, 1, (unsigned char)owner);
    if (clearRecord) {
        ORDERS_PAYLOAD(OrdersGlobalTrailClearPayload, clearRecord).trailnum = (unsigned char)trailnum;
        appendOrderRecord(clearRecord);
    }

    if (trail) {
        for (TrailWaypoint *waypoint = trail->head; waypoint; waypoint = waypoint->next) {
            int y = waypoint->y;
            int x = waypoint->x;
            int param = waypoint->param;
            int kind = waypoint->kind;
            FileRecord *waypointRecord = allocateOrderRecord(11, 8, (unsigned char)owner);
            if (waypointRecord) {
                ORDERS_PAYLOAD(OrdersGlobalTrailWaypointPayload, waypointRecord).trailnum = (unsigned char)trailnum;
                ORDERS_PAYLOAD(OrdersGlobalTrailWaypointPayload, waypointRecord).kind = (unsigned char)kind;
                ORDERS_PAYLOAD(OrdersGlobalTrailWaypointPayload, waypointRecord).param = (short)param;
                ORDERS_PAYLOAD(OrdersGlobalTrailWaypointPayload, waypointRecord).x = (short)x;
                ORDERS_PAYLOAD(OrdersGlobalTrailWaypointPayload, waypointRecord).y = (short)y;
                appendOrderRecord(waypointRecord);
            }
        }
    }
}
