// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x194cd0..0x194cdc (12 bytes).
// Provisional symbol: provisional_sub_194cd0
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_ClearSlot.
// Clears the transfer slot response/state entry indexed by slot in g_netTransSlotResponse.
// Compiled with vc42-omit-frame-pointer.

extern "C" {
// .data array at RVA 0x315940 (VA 0x715940), 4-byte state entries indexed by slot (_g_netTransSlotResponse).
extern int g_netTransSlotResponse[];
}

extern "C" void __fastcall NetTrans_ClearSlot(int slot) {
    g_netTransSlotResponse[slot] = 0;
}
