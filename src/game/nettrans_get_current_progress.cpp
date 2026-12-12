// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x1949d0..0x1949d6 (6 bytes).
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_GetCurrentProgress.
// Compiled with vc42-omit-frame-pointer.

extern "C" {
extern int g_netTransCurrentProgress; // 0x315934: aggregate current file-transfer progress
}

extern "C" int __fastcall NetTrans_GetCurrentProgress(void) {
    return g_netTransCurrentProgress;
}
