// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0x1917e0, 0x1917e7) (7 bytes).
// Semantic symbol: @NetSession_SetCallback@4 (ActivLink/Net_session.c routine at 0x1917e0).
// Retail evidence:
// - Extent [0x1917e0, 0x1917e7) is bounded by int3 padding before (0x1917d7..0x1917df)
//   and after (0x1917e7..0x1917ef).
// - Callers at 0x15c41b, 0x15c5ee, 0x15f5e3, 0x15f653 pass a 0-argument callback address
//   (e.g. 0x563800 at 0x15c416) or NULL (xor ecx, ecx at 0x15f5e1) in ECX and ignore EAX.
// - Global pointer at RVA 0x314124 (VA 0x714124, .data; unbound) is cleared to 0 at
//   0x190950 and 0x1909ba, and invoked at 0x1935e2..0x1935ec (mov ecx, ds:0x714124;
//   test ecx, ecx; je ...; call ecx).
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

typedef void (__fastcall *NetSessionCallback)(void);

extern "C" {
NetSessionCallback g_netSessionCallback = {}; // 0x314124 (VA 0x714124, .data; unbound)
}

extern "C" void __fastcall NetSession_SetCallback(NetSessionCallback callback) {
    g_netSessionCallback = callback;
}
