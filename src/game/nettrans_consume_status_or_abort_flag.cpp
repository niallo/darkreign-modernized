// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x194910..0x194945 (53 bytes).
// Provisional symbol: sub_194910
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_ConsumeStatusOrAbortFlag.
// Compiled with vc42-omit-frame-pointer.
//
// Checks the status flag (g_netTransStatusFlag at RVA 0x315930) first; if
// nonzero, clears it and returns 1. Otherwise checks the abort flag
// (g_netTransAbortFlag at RVA 0x315a70); if nonzero, clears it and returns 1.
// Otherwise returns 0.

extern "C" {
extern int g_netTransStatusFlag; // 0x315930 (.data)
extern int g_netTransAbortFlag;  // 0x315a70 (.data)
}

extern "C" int __fastcall NetTrans_ConsumeStatusOrAbortFlag(void) {
    if (g_netTransStatusFlag) {
        g_netTransStatusFlag = 0;
        return 1;
    }
    if (g_netTransAbortFlag) {
        g_netTransAbortFlag = 0;
        return 1;
    }
    return 0;
}
