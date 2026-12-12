#include <stdio.h>

#include "file_record.h"

extern "C" FileRecord *__fastcall File_ReadListRecord(FILE *stream);

static inline void appendRecord(FileRecordList *list, FileRecord *record, FileRecord *nullLink)
{
    record->next = nullLink;
    if (!list->tail) {
        list->head = record;
    } else {
        list->tail->next = record;
        record = list->tail->next;
    }
    unsigned count = list->count + 1;
    list->tail = record;
    list->count = count;
}

static inline FileRecord *detachRecord(FileRecordList *list)
{
    FileRecord *record = list->head;
    if (record) {
        FileRecord *next = record->next;
        list->head = next;
        if (!next)
            list->tail = 0;
        --list->count;
    }
    return record;
}

extern "C" void __fastcall File_AppendRecord(FileRecordList *list, FileRecord *record)
{
    appendRecord(list, record, 0);
}

extern "C" FileRecord *__fastcall File_DetachHead(FileRecordList *list)
{
    return detachRecord(list);
}

extern "C" FileRecord *__fastcall File_GetRecordListHead(const FileRecordList *list)
{
    return list->head;
}

extern "C" unsigned __fastcall File_TransferRecords(FileRecordList *source, FileRecordList *dest)
{
    FileRecord *nullLink = 0;
    for (;;) {
        FileRecord *record = detachRecord(source);
        if (!record)
            return dest->count;

        appendRecord(dest, record, nullLink);
    }
}

extern "C" void __fastcall File_ReadRecordList(FILE *stream, FileRecordList *list)
{
    unsigned short count;
    fread(&count, 1, sizeof(count), stream);
    while (count--) {
        FileRecord *record = File_ReadListRecord(stream);
        if (record) {
            record->next = 0;
            if (!list->tail) {
                list->head = record;
                list->tail = record;
            } else {
                list->tail->next = record;
                list->tail = list->tail->next;
            }
            ++list->count;
        }
    }
}
