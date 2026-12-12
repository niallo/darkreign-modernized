// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0x1926f0, 0x1926f6) (6 bytes).
// Source unit: ActivLink/Net_session.c (surrounded by Net_session.c routines in 0x1909c0..0x192c00).
// Semantic evidence:
// - Reads g_netSessionState at RVA 0x314120 (VA 0x714120, .data BSS), already bound as
//   _g_netSessionState in config/bindings.json (session state enum: 0=none, 1=host, 2=joined,
//   written by NetSession_Create @ 0x1909c0, NetSession_Join @ 0x190b50, and
//   NetSession_MarkLaunched @ 0x190ef0).
// - Zero-argument __fastcall getter returning the 32-bit state value in EAX.
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

extern "C" {
extern int g_netSessionState; // RVA 0x314120 (VA 0x714120, .data BSS)
}

extern "C" int __fastcall NetSession_GetState(void) {
    return g_netSessionState;
}
