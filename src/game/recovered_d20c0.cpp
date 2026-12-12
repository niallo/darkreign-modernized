// GOG 2.1.0.46 DKREIGN.EXE RVA 0xd20c0: provisional name and ABI.
// Independent whole-routine reconstruction using retained adjacent helper source.
// Caller RVA 0xb528a supplies list in EDX and owner in ECX; tail jump at 0xb5295.
// Reuse the established FileRecord free pool, output chain and UnitList owner.
// Retail initializes allocated records before checking for null. This source
// depends on pinned VC4.2 preserving those stores/tests; allocation failure is
// not a defined safe path here. Other compilers/profiles need separate review.
#include "orders_payload_views.h"

// Retail RVA 0xd20c0; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d20c0 {

// These inline operations preserve the observed free-list and aliasing reloads.
inline FileRecord *makeRecord(unsigned char kind, unsigned char size, unsigned char owner)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    } else record = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    record->next = 0;
    record->kind = kind;
    record->payloadSize = size;
    record->flags = owner;
    return record;
}
inline void appendRecord(FileRecord *record)
{
    record->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = record;
    else {
        g_fileRecordChain1.tail->next = record;
        record = g_fileRecordChain1.tail->next;
    }
    g_fileRecordChain1.tail = record;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd20c0(unsigned owner, UnitList *list)
{
    if (!list) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(list, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, list);
        FileRecord *record = makeRecord(0, 0, (unsigned char)owner);
        if (record) {
            appendRecord(record);
            if (g_fileRecordList0.head) {
                record = makeRecord(1, 12, (unsigned char)owner);
                if (record) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, record));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, record), &g_fileRecordList0);
                    appendRecord(record);
                }
            }
        }
    }
    FileRecord *record = makeRecord(2, 0, (unsigned char)owner);
    if (record) appendRecord(record);
}

}
