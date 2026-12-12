// GOG 2.1.0.46 DKREIGN.EXE [0x1931f0, 0x1931fb) (11 bytes).
// Provisional symbol: provisional_sub_1931f0 (Net_session.c routine at 0x1931f0).
// Neighboring Net_session.c routines include NetSession_Connect (0x193200),
// with source path evidence D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c).
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

extern "C" {
extern int g_netSessionLocked; // 0x314104 (_g_netSessionLocked)
}

extern "C" void __fastcall NetSession_Unlock() {
    g_netSessionLocked = 0;
}
