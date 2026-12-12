// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x1931e0, 0x1931eb) (11 bytes).
// Provisional symbol: provisional_sub_1931e0 -> semantic name: NetSession_Lock.
// Source unit context: ActivLink/Net_session.c (sits immediately before unlock counterpart at 0x1931f0).
// Caller evidence: 0x13d4ae calls 0x1931e0 with no arguments and discards EAX immediately
// after checking NetSession_ConsoleIsHost (0x191d00).
// Sets g_netSessionLocked (0x314104) to 1 to lock the active network session.

extern "C" {
extern int g_netSessionLocked; // 0x314104 (_g_netSessionLocked, .data)

void __fastcall NetSession_Lock() {
    g_netSessionLocked = 1;
}
}
