#include "file_record.h"
#include "unitlist.h"

// This layout also appears in unitlist.cpp, where VC4.2 depends on its local declaration.
typedef struct UnitListNode UnitListNode;

typedef struct UnitList {
    unsigned count;
    UnitListNode *head;
    UnitListNode *tail;
} UnitList;

extern "C" {
FileRecord *g_fileRecordFreeList = 0;
int g_fileRecordsInitialized = 0;
int g_fileRecordFlag1fbc40 = 0;
FileRecordList g_fileRecordChain1;
UnitList g_fileRecordList0;
UnitList g_fileRecordLists1[9];
UnitList g_fileRecordLists2[9];
FileRecordList g_fileRecordChain2;
}
extern "C" void *__fastcall Game_Allocate(unsigned size);
extern "C" void __fastcall Game_FreeSlot(void *slot);

extern "C" FileRecord *__fastcall File_AllocateRecord(unsigned kind, unsigned payloadSize, unsigned flags)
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

static inline void recycleRecord(FileRecord *record)
{
    if (record->kind == 1)
        UnitList_Clear(reinterpret_cast<UnitList *>(record->payload));
    record->next = g_fileRecordFreeList;
    g_fileRecordFreeList = record;
}

extern "C" void __fastcall File_RecycleRecord(FileRecord *record)
{
    recycleRecord(record);
}

static inline void freeRecordChain(void *record)
{
    while (record) {
        FileRecord *next = static_cast<FileRecord *>(record)->next;
        Game_FreeSlot(&record);
        record = next;
    }
}

extern "C" void __fastcall File_FreeRecordChain(void *record)
{
    freeRecordChain(record);
}

static inline void recycleRecordList(FileRecordList &list)
{
    FileRecord *record = list.head;
    while (record) {
        FileRecord *next = record->next;
        recycleRecord(record);
        record = next;
    }
    list.head = 0;
    list.tail = 0;
    list.count = 0;
}

extern "C" void __fastcall File_RecycleRecordChain(FileRecordList *list)
{
    recycleRecordList(*list);
}

extern "C" void __fastcall File_InitRecordList(FileRecordList *list)
{
    list->head = 0;
    list->tail = 0;
    list->count = 0;
}

extern "C" int __fastcall File_InitRecords()
{
    g_fileRecordFlag1fbc40 = 0;
    if (g_fileRecordsInitialized)
        return 0;

    g_fileRecordChain1.head = 0;
    g_fileRecordChain1.tail = 0;
    g_fileRecordChain1.count = 0;
    g_fileRecordChain2.head = 0;
    g_fileRecordChain2.tail = 0;
    g_fileRecordChain2.count = 0;
    g_fileRecordFreeList = 0;

    for (int i = 0; i < 9; ++i) {
        UnitList_Init(&g_fileRecordLists2[i]);
        UnitList_Init(&g_fileRecordLists1[i]);
    }
    UnitList_Init(&g_fileRecordList0);

    g_fileRecordsInitialized = 1;
    return 1;
}

extern "C" int __fastcall File_ShutdownRecords()
{
    if (!g_fileRecordsInitialized)
        return 0;

    recycleRecordList(g_fileRecordChain1);
    recycleRecordList(g_fileRecordChain2);

    for (int i = 0; i < 9; ++i) {
        UnitList_Clear(&g_fileRecordLists2[i]);
        UnitList_Clear(&g_fileRecordLists1[i]);
    }
    UnitList_Clear(&g_fileRecordList0);

    if (g_fileRecordFreeList) {
        freeRecordChain(g_fileRecordFreeList);
        g_fileRecordFreeList = 0;
    }

    g_fileRecordsInitialized = 0;
    return 0;
}
