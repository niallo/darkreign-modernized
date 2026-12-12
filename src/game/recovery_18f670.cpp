/*
 * Reconstructed from GOG 2.1.0.46 DKREIGN.EXE
 * Target: Net_HandleFileTransferStatus (RVA 0x18f670, size 267 B, [0x18f670, 0x18f77b))
 * Source clue: D:\Dev\Projects\DarkReign\ActivLink\Net.c (lines 2158-2177)
 */

#include "retail_strings.h"

struct NetFileTransferSlotInfo {
    int status;
    int progress;
};

struct NetFileTransferStatusPacket {
    unsigned int status;
    NetFileTransferSlotInfo slots[8];
};

extern "C" {
extern const char* g_reportFile;           /* RVA 0x327608 */
extern int g_reportLine;                   /* RVA 0x32772c */

extern char g_netPortAssertFile[];         /* RVA 0x20fc48 */
extern char g_netTransferStatusUnknown[];  /* RVA 0x210808 */
extern char g_netTransferStatusNull[];     /* RVA 0x210870 */
extern char g_netTransferStatusRequired[]; /* RVA 0x210854 */
extern char g_netTransferStatusAbort[];    /* RVA 0x21083c */
extern char g_netTransferStatusCompleted[];/* RVA 0x210820 */

void __cdecl Game_Report(int flags, const char* fmt, ...);                      /* RVA 0x61c90 */
void __fastcall NetTrans_SetSlotInfo(int slotIndex, int status, int progress);  /* RVA 0x1949f0 */
void __fastcall NetTrans_SetRequiredFlag(void);                                 /* RVA 0x194a30 */
void __fastcall NetTrans_SetCompletedFlag(void);                                /* RVA 0x194a70 */
void __fastcall NetTrans_SetStatusFlag(void);                                   /* RVA 0x194ab0 */
}

extern "C" void __fastcall Net_HandleFileTransferStatus(
    int unusedContext,
    const NetFileTransferStatusPacket* packet)
{
    int slotIndex;

    (void)unusedContext;

    switch (packet->status) {
    case 0:
        g_reportFile = DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c");
        g_reportLine = 2158;
        Game_Report(0x1000, DR_STR(g_netTransferStatusNull, "Received NULL status"));
        break;
    case 1:
        g_reportFile = DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c");
        g_reportLine = 2162;
        Game_Report(0x1000, DR_STR(g_netTransferStatusRequired, "Received required status"));
        NetTrans_SetRequiredFlag();
        break;
    case 2:
        g_reportFile = DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c");
        g_reportLine = 2167;
        Game_Report(0x1000, DR_STR(g_netTransferStatusAbort, "Received abort status"));
        NetTrans_SetStatusFlag();
        break;
    case 3:
        g_reportFile = DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c");
        g_reportLine = 2172;
        Game_Report(0x1000, DR_STR(g_netTransferStatusCompleted, "Received completed status"));
        NetTrans_SetCompletedFlag();
        break;
    default:
        g_reportFile = DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c");
        g_reportLine = 2177;
        Game_Report(0x1000, DR_STR(g_netTransferStatusUnknown, "Received unknown status"));
        break;
    }

    for (slotIndex = 0; slotIndex < 8; slotIndex++) {
        NetTrans_SetSlotInfo(slotIndex, packet->slots[slotIndex].status, packet->slots[slotIndex].progress);
    }
}
