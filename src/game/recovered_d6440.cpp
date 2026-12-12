// Provisional Orders.c routine: GOG 2.1.0.46 DKREIGN.EXE RVA 0xd6440.
// Derived from retained whole-body neighbor at 0xd5da0 and checked against this retail body.
// Names remain provisional. Uses the existing FileRecord and UnitList source owners.
// allocateRecord writes before callers test null, as retail does; relies on pinned VC4.2.
#include "orders_payload_views.h"

namespace Orders_d6440 {


static inline FileRecord *allocateRecord(unsigned kind, unsigned size, unsigned flags)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    }
    else
        record = static_cast<FileRecord *>(Game_Allocate(sizeof(FileRecord)));
    record->next = 0;
    record->kind = static_cast<unsigned char>(kind);
    record->payloadSize = static_cast<unsigned char>(size);
    record->flags = static_cast<unsigned char>(flags);
    return record;
}

static inline void appendRecord(FileRecord *record)
{
    {
        record->next = 0;
        if (!g_fileRecordChain1.tail)
            g_fileRecordChain1.head = record;
        else {
            g_fileRecordChain1.tail->next = record;
            record = g_fileRecordChain1.tail->next;
        }
        g_fileRecordChain1.tail = record;
        ++g_fileRecordChain1.count;
    }
}

extern "C" void __fastcall provisional_Orders_c_routine_at_0xd6440(unsigned flags, const UnitList *source)
{
    if (!source)
        Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(source, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, source);
        FileRecord *marker = allocateRecord(0, 0, flags);
        if (marker) {
          appendRecord(marker);
          if (g_fileRecordList0.head) {
            FileRecord *record = allocateRecord(1, 12, flags);
            if (record) {
                UnitList *payload = reinterpret_cast<UnitList *>(record->payload);
                UnitList_Init(payload);
                UnitList_AppendList(payload, &g_fileRecordList0);
                appendRecord(record);
            }
        }
      }
    }
    FileRecord *last = allocateRecord(63, 0, flags);
    if (last)
        appendRecord(last);
}

}
