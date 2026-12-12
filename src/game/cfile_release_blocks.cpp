// GOG 2.1.0.46 DKREIGN.EXE RVA 0x32bb0. Provisional identities.
// The adjacent iterator at RVA 0x32b20 indexes 256 four-byte slots
// before following the pointer at offset 0x400.
struct PointerBlock { void *slots[256]; PointerBlock *next; };
extern "C" {
extern PointerBlock *g_savePointerPageHead;
extern int g_savePointerPageCount;
extern int g_savePointerCount;
extern const char *g_reportFile;
extern int g_reportLine;
extern const char file_1d1740[];
extern const char message_1d1764[];
void __fastcall Game_FreeSlot(PointerBlock **);
void __cdecl Game_Report(int, const char *, ...);
void __fastcall provisional_sub_32bb0() {
    while (g_savePointerPageHead) {
        PointerBlock *old = g_savePointerPageHead;
        g_savePointerPageHead = old->next;
        --g_savePointerPageCount;
        Game_FreeSlot(&old);
    }
    if (g_savePointerPageCount) {
        g_reportFile = file_1d1740;
        g_reportLine = 72;
        Game_Report(1, message_1d1764, g_savePointerCount);
    }
}
}
