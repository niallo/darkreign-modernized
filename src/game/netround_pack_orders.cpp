// LP64 + arm64 UBSan-safe override for src/netround_pack_orders.cpp (RVA 0x1946d0..0x194845).
// Uses memcpy for unaligned 32-bit unitId writes on the wire (never raw 64-bit pointers).

#include <stdint.h>
#include <string.h>

#include "file_record.h"
#include "retail_strings.h"
#include "unitlist.h"

extern "C" {
extern FileRecordList g_fileRecordChain1;
extern const char source_path[];
extern const char netRoundAssertListLeft[];

void __fastcall Game_Assert(int line, const char *file, const char *cond);
FileRecord *__fastcall File_GetRecordListHead(const FileRecordList *list);
FileRecord *__fastcall File_DetachHead(FileRecordList *list);
void __fastcall File_RecycleRecord(FileRecord *record);
int __fastcall UnitList_PopFront(UnitList *list, void **unitOut, unsigned int *idOut);
int __fastcall UnitList_IsEmpty(const UnitList *list);

int __fastcall NetRound_PackOrders(unsigned char *buffer, int spaceLeft)
{
    int done = 0;
    unsigned char *cursor = buffer;

    while (!done) {
        FileRecord *record = File_GetRecordListHead(&g_fileRecordChain1);
        if (!record) {
            break;
        }

        if (record->kind == 1) {
            int listleft = (spaceLeft - 4) / 4;
            if (listleft > 0) {
                UnitList *list = reinterpret_cast<UnitList *>(record->payload);
                if ((int)UnitList_GetCount(list) <= listleft) {
                    listleft = (int)UnitList_GetCount(list);
                }
                if (!(listleft < 256)) {
                    DR_ASSERT_FILE_AT(
                        916,
                        source_path,
                        "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_round.c",
                        netRoundAssertListLeft,
                        "listleft < 256");
                }
                *cursor++ = 1;
                *cursor++ = (unsigned char)listleft;
                *cursor++ = record->flags;
                spaceLeft -= 4;

                while (listleft--) {
                    void *unitPtr = 0;
                    uint32_t unitId = 0;
                    UnitList_PopFront(list, &unitPtr, &unitId);
                    memcpy(cursor, &unitId, 4);
                    cursor += 4;
                    spaceLeft -= 4;
                }

                if (UnitList_IsEmpty(list)) {
                    UnitList_Clear(list);
                    record = File_DetachHead(&g_fileRecordChain1);
                    File_RecycleRecord(record);
                } else {
                    done = 1;
                }
            } else {
                done = 1;
            }
        } else {
            int needed = record->payloadSize + 4;
            if (spaceLeft > needed) {
                record = File_DetachHead(&g_fileRecordChain1);
                *cursor++ = record->kind;
                *cursor++ = record->payloadSize;
                *cursor++ = record->flags;
                if (record->payloadSize > 0) {
                    memcpy(cursor, record->payload, record->payloadSize);
                }
                cursor += record->payloadSize;
                spaceLeft -= needed;
                File_RecycleRecord(record);
            } else {
                done = 1;
            }
        }
    }

    return (int)(cursor - buffer);
}
}
