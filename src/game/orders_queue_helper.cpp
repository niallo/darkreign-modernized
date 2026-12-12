// LP64 override for src/orders_queue_helper.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE RVA [0xcf860, 0xcf94c) (236 bytes).
// Source file clue: D:\Dev\Projects\DarkReign\Orders.c (line 1409 / 0x581).
// Queue hint: provisional_sub_cf860 -> Orders_HandleSyncOrder (@Orders_HandleSyncOrder@4).
//
// Handles an incoming multiplayer sync/CRC order record:
// 1. Acknowledges the sender's snapshot via Orders_AckSnapshot(record->flags).
// 2. Compares the local snapshot CRC (Orders_GetSnapshotValue()) against the
//    32-bit CRC stored in record->payload.
// 3. On first mismatch (!g_fileRecordFlag1fbc40), enqueues an empty order
//    record of kind 42 (0x2a) for g_viewTeam onto g_fileRecordChain1, reports
//    "FOOS - UC:%8d Crc:%08X Player:%d Crc:%08X" via Game_Report, latches
//    g_fileRecordFlag1fbc40 = 1, and invokes Igievnt_TogglePopupZone().
//
// Note: Retail initializes the allocated FileRecord fields before testing for
// null (matching Orders_EnqueueByteCommand); this relies on pinned VC 4.2
// preserving the null-path stores and test. Other compilers/profiles require
// separate verification.

#include "game_report.h"
#include "orders_payload_views.h"
#include "retail_strings.h"

extern "C" {
void __fastcall Orders_AckSnapshot(unsigned player);
unsigned int __fastcall Orders_GetSnapshotValue(void);
unsigned int __fastcall provisional_Shared_simulation_tick_getter_071b80(void);
void __fastcall Igievnt_TogglePopupZone(void);

extern int g_fileRecordFlag1fbc40;              // RVA 0x1fbc40
extern int g_viewTeam;                          // RVA 0x34d664
extern const char retail_source_path_001fc4d4[]; // RVA 0x1fc4d4
extern const char g_ordersFoosReportFormat[];    // RVA 0x1fc4f8
}

struct OrdersSyncCrcPayload {
    unsigned int crc;
};

static inline void enqueueSyncFaultOrder(unsigned owner)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    } else {
        record = static_cast<FileRecord *>(Game_Allocate(sizeof(FileRecord)));
    }
    record->next = 0;
    record->kind = 42;
    record->payloadSize = 0;
    record->flags = static_cast<unsigned char>(owner);
    if (record) {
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
}

extern "C" void __fastcall Orders_HandleSyncOrder(const FileRecord *record)
{
    unsigned int remoteCrc = ORDERS_PAYLOAD(const OrdersSyncCrcPayload, record).crc;
    unsigned player = record->flags;

    Orders_AckSnapshot(player);
    if (Orders_GetSnapshotValue() != remoteCrc && !g_fileRecordFlag1fbc40) {
        enqueueSyncFaultOrder(static_cast<unsigned>(g_viewTeam));
        g_reportFile = DR_STR(retail_source_path_001fc4d4, "D:\\Dev\\Projects\\DarkReign\\Orders.c");
        g_reportLine = 1409;
        Game_Report(
            1,
            DR_STR(g_ordersFoosReportFormat, "FOOS - UC:%8d Crc:%08X Player:%d Crc:%08X"),
            provisional_Shared_simulation_tick_getter_071b80(),
            Orders_GetSnapshotValue(),
            player,
            remoteCrc);
        g_fileRecordFlag1fbc40 = 1;
        Igievnt_TogglePopupZone();
    }
}
