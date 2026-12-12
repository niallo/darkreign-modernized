// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x1916b0, 0x1916e7) (55 bytes).
// Provisional symbol: sub_1916b0 -> semantic name: NetSession_ForEachSession.
// Source path evidence: adjacent Net_session.c routines (0x210b6c, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c").
// List evidence: 0x313f10 (VA 0x713f10) is cleared and populated from 0x3140f8 by the dpEnumSessions
// routine at 0x1914e0..0x1915da (distinct from g_netSessionPlayerList at 0x3140e8).
// Caller evidence: 0x15c818, 0x16c11a, 0x16c16a, 0x172476, 0x172497, 0x175201 pass a single
// __fastcall callback in ECX and ignore any return value.
// Note: source filename src/netsession_foreach_player.cpp is fixed by the lane scope.

typedef void (__fastcall *NetSessionEnumCallback)(void *entry);

struct ActivListIterator {
    void *list;
    void *current;
    void *next;
    void *previous;
};

extern "C" {
// Bound ActivList helpers (List.c):
void __fastcall ActivList_InitIterator(ActivListIterator *it, void *list); // 0x195ca0 (@ActivList_InitIterator@8)
void *__fastcall ActivList_First(ActivListIterator *it);                   // 0x195cf0 (@ActivList_First@4)
void *__fastcall ActivList_Next(ActivListIterator *it);                    // 0x195d50 (@ActivList_Next@4)

// Unbound ActivLink/Net_session.c global (provisional name; RVA 0x313f10, .data BSS ActivList):
extern char g_netSessionEnumList[];                                        // 0x313f10 (_g_netSessionEnumList)
}

extern "C" void __fastcall NetSession_ForEachSession(NetSessionEnumCallback callback) {
    ActivListIterator it;
    void *entry;

    ActivList_InitIterator(&it, g_netSessionEnumList);
    entry = ActivList_First(&it);
    while (entry) {
        callback(entry);
        entry = ActivList_Next(&it);
    }
}
