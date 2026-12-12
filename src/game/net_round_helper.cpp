// LP64 + arm64 UBSan-safe override for src/net_round_helper.cpp (RVA 0x1945c0..0x1946ce).
// Uses memcpy for unaligned 32-bit unitId reads on the wire (never raw 64-bit pointers).

#include <stdint.h>
#include <string.h>

#include "file_record.h"
#include "retail_strings.h"
#include "unitlist.h"

extern "C" {

extern const char *g_reportFile;
extern int g_reportLine;
extern const char g_netRoundSourcePath[];
extern const char g_netRoundReceivedOrderMsg[];
extern FileRecordList g_fileRecordChain2;

const char *__fastcall provisional_sub_23d0(unsigned int teamId);
void __cdecl Game_Report(int flags, const char *fmt, ...);
FileRecord *__fastcall File_AllocateRecord(unsigned kind, unsigned payloadSize, unsigned flags);
void __fastcall File_AppendRecord(FileRecordList *list, FileRecord *record);

unsigned char *__fastcall NetRound_ProcessHelper(unsigned int senderTeam, unsigned char *buffer)
{
    unsigned char *cursor = buffer;
    unsigned char kind = *cursor++;
    unsigned char countOrSize = *cursor++;
    unsigned char targetTeam = *cursor++;
    FileRecord *record;
    UnitList *list;
    int i;

    if (senderTeam != targetTeam) {
        g_reportFile = DR_STR(g_netRoundSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_round.c");
        g_reportLine = 837;
        Game_Report(
            1,
            DR_STR(g_netRoundReceivedOrderMsg, "Received Order from %s (%d) for %s (%d)"),
            provisional_sub_23d0(senderTeam),
            senderTeam,
            provisional_sub_23d0(targetTeam),
            targetTeam);
    }

    if (kind == 1) {
        record = File_AllocateRecord(kind, 12, targetTeam);
        if (record) {
            list = reinterpret_cast<UnitList *>(record->payload);
            UnitList_Init(list);
            for (i = 0; i < countOrSize; ++i) {
                uint32_t unitId = 0;
                memcpy(&unitId, cursor, 4);
                cursor += 4;
                UnitList_Append(list, 0, unitId);
            }
            File_AppendRecord(&g_fileRecordChain2, record);
        }
    } else {
        unsigned int payloadSize = countOrSize;
        record = File_AllocateRecord(kind, payloadSize, targetTeam);
        if (record) {
            if (payloadSize > 0) {
                memcpy(record->payload, cursor, payloadSize);
            }
            cursor += payloadSize;
            File_AppendRecord(&g_fileRecordChain2, record);
        }
    }

    return cursor;
}

}
