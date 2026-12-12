// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x194af0..0x194cb2 (450 bytes).
// Queue symbol: @NetTrans_HandleTransferResponse@8
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_HandleTransferResponse (lines 292..343).
// Compiled with vc42-omit-frame-pointer.

#include "game_report.h"
#include "retail_strings.h"

extern "C" {
// Existing claimed / bound symbols:
int __fastcall NetSlot_FindPlayerSlot(int playerId);             // 0x1901d0
int __fastcall NetSlot_IsPlayer(int slot);                       // 0x18ff00
int __fastcall NetTrans_GetSlotStatus(int xferSlot);             // 0x1949a0
int __fastcall NetTrans_GetSlotProgress(int xferSlot);           // 0x194970
extern const char g_netTransSourceFile[];                        // 0x2117a4: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c"
extern int g_netTransSlotResponse[];                             // 0x315940
extern int g_netTransRecvFlag;                                   // 0x315a6c
extern int g_netTransAbortFlag;                                  // 0x315a70

// Unbound retail .data strings (proposed in handoff):
extern const char g_netTransInvalidSlotRespMsg[];                // 0x2118a0: "Received xfer response from invalid slot !"
extern const char g_netTransNoMatchingSlotMsg[];                 // 0x21187c: "Could not find matching xfer slot"
extern const char g_netTransUnexpectedRespMsg[];                 // 0x211860: "Not expecting this response"
extern const char g_netTransAcceptedMsg[];                       // 0x211854: "ACCEPTED"
extern const char g_netTransDeniedMsg[];                         // 0x21184c: "DENIED"
extern const char g_netTransCompletedFlagMsg[];                  // 0x211838: "COMPLETED Flag set"
extern const char g_netTransAbortFlagMsg[];                      // 0x211828: "ABORT Flag set"
extern const char g_netTransRecvFlagMsg[];                       // 0x211818: "RECV Flag set"
}

extern "C" void __fastcall NetTrans_HandleTransferResponse(int playerId, int response) {
    int slot = NetSlot_FindPlayerSlot(playerId);
    if (!NetSlot_IsPlayer(slot)) {
        g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
        g_reportLine = 292;
        Game_Report(1, DR_STR(g_netTransInvalidSlotRespMsg, "Received xfer response from invalid slot !"));
        return;
    }

    int i;
    int found = 0;
    for (i = 0; i < 8; i++) {
        if (NetTrans_GetSlotStatus(i) == slot) {
            found = 1;
            break;
        }
    }

    if (!found) {
        g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
        g_reportLine = 309;
        Game_Report(2, DR_STR(g_netTransNoMatchingSlotMsg, "Could not find matching xfer slot"));
        return;
    }

    switch (response) {
        case 0:
            g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
            g_reportLine = 316;
            Game_Report(1, DR_STR(g_netTransUnexpectedRespMsg, "Not expecting this response"));
            break;

        case 1:
            g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
            g_reportLine = 320;
            Game_Report(0x1000, DR_STR(g_netTransAcceptedMsg, "ACCEPTED"));
            g_netTransSlotResponse[i] = response;
            break;

        case 2:
            g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
            g_reportLine = 325;
            Game_Report(0x1000, DR_STR(g_netTransDeniedMsg, "DENIED"));
            g_netTransSlotResponse[i] = response;
            break;

        case 4:
            g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
            g_reportLine = 330;
            Game_Report(0x1000, DR_STR(g_netTransCompletedFlagMsg, "COMPLETED Flag set"));
            g_netTransSlotResponse[i] = response;
            break;

        case 3:
            if (NetTrans_GetSlotProgress(i) == 3) {
                g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
                g_reportLine = 338;
                Game_Report(0x1000, DR_STR(g_netTransAbortFlagMsg, "ABORT Flag set"));
                g_netTransAbortFlag = 1;
            } else {
                g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
                g_reportLine = 343;
                Game_Report(0x1000, DR_STR(g_netTransRecvFlagMsg, "RECV Flag set"));
                g_netTransRecvFlag = 1;
            }
            break;
    }
}
