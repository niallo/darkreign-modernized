// LP64 override for src/file_write_list_record.cpp (File_WriteListRecord, RVA 0xd01c0).
// Fixes UnitListNode::unit from 32-bit unsigned to void* so node->value is read
// at LP64 offset +8 instead of reading the high 32 bits of the unit pointer.

#include <stdio.h>

#include "file_record.h"

typedef struct UnitListNode {
    void *unit;
    unsigned value;
    struct UnitListNode *next;
} UnitListNode;

typedef struct UnitList {
    unsigned count;
    UnitListNode *head;
    UnitListNode *tail;
} UnitList;

extern "C" void __fastcall File_WriteListRecord(FILE *stream, const FileRecord *record)
{
    if (record->kind == 1) {
        unsigned short count = static_cast<unsigned short>(
            reinterpret_cast<const UnitList *>(record->payload)->count);

        fwrite(&record->kind, 1, sizeof(record->kind), stream);
        fwrite(&count, 1, sizeof(count), stream);
        fwrite(&record->flags, 1, sizeof(record->flags), stream);

        for (const UnitListNode *node =
                 reinterpret_cast<const UnitList *>(record->payload)->head;
             node != 0; node = node->next) {
            unsigned value = node->value;
            fwrite(&value, 1, sizeof(value), stream);
        }
        return;
    }

    fwrite(&record->kind, 1, sizeof(record->kind), stream);
    fwrite(&record->payloadSize, 1, sizeof(record->payloadSize), stream);
    fwrite(&record->flags, 1, sizeof(record->flags), stream);

    if (record->payloadSize != 0)
        fwrite(record->payload, 1, record->payloadSize, stream);
}
