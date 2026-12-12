/*
 * Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x76a50 (20 bytes).
 * Queue symbol: @Ovl_SelectActiveOverlayCallback@8.
 * Ovl.c callback: if overlay is not marked for removal and has a valid id (!= -1),
 * stores the overlay pointer into *activeOverlayOut.
 */

struct OverlayRecord {
    int id;
    unsigned char pad0[0x7d];
    unsigned char markedForRemoval;
};

extern "C" void __fastcall Ovl_SelectActiveOverlayCallback(
    OverlayRecord* overlay,
    OverlayRecord** activeOverlayOut
) {
    if (!overlay->markedForRemoval && overlay->id != -1) {
        *activeOverlayOut = overlay;
    }
}
