// Reconstruction of Orders_QueueConstructBuilding from Orders.c.
// Target: GOG 2.1.0.46 decoded DKREIGN.EXE [0xd43b0, 0xd4441), 145 bytes.
// Queue / provisional symbol provenance: provisional_sub_d43b0.
// Orders.c QCONSTRUCTBUILDING (opcode 14 / 0x0e in retail order-name table at
// RVA 0x1fbc48, entry 14 at 0x1fbc80 -> "QCONSTRUCTBUILDING" at 0x1fbe34).
// Compiler profile: vc42-squad.
//
// Retail initializes allocated FileRecord fields before testing the pointer
// for null. This reconstruction relies on the pinned VC4.2 compiler profile
// preserving those stores and the subsequent null check; other compilers or
// profiles require separate verification.

#include <stddef.h>
#include "orders_payload_views.h"

namespace {

struct ConstructBuildingPayload {
    unsigned char buildingType; // +0x00 (record +0x08)
    int builderId;              // +0x04 (record +0x0c)
    short tileX;                // +0x08 (record +0x10)
    short tileY;                // +0x0a (record +0x12)
};

typedef char DrConstructBuildingPayloadSizeCheck[sizeof(ConstructBuildingPayload) == 12 ? 1 : -1];
typedef char DrConstructBuildingPayloadBuilderOffsetCheck[offsetof(ConstructBuildingPayload, builderId) == 4 ? 1 : -1];

static inline FileRecord *allocateRecord(unsigned char kind,
                                         unsigned char payloadSize,
                                         unsigned char owner)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = record->next;
    } else {
        record = static_cast<FileRecord *>(Game_Allocate(sizeof(FileRecord)));
    }
    record->next = 0;
    record->kind = kind;
    record->payloadSize = payloadSize;
    record->flags = owner;
    return record;
}

static inline void appendRecord(FileRecord *record)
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

} // namespace

extern "C" void __fastcall Orders_QueueConstructBuilding(unsigned owner,
                                                         int builderId,
                                                         int buildingType,
                                                         int tileX,
                                                         int tileY)
{
    FileRecord *record = allocateRecord(14, sizeof(ConstructBuildingPayload),
                                        static_cast<unsigned char>(owner));
    if (record) {
        ORDERS_PAYLOAD(ConstructBuildingPayload, record).builderId = builderId;
        ORDERS_PAYLOAD(ConstructBuildingPayload, record).buildingType =
            static_cast<unsigned char>(buildingType);
        ORDERS_PAYLOAD(ConstructBuildingPayload, record).tileX =
            static_cast<short>(tileX);
        ORDERS_PAYLOAD(ConstructBuildingPayload, record).tileY =
            static_cast<short>(tileY);
        appendRecord(record);
    }
}
