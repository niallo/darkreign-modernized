// LP64 override for src/netsession_is_ready_or_refresh.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x191680, 0x1916aa) (42 bytes).
// Provisional name: sub_191680 (ActivLink/Net_session.c readiness check).
// Source path evidence: adjacent Net_session.c routines at 0x1914c0 and 0x1916b0
// sharing session-list globals (0x210b4c, 0x313f10, 0x313fb0) with Net_session.c.
// Original symbol and unbound global/callee names are provisional; ABI and semantics
// follow observed retail disassembly and callers (0x15c633, 0x16c0fe, 0x16c11f,
// 0x172455, 0x17245a, 0x17247b, 0x1751c8).
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

extern "C" {
__declspec(dllimport) unsigned long __stdcall timeGetTime(void); // 0x368830 (__imp__timeGetTime@0)

extern int g_netSessionListReady;               // 0x210b4c (.data, initial value 1)
extern unsigned int g_netSessionLastRefreshTick; // 0x313fb0 (.data/BSS)

void __fastcall NetSession_RefreshList(void);   // 0x1914c0 (ActivLink/Net_session.c)
}

extern "C" int __fastcall NetSession_IsReadyOrRefresh(void) {
    if (!g_netSessionListReady) {
        if (timeGetTime() - g_netSessionLastRefreshTick > 6000) {
            NetSession_RefreshList();
        }
        return 0;
    }

    return 1;
}
