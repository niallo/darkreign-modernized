// GOG 2.1.0.46 DKREIGN.EXE RVA [0xd4eb0, 0xd5059) (425 bytes).
// Provisional queue symbol: provisional_sub_d4eb0 (Orders.c routine at 0xd4eb0).
// Reuses the established Orders.c FileRecord free pool, output chain, and
// selected-units UnitList owner. Queues a zero-payload order record with kind
// 44 (0x2c) after synchronizing g_fileRecordList0 if selectedunits changed.
// Retail initializes allocated FileRecord fields before testing for null; this
// source depends on pinned VC 4.2 preserving those stores/tests. Other
// compilers/profiles require separate review.

#include "orders_payload_views.h"
#include "retail_strings.h"

namespace Orders_QueueCommand44_Unit {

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

extern "C" void __fastcall Orders_QueueCommand44(unsigned owner, const UnitList *selectedunits)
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
        FileRecord *clearSelection = allocateOrderRecord(0, 0, owner);
        if (clearSelection) {
            appendOrderRecord(clearSelection);
            if (g_fileRecordList0.head) {
                FileRecord *selectRecord = allocateOrderRecord(1, 12, owner);
                if (selectRecord) {
                    UnitList *payload = &ORDERS_PAYLOAD(UnitList, selectRecord);
                    UnitList_Init(payload);
                    UnitList_AppendList(payload, &g_fileRecordList0);
                    appendOrderRecord(selectRecord);
                }
            }
        }
    }

    FileRecord *commandRecord = allocateOrderRecord(44, 0, owner);
    if (commandRecord) {
        appendOrderRecord(commandRecord);
    }
}

}
