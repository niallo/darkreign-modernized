// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xd37e0, 0xd386e) (142 bytes).
// Orders.c (line 3041): enqueues a 4-byte building-id order record (kind 0x13)
// for the given owner/team onto g_fileRecordChain1.
// Queue symbol: provisional_sub_d37e0.
// Retail initializes allocated records before checking for null; this source
// relies on the pinned VC4.2 profile preserving those stores and the null test.
#include "orders_payload_views.h"
#include "retail_strings.h"

extern "C" {
extern const char retail_source_path_001fc99c[];
extern const char g_ordersBuildingAltIdAssertCond[];
}

static inline FileRecord *allocateOrderRecord(unsigned char kind, unsigned char payloadSize, unsigned char owner) {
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

static inline void appendOrderRecord(FileRecord *record) {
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

extern "C" void __fastcall Orders_EnqueueBuildingAltAction(int owner, int buildingId) {
    if (buildingId == -1) {
        DR_ASSERT_FILE_AT(
            3041,
            retail_source_path_001fc99c, "D:\\Dev\\Projects\\DarkReign\\Orders.c",
            g_ordersBuildingAltIdAssertCond, "buildingid != -1");
    }
    FileRecord *record = allocateOrderRecord(0x13, 4, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(int, record) = buildingId;
        appendOrderRecord(record);
    }
}
