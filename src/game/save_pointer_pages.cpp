#include <string.h>

struct SavePointerPage {
    void *slots[256];
    SavePointerPage *next;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);

unsigned g_savePointerPageBytes;
int g_savePointerCount;
int g_savePointerPageCount;
unsigned g_savePointerPointCollisions;
SavePointerPage *g_savePointerPageHead;
SavePointerPage *g_savePointerPageTail;

extern const char g_savePointerPageCondition[] = "b";
extern const char g_savePointerPageFile[] = "D:\\Dev\\Projects\\DarkReign\\Saveptr.c";
}

extern "C" void __fastcall SavePtr_Reset() {
    g_savePointerPageHead = 0;
    g_savePointerPageTail = 0;
    g_savePointerCount = 0;
    g_savePointerPageCount = 0;
    g_savePointerPageBytes = 0;
    g_savePointerPointCollisions = 0;
}

extern "C" void __fastcall SavePtr_Append(void *const *slot) {
    SavePointerPage *page;
    const int index = g_savePointerCount % 256;
    if (!index) {
        page = static_cast<SavePointerPage *>(Game_Allocate(sizeof(*page)));
        if (!page)
            Game_Assert(85, g_savePointerPageFile, g_savePointerPageCondition);
        memset(page, 0xa5, sizeof(*page));
        page->next = 0;
        if (g_savePointerPageTail)
            g_savePointerPageTail->next = page;
        else
            g_savePointerPageHead = page;
        g_savePointerPageTail = page;
        ++g_savePointerPageCount;
        g_savePointerPageBytes += sizeof(*page);
    } else {
        page = g_savePointerPageTail;
    }

    page->slots[index] = *slot;
    ++g_savePointerCount;
}
