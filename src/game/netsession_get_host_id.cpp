// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0x193080, 0x193087) (7 bytes).
// Provisional symbol: sub_193080 (ActivLink/Net_session.c routine at 0x193080).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c,
// bounded by 0xCC int3 padding at 0x19307f and [0x193087, 0x193090).
// Semantic evidence:
// - Loads and returns the 16-bit host identifier from g_netSessionHostId
//   (RVA 0x314118, VA 0x714118, .data, bound as _g_netSessionHostId).
// - Called at RVAs 0x18e3af, 0x18eee5, 0x18ef08, and 0x18f158 with no arguments;
//   callers consume the 16-bit return value in AX.
// Compiled under vc42-omit-frame-pointer (/Gr /O2 /Oy) matching retail Net_session.c.

extern "C" {
extern unsigned short g_netSessionHostId;
}

extern "C" unsigned short __fastcall NetSession_GetHostId(void) {
    return g_netSessionHostId;
}
