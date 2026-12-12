// Reconstructions for GOG 2.1.0.46 DKREIGN.EXE (DRAIN-62555561-batch1):
// - [0x1927c0, 0x1927cb) (11 B): @NetSession_RequestCrcCheck@0
//     Called at RVA 0x18cf0b after Game_Report(0x8000, "Check CRC Req");
//     sets g_netSessionCrcCheckRequested (RVA 0x313fa8, .data) to 1.
// - [0x1927d0, 0x1927db) (11 B): @Net_MarkPlayersChanged@0
//     Tail-called at RVA 0x1901c5 from @NetSlot_RemovePlayer@4 (0x1901c0);
//     sets g_netSessionPlayersChanged (RVA 0x313f20, .data) to 1.
// Profile: vc42-squad. Original source names remain provisional.

extern "C" {
extern int g_netSessionCrcCheckRequested; // RVA 0x313fa8 (.data, _g_netSessionCrcCheckRequested)
extern int g_netSessionPlayersChanged;    // RVA 0x313f20 (.data, _g_netSessionPlayersChanged)

void __fastcall NetSession_RequestCrcCheck(void) {
    g_netSessionCrcCheckRequested = 1;
}

void __fastcall Net_MarkPlayersChanged(void) {
    g_netSessionPlayersChanged = 1;
}
}
