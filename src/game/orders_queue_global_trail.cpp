// GOG 2.1.0.46 DKREIGN.EXE RVA [0xd1780, 0xd1988) (520 bytes).
// Provisional queue symbol: provisional_sub_d1780 (Orders.c routine at 0xd1780).
// Reuses the established Orders.c FileRecord free pool, output chain, and
// selected-units UnitList owner. Retail initializes allocated FileRecord fields
// before testing for null; this source depends on pinned VC 4.2 preserving
// those stores/tests. Other compilers/profiles require separate review.

#include "orders_payload_views.h"
#include "retail_strings.h"

enum {
    TACTICS_GLOBALTRAILS = 30
};

extern "C" {
extern const char g_ordersTrailMinCondition[];
extern const char g_ordersTrailMinFile[];
extern const char g_ordersTrailMaxCondition[];
extern const char g_ordersTrailMaxFile[];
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

extern "C" void __fastcall Orders_QueueGlobalTrail(unsigned owner, UnitList *selectedunits, int trailnum, int mode)
{
    if (trailnum < 0) {
        DR_ASSERT_FILE_AT(
            2628,
            g_ordersTrailMinFile,
            "D:\\Dev\\Projects\\DarkReign\\Orders.c",
            g_ordersTrailMinCondition,
            "trailnum >= 0");
    }
    if (trailnum >= TACTICS_GLOBALTRAILS) {
        DR_ASSERT_FILE_AT(
            2629,
            g_ordersTrailMaxFile,
            "D:\\Dev\\Projects\\DarkReign\\Orders.c",
            g_ordersTrailMaxCondition,
            "trailnum < TACTICS_GLOBALTRAILS");
    }
    if (!selectedunits) {
        DR_ASSERT_FILE_AT(
            177,
            ordersPath_1fc188,
            "D:\\Dev\\Projects\\DarkReign\\Orders.c",
            ordersCondition_1fc178,
            "selectedunits");
    }

    if (!UnitList_Equals(selectedunits, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, selectedunits);
        FileRecord *record = allocateOrderRecord(0, 0, (unsigned char)owner);
        if (record) {
            appendOrderRecord(record);
            if (g_fileRecordList0.head) {
                record = allocateOrderRecord(1, 12, (unsigned char)owner);
                if (record) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, record));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, record), &g_fileRecordList0);
                    appendOrderRecord(record);
                }
            }
        }
    }

    FileRecord *record = allocateOrderRecord(13, 2, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(OrdersBytePair, record).first = (unsigned char)trailnum;
        ORDERS_PAYLOAD(OrdersBytePair, record).second = (unsigned char)mode;
        appendOrderRecord(record);
        if (g_viewTeam == owner) {
            Gamemsg_Play(g_msgSfxPath);
        }
    }
}
