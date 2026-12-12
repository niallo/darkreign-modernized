// GOG 2.1.0.46 DKREIGN.EXE RVA [0xd2610, 0xd27b9) (425 bytes).
// Provisional queue symbol: provisional_sub_d2610 (Orders.c routine at 0xd2610).
// Semantic name Orders_QueueSelfDestruct is provisional (queues 0-byte command kind
// 46 / 0x2e = "QSELFDESTRUCT" in retail order-name table 0x1fbc48 for selected units; observed callers at 0xbacf9 and 0xbcf00 in
// Igievnt.c pass the current team and selected-unit list when flag 25 is set).
// Reuses the established Orders.c FileRecord free pool, output chain, and
// selected-units UnitList owner. Retail initializes allocated FileRecord fields
// before testing for null; this source depends on pinned VC 4.2 preserving
// those stores and subsequent null checks (null allocation is UB in standard
// C++). Other compilers/profiles require separate verification.

#include "orders_payload_views.h"
#include "retail_strings.h"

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

extern "C" void __fastcall Orders_QueueSelfDestruct(unsigned owner, UnitList *selectedunits)
{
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

    FileRecord *record = allocateOrderRecord(46, 0, (unsigned char)owner);
    if (record) {
        appendOrderRecord(record);
    }
}
