// Clean-room reconstruction of DKREIGN.EXE RVA [0x34c00, 0x34ca4) (164 bytes).
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Source unit: D:\Dev\Projects\DarkReign\Slist.c (line 35)
// Entry symbol: @ListBox_Create@32 (existing binding alias: @Slist_Create@32)
// Compiler profile: vc42-squad

#include "game_error.h"
#include "retail_strings.h"

struct Slist {
    void *items;             // +0x00: generic linked list from GLL_Create()
    int left;                // +0x04: x0
    int top;                 // +0x08: y0
    int right;               // +0x0c: x1
    int bottom;              // +0x10: y1
    int style;               // +0x14: style flags
    int visibleCount;        // +0x18: initialized to 0
    int firstVisible;        // +0x1c: initialized to 0
    int dirty;               // +0x20: initialized to 1
    int itemCount;           // +0x24: initialized to 0
    int itemHeight;          // +0x28: itemHeight
    int width;               // +0x2c: x1 - x0
    int scrollWidth;         // +0x30: initialized to 0
    int scrollX;             // +0x34: initialized to 0
    int scrollY;             // +0x38: initialized to 0
    int selectedIndex;       // +0x3c: initialized to 0
    int itemSpacing;         // +0x40: initialized to 5
    void *drawCallback;      // +0x44: drawCallback
    void *cleanupCallback;   // +0x48: cleanupCallback
    int userData;            // +0x4c: initialized to 0
};

extern "C" {
void *__fastcall Game_Allocate(unsigned int size); // RVA 0x26220
void *__fastcall GLL_Create(void);                 // RVA 0x6a200

extern const char retail_source_path_001d2590[];   // RVA 0x1d2590: "D:\\Dev\\Projects\\DarkReign\\Slist.c"
extern const char g_slistAllocName[];              // RVA 0x1d25b4: "slist"

Slist *__fastcall ListBox_Create(int x0, int y0, int x1, int y1,
                                 int style, int itemHeight,
                                 void *drawCallback, void *cleanupCallback)
{
    Slist *list = (Slist *)Game_Allocate(sizeof(Slist));
    if (list == 0) {
        g_errorFile = DR_STR(retail_source_path_001d2590, "D:\\Dev\\Projects\\DarkReign\\Slist.c");
        g_errorLine = 35;
        Game_Error(3, DR_STR(g_slistAllocName, "slist"));
    }

    list->items = GLL_Create();
    list->left = x0;
    list->right = x1;
    list->top = y0;
    list->bottom = y1;
    list->itemHeight = itemHeight;
    list->drawCallback = drawCallback;
    list->cleanupCallback = cleanupCallback;
    list->style = style;
    list->dirty = 1;
    list->itemCount = 0;
    list->selectedIndex = 0;
    list->itemSpacing = 5;
    list->firstVisible = 0;
    list->visibleCount = 0;
    list->scrollWidth = 0;
    list->scrollY = 0;
    list->scrollX = 0;
    list->userData = 0;
    list->width = x1 - x0;

    return list;
}
}
