// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x194850..0x1948af (95 bytes).
// Provisional symbol: sub_194850
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_Reset.
// Compiled with vc42-omit-frame-pointer.

enum {
    NETTRANS_MAX_SLOTS = 8
};

struct NetTransSlotInfo {
    int status;
    int progress;
};

extern "C" {
// Unbound ActivLink/Net_trans.c .data globals (proposed in handoff):
int g_netTransSlotResponse[NETTRANS_MAX_SLOTS] = {};           // 0x315940: 8-slot transfer response state
extern NetTransSlotInfo g_netTransSlotInfo[NETTRANS_MAX_SLOTS];  // 0x315a78..0x315ab8: per-slot {status, progress}
extern int g_netTransReceiveComplete;                            // 0x315928: transfer received/unpacked complete flag
extern int g_netTransCompletedFlag;                              // 0x315964: transfer completed flag
extern int g_netTransRequiredFlag;                               // 0x315960: transfer required flag
extern int g_netTransStatusFlag;                                 // 0x315930: transfer status-updated flag
extern int g_netTransAbortFlag;                                  // 0x315a70: transfer abort flag
extern int g_netTransRecvFlag;                                   // 0x315a6c: transfer receive flag
extern int g_netTransActiveFlag;                                 // 0x31592c: transfer active/state flag
extern int g_netTransCurrentProgress;                            // 0x315934: aggregate current transfer progress
extern int g_netTransTotalProgress;                              // 0x315938: aggregate total transfer progress
}

extern "C" void __fastcall NetTrans_Reset(void) {
    int slot;

    for (slot = 0; slot < NETTRANS_MAX_SLOTS; ++slot) {
        g_netTransSlotResponse[slot] = 0;
        g_netTransSlotInfo[slot].status = -1;
        g_netTransSlotInfo[slot].progress = 1;
    }

    g_netTransReceiveComplete = 0;
    g_netTransCompletedFlag = 0;
    g_netTransRequiredFlag = 0;
    g_netTransStatusFlag = 0;
    g_netTransAbortFlag = 0;
    g_netTransRecvFlag = 0;
    g_netTransActiveFlag = 0;
    g_netTransCurrentProgress = 0;
    g_netTransTotalProgress = 0;
}
