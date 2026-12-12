// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x1948f0..0x19490c (28 bytes).
// Provisional symbol: sub_1948f0
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_ConsumeReceiveComplete.
// Compiled with vc42-omit-frame-pointer.
//
// Evidence:
// - Global at RVA 0x315928 (VA 0x715928) is cleared in NetTrans init (0x194880)
//   and when setting the receive directory (0x194ee3, ActivLink/Net_trans.c line 438),
//   and set to 1 upon completing file package unpacking (0x1955d4, Net_trans.c line 609+).
// - Polled by MultiMenu/mm_chat.cpp (0x134e4b, 0x134e59) in a loop calling
//   Anet_PollNetwork until nonzero before logging "Using MM file %s", and checked
//   at 0x14d913.

extern "C" {
// Unbound .data global (recorded in proposed_bindings):
// RVA 0x315928 (VA 0x715928): nonzero when a NetTrans file transfer package has been received/unpacked.
extern int g_netTransReceiveComplete;
}

extern "C" int __fastcall NetTrans_ConsumeReceiveComplete(void) {
    if (g_netTransReceiveComplete) {
        g_netTransReceiveComplete = 0;
        return 1;
    }
    return 0;
}
