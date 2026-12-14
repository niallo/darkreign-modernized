// GOG 2.1.0.46 DKREIGN.EXE, decoded image. Descriptive recovery names.
// Queue provenance: provisional_sub_311a0, 32790, 327d0, 328e0, 32910,
// 33d80, 34d10, 358f0, 35920, 3d060, 3eef0, 3f920 respectively.
#include <stdio.h>
#include "win32_shims/io.h"
#include "graph_blit.h"
#include "battle_camera.h"

// Scope-local layouts reuse the existing SizedFileStream and Slist owner views.
// Header promotion is reserved to integration; unaccessed members remain unknown.
struct SizedFileStream {
    FILE *stream;
    int reserved[4];
    int mode; // nonzero text mode suppresses binary writes
};
struct Slist {
    void *items;
    int left, top, right, bottom;
    int flags;
    int scrollStepX, scrollStepY;
    int columns, columnWidth, itemHeight, defaultColumnWidth;
    int selectedPos, scrollX, scrollY;
    int marginX, marginY;
    void *drawFn, *userData, *selectedItem;
};
extern "C" {
extern GraphBitmap g_igiEdgeBackdrop, g_igiSideBackdrop;
extern void *g_soundDriver;
extern unsigned char g_soundDigitalActive;
extern int g_mapViewTileX, g_mapViewTileY;
void __stdcall AIL_set_digital_master_volume(void *, int);

// RVA 0x311a0: same three backdrop blits as RefreshDirtyPanels.
void __fastcall IgiDisp_DrawBackdrop()
{
    Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 0, 0, &g_igiEdgeBackdrop, 0, 0, 6, 32);
    Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 441, 0, &g_igiEdgeBackdrop, 147, 0, 7, 32);
    Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 448, 342, &g_igiSideBackdrop, 0, 0, 140, 138);
}
// RVAs 0x32790 / 0x327d0: return fwrite item count, or success in text mode.
size_t __fastcall File_WriteByte(SizedFileStream *file, unsigned char value)
{
    if (!file->mode) return fwrite(&value, 1, 1, file->stream);
    return 1;
}
size_t __fastcall File_WriteWord(SizedFileStream *file, unsigned short value)
{
    if (!file->mode) return fwrite(&value, 2, 1, file->stream);
    return 1;
}
// RVAs 0x328e0 / 0x32910: retail ignores fread status, including short reads.
// The pinned VC4.2 profile preserves the uninitialized local on read failure.
unsigned char __fastcall File_ReadByte(SizedFileStream *file)
{
    unsigned char value;
    fread(&value, 1, 1, file->stream);
    return value;
}
unsigned short __fastcall File_ReadWord(SizedFileStream *file)
{
    unsigned short value;
    fread(&value, 1, 2, file->stream);
    return value;
}
// RVA 0x33d80: active must equal one; bounds are signed and inclusive.
void __fastcall Sound_SetDigitalVolume(int volume)
{
    if (g_soundDigitalActive == 1) {
        if (volume <= 0) volume = 0;
        if (volume >= 127) volume = 127;
        AIL_set_digital_master_volume(g_soundDriver, volume);
    }
}
// RVA 0x34d10: field names follow the adjacent Slist_Scroll owner.
void __fastcall Slist_SetScrollStepsAndMargins(Slist *list, int stepX, int stepY, int marginX, int marginY)
{
    list->scrollStepX = stepX;
    list->marginX = marginX;
    list->marginY = marginY;
    list->scrollStepY = stepY;
}
// RVA 0x358f0: retain observed store order, including output aliasing effects.
void __fastcall Slist_GetBounds(Slist *list, int *left, int *top, int *right, int *bottom)
{
    *left = list->left;
    *right = list->right;
    *top = list->top;
    *bottom = list->bottom;
}
// RVA 0x35920.
void __fastcall Slist_GetScrollStepsAndMargins(Slist *list, int *stepX, int *stepY, int *marginX, int *marginY)
{
    *stepX = list->scrollStepX;
    *stepY = list->scrollStepY;
    *marginX = list->marginX;
    *marginY = list->marginY;
}
// RVA 0x3d060: inclusive 20-tile viewport test (not the 19 used by invalidation).
// Signed overflow behavior depends on the pinned compiler's wrapping additions.
int __fastcall MapView_IsTileInViewport(int x, int y)
{
    const int margin = BattleTiles() + 1;
    if (g_mapViewTileX > x || g_mapViewTileX + BattleTilesX() + 1 < x ||
        g_mapViewTileY > y || g_mapViewTileY + margin < y) return 0;
    return 1;
}
// RVA 0x3eef0: access returns zero on success; retail uses unsigned comparison.
int __fastcall File_Exists(const char *path)
{
    return (unsigned)_access(path, 0) < 1;
}
// RVA 0x3f920: truncate at first period or space; return prefix length.
int __fastcall String_TruncateAtPeriodOrSpace(char *text)
{
    int length = 0;
    while (text[length]) {
        if (text[length] == '.' || text[length] == ' ') {
            text[length] = 0;
            break;
        }
        ++length;
    }
    return length;
}
}
