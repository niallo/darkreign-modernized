// GOG 2.1.0.46 DKREIGN.EXE [0xce6b0, 0xce719) (105 bytes)
// Existing binding: @Orders_TransferPendingToDispatch@0
// Moves all pending FileRecord entries from g_fileRecordChain1 (RVA 0x317810)
// to the tail of g_fileRecordChain2 (RVA 0x317910) and returns the resulting
// g_fileRecordChain2.count.

#include "file_record.h"

extern "C" {
extern FileRecordList g_fileRecordChain1; // RVA 0x317810 (_g_fileRecordChain1)
extern FileRecordList g_fileRecordChain2; // RVA 0x317910 (_g_fileRecordChain2)
}

namespace {

static inline FileRecord *popRecord(FileRecordList *list)
{
    FileRecord *record = list->head;
    if (record) {
        list->head = record->next;
        if (!list->head) {
            list->tail = 0;
        }
        --list->count;
    }
    return record;
}

static inline void appendRecord(FileRecordList *list, FileRecord *record)
{
    record->next = 0;
    if (!list->tail) {
        list->head = record;
    } else {
        list->tail->next = record;
        record = list->tail->next;
    }
    list->tail = record;
    ++list->count;
}

} // namespace

extern "C" unsigned __fastcall Orders_TransferPendingToDispatch(void)
{
    FileRecord *record;
    while ((record = popRecord(&g_fileRecordChain1)) != 0) {
        appendRecord(&g_fileRecordChain2, record);
    }
    return g_fileRecordChain2.count;
}
