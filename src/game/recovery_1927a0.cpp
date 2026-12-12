// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x1927a0, 0x1927bc) (28 bytes).
// Existing binding: @NetSession_ConsumePlayerLeftFlag@0.
// Tests and clears g_netSessionPlayersChanged (0x313f20), returning 1 if set else 0.

extern "C" {
extern int g_netSessionPlayersChanged; // 0x313f20 (_g_netSessionPlayersChanged)

int __fastcall NetSession_ConsumePlayerLeftFlag(void) {
    if (g_netSessionPlayersChanged) {
        g_netSessionPlayersChanged = 0;
        return 1;
    }
    return 0;
}
}
