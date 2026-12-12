// Retail RVA 0x178f90 (54 B), GOG 2.1.0.46 DKREIGN.EXE.
// Alternates between two static 256-byte shell text buffers and looks up a localized string key.
extern "C" {
extern char *g_shellTextCursor;
extern char g_shellTextBufferA[];
extern char g_shellTextBufferB[];

unsigned __fastcall provisional_sub_40dd0(const char *key, char *destination, int capacity, int reportMissing);
}

extern "C" char *__fastcall Shell_LookupText(const char *key) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA) ? g_shellTextBufferB : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(key, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}
