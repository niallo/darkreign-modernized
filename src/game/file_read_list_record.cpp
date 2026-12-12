#include <stdio.h>

#include "file_record.h"
#include "unitlist.h"

typedef struct UnitListNode UnitListNode;

typedef struct UnitList {
    unsigned count;
    UnitListNode *head;
    UnitListNode *tail;
} UnitList;

extern "C" {
extern FileRecord *g_fileRecordFreeList;
void *__fastcall Game_Allocate(unsigned size);
}

static inline FileRecord *allocListRecord(unsigned kind, unsigned payloadSize, unsigned flags)
{
    FileRecord *record = g_fileRecordFreeList;
    if (record)
        g_fileRecordFreeList = record->next;
    else
        record = static_cast<FileRecord *>(Game_Allocate(sizeof(FileRecord)));
    record->next = 0;
    record->kind = static_cast<unsigned char>(kind);
    record->payloadSize = static_cast<unsigned char>(payloadSize);
    record->flags = static_cast<unsigned char>(flags);
    return record;
}

extern "C" FileRecord *__fastcall File_ReadListRecord(FILE *stream)
{
    unsigned char kind;
    unsigned char flags;

    fread(&kind, 1, sizeof(kind), stream);
    if (kind == 1) {
        unsigned short count;
        fread(&count, 1, sizeof(count), stream);
        fread(&flags, 1, sizeof(flags), stream);

        FileRecord *record = allocListRecord(kind, sizeof(UnitList), flags);
        if (!record)
            return 0;

        UnitList *payload = reinterpret_cast<UnitList *>(record->payload);
        UnitList_Init(payload);
        while (count--) {
            unsigned value;
            fread(&value, 1, sizeof(value), stream);
            UnitList_Append(payload, 0, value);
        }
        return record;
    }

    unsigned char payloadSize;
    fread(&payloadSize, 1, sizeof(payloadSize), stream);
    fread(&flags, 1, sizeof(flags), stream);

    FileRecord *record = allocListRecord(kind, payloadSize, flags);
    if (!record)
        return 0;

    if (record->payloadSize)
        fread(record->payload, 1, record->payloadSize, stream);

    return record;
}
