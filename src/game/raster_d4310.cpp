// LP64 override for src/raster_d4310.cpp (Orders_QueueConstructUnit, RVA 0xd4310).
// Uses canonical LP64 Building from building_full.h so building->id and
// building->unknown28c (constructionOrdered) use true LP64 offsets.

#include "building_full.h"
#include "orders_payload_views.h"

namespace {

struct ConstructUnitPayload {
    unsigned char unitType;
    int buildingId;
};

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

extern "C" void __fastcall Orders_QueueConstructUnit(unsigned owner,
                                                     int unitType,
                                                     Building *building)
{
    FileRecord *record = allocateRecord(15, sizeof(ConstructUnitPayload),
                                        static_cast<unsigned char>(owner));
    if (record) {
        ORDERS_PAYLOAD(ConstructUnitPayload, record).buildingId = building->id;
        ORDERS_PAYLOAD(ConstructUnitPayload, record).unitType =
            static_cast<unsigned char>(unitType);
        appendRecord(record);
        building->unknown28c = 1;
    }
}
