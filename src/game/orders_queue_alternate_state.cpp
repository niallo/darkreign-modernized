// GOG 2.1.0.46 DKREIGN.EXE RVA 0xd4d00..0xd4ea9 (425 bytes), Orders.c.
// Provisional symbol: provisional_sub_d4d00.
// Enqueues order opcode 0x2d (45 = "QALTERNATESTATE" in the retail Orders.c
// order-name pointer table at RVA 0x1fbc48, entry 45 at 0x1fbcfc -> 0x1fc010)
// with a 0-byte payload after synchronizing the cached selected-units list
// (opcodes 0 = QCLEARSELECTED and 1 = QADDSELECTED).
// Retail writes record fields before testing allocation success; this source
// relies on pinned VC4.2 (vc42-squad) preserving those stores and subsequent
// null tests. Allocation failure is UB in C++ and other compilers/profiles
// require separate verification.

#include "orders_payload_views.h"
#include "retail_strings.h"

static const unsigned char ORDER_CLEAR_SELECTED = 0;
static const unsigned char ORDER_ADD_SELECTED = 1;
static const unsigned char ORDER_ALTERNATE_STATE = 0x2d;

// Inline helpers preserve the observed free-list pop and aliasing reloads.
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

extern "C" void __fastcall Orders_QueueAlternateState(unsigned team,
                                                      const UnitList *selectedUnits)
{
    if (!selectedUnits) {
        DR_ASSERT_FILE_AT(177,
                          ordersPath_1fc188,
                          "D:\\Dev\\Projects\\DarkReign\\Orders.c",
                          ordersCondition_1fc178,
                          "selectedunits");
    }
    if (!UnitList_Equals(selectedUnits, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, selectedUnits);
        FileRecord *record = allocateOrderRecord(ORDER_CLEAR_SELECTED, 0,
                                                 static_cast<unsigned char>(team));
        if (record) {
            appendOrderRecord(record);
            if (g_fileRecordList0.head) {
                record = allocateOrderRecord(ORDER_ADD_SELECTED, sizeof(UnitList),
                                             static_cast<unsigned char>(team));
                if (record) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, record));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, record), &g_fileRecordList0);
                    appendOrderRecord(record);
                }
            }
        }
    }
    FileRecord *record = allocateOrderRecord(ORDER_ALTERNATE_STATE, 0,
                                             static_cast<unsigned char>(team));
    if (record) {
        appendOrderRecord(record);
    }
}
