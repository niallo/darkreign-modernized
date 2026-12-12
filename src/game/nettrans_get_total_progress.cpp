// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x1949e0..0x1949e5 (6 bytes, end-exclusive 0x1949e6).
// Provisional symbol: sub_1949e0
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_GetTotalProgress.
// Compiled with vc42-omit-frame-pointer.

extern "C" {
extern int g_netTransTotalProgress; // 0x315938: aggregate total transfer progress
}

extern "C" int __fastcall NetTrans_GetTotalProgress(void) {
    return g_netTransTotalProgress;
}
