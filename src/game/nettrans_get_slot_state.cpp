// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x194ce0..0x194ce8 (8 bytes).
// Provisional symbol: provisional_sub_194ce0
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_GetSlotState.
// Compiled with vc42-omit-frame-pointer.

extern "C" {
// .data array at RVA 0x315940 (VA 0x715940): per-slot transfer response/state table
// (cleared by neighboring routine at 0x194cd0, updated at 0x194bd6/0x194c08/0x194ca6,
// initialized at 0x194856; canonical binding _g_netTransSlotResponse).
extern int g_netTransSlotResponse[];

int __fastcall NetTrans_GetSlotState(int slot) {
    return g_netTransSlotResponse[slot];
}
}
