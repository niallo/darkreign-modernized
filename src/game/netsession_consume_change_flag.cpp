// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0x192780, 0x19279c) (28 bytes).
// Provisional symbol: sub_192780 (Net_session.c routine at 0x192780).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// surrounded by Net_session.c routines (0x192400..0x192c00).
// Semantic evidence:
// - Global flag at RVA 0x313fa8 (VA 0x713fa8, .data) is set to 1 by 0x1927c0,
//   which is called exclusively at 0x18cf0b immediately after Game_Report(0x8000, "Check CRC Req").
// - This consumer is called exclusively at 0x13466a; when it returns 1, the caller opens
//   the "ChatCheckingSync" / "Generating CRC to check consistency" ("ChatGeneratingCrc") popup.
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

extern "C" {
extern int g_netSessionCrcCheckRequested; // 0x313fa8 (VA 0x713fa8, .data; unbound)
}

extern "C" int __fastcall NetSession_ConsumeCrcCheckRequest(void) {
    if (g_netSessionCrcCheckRequested) {
        g_netSessionCrcCheckRequested = 0;
        return 1;
    }
    return 0;
}
