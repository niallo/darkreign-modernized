// GOG 2.1.0.46 DKREIGN.EXE RVA [0x32ae0, 0x32b1d) (61 bytes).
// Queue/legacy binding: @provisional_SavePtr_First_32ae0@0 (proposed rename: @SavePtr_First@0).
// Resets the Saveptr.c page iterator to the first recorded pointer slot.

struct SavePointerPage {
    void *slots[256];
    SavePointerPage *next;
};

extern "C" {
extern int g_savePointerCount;
extern int g_savePointerIterRemaining;
extern int g_savePointerIterIndex;
extern SavePointerPage *g_savePointerPageHead;
extern SavePointerPage *g_savePointerIterPage;

void **__fastcall SavePtr_First() {
    g_savePointerIterRemaining = g_savePointerCount;
    if (g_savePointerIterRemaining != 0) {
        g_savePointerIterIndex = 0;
        --g_savePointerIterRemaining;
        g_savePointerIterPage = g_savePointerPageHead;
        if (g_savePointerIterPage != 0) {
            return &g_savePointerIterPage->slots[g_savePointerIterIndex++];
        }
        return 0;
    }
    return 0;
}
}
