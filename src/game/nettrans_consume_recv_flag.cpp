// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x1948b0..0x1948cc (28 bytes).
// Provisional symbol: sub_1948b0
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_ConsumeRequiredFlag.
// Compiled with vc42-omit-frame-pointer.
//
// Evidence:
// - RVA 0x194850..0x1948ae clears the ActivLink Net_trans.c globals including
//   0x315960 (VA 0x715960) and 0x315964 (VA 0x715964).
// - RVA 0x194a30..0x194a61 (ActivLink\Net_trans.c line 237) logs
//   "Setting required flag" via Game_Report and sets 0x315960 = 1.
// - RVA 0x194a70..0x194aa1 (ActivLink\Net_trans.c line 247) logs
//   "Setting completed flag" via Game_Report and sets 0x315964 = 1.
// - MultiMenu\mm_chat.cpp (call site 0x13492d, VA 0x53492d) calls 0x1948b0
//   on non-host clients and logs "Incoming file xfer" when it returns nonzero.

extern "C" {
// Unbound .data global (proposed in handoff):
// 0x315960 (VA 0x715960): ActivLink Net_trans.c incoming file-transfer required flag
extern int g_netTransRequiredFlag;
}

extern "C" int __fastcall NetTrans_ConsumeRequiredFlag(void) {
    if (g_netTransRequiredFlag) {
        g_netTransRequiredFlag = 0;
        return 1;
    }
    return 0;
}
