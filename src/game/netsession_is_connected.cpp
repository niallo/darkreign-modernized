// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x191cb0, 0x191cb6) (6 bytes).
// Provisional symbol: sub_191cb0 (ActivLink/Net_session.c).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c).
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.
//
// Returns the session connection state flag at .data RVA 0x314114
// (VA 0x714114, _g_netSessionConnected), which NetSession_Connect (0x193200)
// clears to 0 on connect start and sets to 1 on dpOpen success.

extern "C" {
extern int g_netSessionConnected; // 0x314114 (.data)

int __fastcall NetSession_IsConnected(void) {
    return g_netSessionConnected;
}
}
