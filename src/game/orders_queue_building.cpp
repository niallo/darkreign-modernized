// GOG 2.1.0.46 DKREIGN.EXE. Shared FileRecord layout belongs to file_record.h.
#include "orders_payload_views.h"

static inline FileRecord *Orders_AllocateBuildingRecord(unsigned char kind, unsigned char owner)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    } else {
        record = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    }
    // Retail stores before the null test. Pinned VC4.2 preserves this fault
    // behavior and the subsequent test; other compilers require verification.
    record->next = 0;
    record->kind = kind;
    record->payloadSize = 4;
    record->flags = owner;
    return record;
}

static inline void Orders_AppendBuildingRecord(FileRecord *record)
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

// RVA 0xd47d0, 117 bytes; queue provenance: @Orders_QueueBuildingUpgrade@8.
// Existing binding supplies the semantic name; ECX=owner, EDX=buildingId.
extern "C" void __fastcall Orders_QueueBuildingUpgrade(int owner, int buildingId)
{
    FileRecord *record = Orders_AllocateBuildingRecord(25, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(int, record) = buildingId;
        Orders_AppendBuildingRecord(record);
    }
}

// RVA 0xd4850, 117 bytes; queue provenance: @Orders_QueueBuildingRepair@8.
// Existing binding supplies the semantic name; ECX=owner, EDX=buildingId.
extern "C" void __fastcall Orders_QueueBuildingRepair(int owner, int buildingId)
{
    FileRecord *record = Orders_AllocateBuildingRecord(34, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(int, record) = buildingId;
        Orders_AppendBuildingRecord(record);
    }
}

// RVA 0xd48d0, 117 bytes; queue provenance: provisional_sub_d48d0.
// Existing binding supplies the semantic name; ECX=owner, EDX=buildingId.
extern "C" void __fastcall Orders_QueueBuildingPauseBuild(int owner, int buildingId)
{
    FileRecord *record = Orders_AllocateBuildingRecord(35, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(int, record) = buildingId;
        Orders_AppendBuildingRecord(record);
    }
}

// RVA 0xd4950, 117 bytes; queue provenance: provisional_sub_d4950.
// Existing binding supplies the semantic name; ECX=owner, EDX=buildingId.
extern "C" void __fastcall Orders_QueueBuildingResumeBuild(int owner, int buildingId)
{
    FileRecord *record = Orders_AllocateBuildingRecord(36, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(int, record) = buildingId;
        Orders_AppendBuildingRecord(record);
    }
}

// RVA 0xd49d0, 117 bytes; queue provenance: provisional_sub_d49d0.
// Existing binding supplies the semantic name; ECX=owner, EDX=buildingId.
extern "C" void __fastcall Orders_QueueBuildingCancelBuild(int owner, int buildingId)
{
    FileRecord *record = Orders_AllocateBuildingRecord(37, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(int, record) = buildingId;
        Orders_AppendBuildingRecord(record);
    }
}

// RVA 0xd4a50, 117 bytes; queue provenance: provisional_sub_d4a50.
// Existing binding supplies the semantic name; ECX=owner, EDX=buildingId.
extern "C" void __fastcall Orders_QueuePackBuilding(int owner, int buildingId)
{
    FileRecord *record = Orders_AllocateBuildingRecord(38, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(int, record) = buildingId;
        Orders_AppendBuildingRecord(record);
    }
}

// RVA 0xd4c80, 117 bytes; queue provenance: provisional_sub_d4c80.
// Existing binding supplies the semantic name; ECX=owner, EDX=buildingId.
extern "C" void __fastcall Orders_QueueBuildingCancelOrToggle(int owner, int buildingId)
{
    FileRecord *record = Orders_AllocateBuildingRecord(43, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(int, record) = buildingId;
        Orders_AppendBuildingRecord(record);
    }
}

// RVA 0xd5060, 117 bytes; queue provenance: @Orders_QueueCommand47@8.
// Existing binding supplies the semantic name; ECX=owner, EDX=buildingId.
extern "C" void __fastcall Orders_QueueCommand47(int owner, int buildingId)
{
    FileRecord *record = Orders_AllocateBuildingRecord(47, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(int, record) = buildingId;
        Orders_AppendBuildingRecord(record);
    }
}
