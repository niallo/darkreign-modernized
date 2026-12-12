// GOG 2.1.0.46 DKREIGN.EXE decoded [0xce230, 0xce370) (320 bytes).
// Orders.c (line 177): @Orders_QueueSelectionChange@8.
// Compares the requested unit selection against the cached selection list
// (g_fileRecordList0); when different, replaces the cached selection, queues a
// clear-selection order record (kind 0, payloadSize 0), and if the new
// selection is non-empty queues a set-selection order record (kind 1,
// payloadSize 12) whose payload is a copied UnitList.
// Retail initializes allocated FileRecord fields before testing for null; this
// source depends on pinned VC 4.2 preserving those stores/tests. Other
// compilers/profiles require separate review.

#include "orders_payload_views.h"
#include "retail_strings.h"

namespace Orders_QueueSelectionChange_Unit {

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

extern "C" void __fastcall Orders_QueueSelectionChange(unsigned char playerIndex, const UnitList *selection)
{
    if (!selection) {
        DR_ASSERT_FILE_AT(177, ordersPath_1fc188, "D:\\Dev\\Projects\\DarkReign\\Orders.c",
                          ordersCondition_1fc178, "selectedunits");
    }

    if (UnitList_Equals(selection, &g_fileRecordList0)) {
        return;
    }

    UnitList_Reset(&g_fileRecordList0);
    UnitList_AppendList(&g_fileRecordList0, selection);

    FileRecord *clearRecord = allocateOrderRecord(0, 0, playerIndex);
    if (!clearRecord) {
        return;
    }
    appendOrderRecord(clearRecord);

    if (!g_fileRecordList0.head) {
        return;
    }

    FileRecord *selectRecord = allocateOrderRecord(1, sizeof(UnitList), playerIndex);
    if (!selectRecord) {
        return;
    }

    UnitList *payloadList = &ORDERS_PAYLOAD(UnitList, selectRecord);
    UnitList_Init(payloadList);
    UnitList_AppendList(payloadList, &g_fileRecordList0);
    appendOrderRecord(selectRecord);
}

} // namespace Orders_QueueSelectionChange_Unit
