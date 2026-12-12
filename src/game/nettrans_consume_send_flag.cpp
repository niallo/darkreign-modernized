// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x1948d0..0x1948ec (28 bytes).
// Provisional symbol: provisional_sub_1948d0
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_ConsumeCompletedFlag.
// Compiled with vc42-omit-frame-pointer.
//
// Retail evidence:
// - RVA 0x315964 (VA 0x715964, .data) is cleared to 0 during NetTrans reset
//   at 0x194885 and set to 1 at 0x194a93 right after logging
//   "Setting completed flag" (RVA 0x2117ec, Net_trans.c line 247).
// - Caller at RVA 0x14d926 polls 0x1948d0 and, when it returns nonzero,
//   clears bit 1 of [obj+0x140] and transitions [obj+0x138] to 0x17.

extern "C" {
// Unbound .data global at RVA 0x315964 (VA 0x715964): file-transfer completed flag.
extern int g_netTransCompletedFlag;
}

extern "C" int __fastcall NetTrans_ConsumeCompletedFlag(void) {
    if (g_netTransCompletedFlag) {
        g_netTransCompletedFlag = 0;
        return 1;
    }
    return 0;
}
