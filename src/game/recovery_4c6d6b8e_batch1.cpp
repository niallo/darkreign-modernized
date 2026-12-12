// GOG 2.1.0.46 decoded DKREIGN.EXE; pinned VC4.2 reconstruction.
#include "graph_blit.h"
#include "igizone.h"
#include "sound_channels.h"
#include "game_error.h"
#include "retail_strings.h"

struct IgiBitmapInput {
    const char *name;
    unsigned short width, height;
    unsigned flags;
};
// Scope-local Slist prefix, reconciled with src/listbox_draw.cpp.
struct SlistSelection {
    void *items;
    int left, top, right, bottom, flags, font, selectedFont;
    int columns, columnWidth, itemHeight, defaultColumnWidth;
    int selectedPos, scrollX, scrollY;
};
extern "C" {
extern GraphBitmap g_igiInterfaceBitmaps[29], g_igiStaticBitmaps[8];
extern GraphBitmap g_overviewTerrain, g_overviewBitmap, g_igidispPanelBorderBitmap;
extern IgiBitmapInput provisional_bitmapInputs[29];
extern int g_singleByteText;
// Existing bound names retained: no duplicate-RVA aliases introduced.
extern GraphBitmap provisional_cursorBitmap;
extern const char provisional_bitmapFile[], provisional_bitmapError[];
void __fastcall Igidisp_DrawPanelFrame(int left, int top, int right, int bottom, int style);
void __fastcall ListBox_Draw(void *list);
void __fastcall Igidisp_LoadBitmap(GraphBitmap *, const char *, int, int);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall Font_ReleaseSingleByteSlot(int slot);
void __fastcall Font_FreeBitmapCache();
void __fastcall Graph_ScaleBitmapHelper(GraphBitmap *bitmap);
__declspec(dllimport) unsigned __stdcall AIL_sample_status(void *sample);
__declspec(dllimport) void __stdcall AIL_end_sample(void *sample);

// RVA 0x2e730, queue provenance provisional_sub_2e730; Zone stride 116.
void __fastcall Igidisp_DrawListPanel(int zoneIndex) {
    Zone *zone = &zones[zoneIndex];
    Igidisp_DrawPanelFrame(zone->lx, zone->ly, zone->rx, zone->ry, 1);
    Graph_BlitTransparent(Graph_GetDrawBitmap(), 0, 0, zone->rx - 24,
                          zone->ly, &g_igidispPanelBorderBitmap, 0, 192, 24, 24);
    ListBox_Draw(zone->listBox);
}
// RVA 0x31c90, queue provenance provisional_sub_31c90.
void __fastcall Igidisp_LoadInterfaceBitmaps() {
    for (unsigned short index = 0; index < 29; ++index)
        Igidisp_LoadBitmap(&g_igiInterfaceBitmaps[index], provisional_bitmapInputs[index].name,
                           provisional_bitmapInputs[index].width, provisional_bitmapInputs[index].height);
}
// RVA 0x32080, queue provenance provisional_sub_32080.
// The pointer sentinel crosses separately declared retail data objects. This
// comparison relies on pinned VC4.2 unsigned address ordering and the fixed
// placement [0x747084, 0x747104); other compiler/layout targets need review.
void __fastcall Igidisp_FreeInterfaceBitmaps() {
    Graph_FreeBitmap(&g_overviewBitmap);
    Graph_FreeBitmap(&g_overviewTerrain);
    for (GraphBitmap *bitmap = g_igiStaticBitmaps; bitmap < &g_overviewTerrain; ++bitmap) {
        Game_FreeSlot(bitmap);
        Graph_FreeBitmap(bitmap);
    }
    if (g_singleByteText) {
        Font_ReleaseSingleByteSlot(2);
        Font_ReleaseSingleByteSlot(1);
        Font_ReleaseSingleByteSlot(0);
        Font_FreeBitmapCache();
    }
    for (unsigned short index = 0; index < 29; ++index) {
        GraphBitmap *bitmap = &g_igiInterfaceBitmaps[index];
        Game_FreeSlot(bitmap);
        Graph_FreeBitmap(bitmap);
    }
}
// RVA 0x32220, queue provenance provisional_sub_32220. Clock allocation
// uses the existing cursorBitmap binding; the old name is not a semantic claim.
void __fastcall Igidisp_AllocateClockBitmap() {
    if (!Graph_InitBitmap(&provisional_cursorBitmap, 64, 50, 0)) {
        g_errorFile = DR_STR(provisional_bitmapFile, "D:\\Dev\\Projects\\DarkReign\\Igidisp.c");
        g_errorLine = 5980;
        Game_Error(4, DR_STR(provisional_bitmapError, "Failed to allocate clock BMP"));
    }
    Graph_ScaleBitmapHelper(&provisional_cursorBitmap);
}
// RVA 0x33460, queue provenance provisional_sub_33460. Sound.c channel
// reserved +20 and priority +12 use the shared soundPlayback view.
int __fastcall Sound_FindAvailableChannel(int priority) {
    int index;
    for (index = 0; index < g_soundChannelCount; ++index) {
        if (!soundPlayback(g_soundChannels[index]).reserved &&
            AIL_sample_status(g_soundChannels[index].sample) == 2)
            return index;
    }
    for (index = 0; index < g_soundChannelCount; ++index) {
        if (!soundPlayback(g_soundChannels[index]).reserved &&
            soundPlayback(g_soundChannels[index]).priority != -1 &&
            (priority == -1 || soundPlayback(g_soundChannels[index]).priority < priority)) {
            AIL_end_sample(g_soundChannels[index].sample);
            return index;
        }
    }
    return -1;
}
// RVA 0x35890, queue provenance provisional_sub_35890. The test at +0x30
// and Slist drawing/scrolling layout identify selectedPos and scroll offsets.
int __fastcall ListBox_GetSelectionBounds(SlistSelection *list, int *left,
                                         int *top, int *right, int *bottom) {
    if (!list->selectedPos)
        return 0;
    *left = list->left - list->scrollX;
    *right = list->right;
    int row = (list->selectedPos - 1) * list->itemHeight;
    int remainder = list->scrollY % list->itemHeight;
    int y = list->top + row - remainder;
    *top = y;
    *bottom = y + list->itemHeight - 1;
    return 1;
}
}
