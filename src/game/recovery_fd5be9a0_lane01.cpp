// GOG 2.1.0.46 decoded DKREIGN.EXE. Descriptive names are inferred.
#include "unitlist.h"
#include "unitlist_layout.h"
#include "graph.h"
#include "trail.h"
#include <stdio.h>

struct BitmapFontSlot {
    unsigned char unknown00[16];
    unsigned char *pixels;
    int width;
    int height;
    unsigned char glyphWidths[256];
    unsigned short glyphOffsets[256];
    unsigned char alternateColor;
    unsigned char unknown31d[3];
};
// Local partial queue view from adjacent reset/push/pop operations at 0x24ed0.
struct KeyEventRingQueue {
    unsigned char storage[0x184];
    int tail;
    int head;
    unsigned count;
};
struct CFileStream { FILE *stream; };

extern "C" {
extern int g_tacticsMaxUpdatesPerFrame;
extern int g_mapViewY;
extern UnitList g_igiUnitGroups[10];
extern UnitList g_igiSelectedUnits;
extern TrailList g_igiPendingTrail;
extern GraphBitmap g_igiStaticBitmaps[8];
extern GraphBitmap provisional_cursorBitmap; // Existing binding, RVA 0x33f680.
extern BitmapFontSlot g_bitmapFontSlots[20];
void __fastcall Game_FreeSlot(void *slot);
void __fastcall IgiDisp_RefreshDirtyPanels();
void __fastcall IgiZone_NotifyActiveReverse(int event);

// RVA 0xd6c0, queue provisional_sub_d6c0. Exact DWORD equality, int result.
int __fastcall Tactics_UsesThreeUpdatesPerFrame() {
    return g_tacticsMaxUpdatesPerFrame == 3;
}
// RVA 0x16cd0, queue provisional_sub_16cd0. Ten 12-byte lists, then selection/trail.
void __fastcall IgiDisp_ClearUnitGroupsAndSelection() {
    UnitList *group = g_igiUnitGroups;
    do { UnitList_Clear(group++); } while (group < g_igiUnitGroups + 10);
    UnitList_Clear(&g_igiSelectedUnits);
    provisional_sub_56590(&g_igiPendingTrail);
}
// RVA 0x24ed0, queue provisional_sub_24ed0. Unsigned compare with 1 means zero.
int __fastcall KeyEventQueue_IsEmpty(KeyEventRingQueue *queue) {
    return queue->count == 0;
}
// RVA 0x28b10, queue provisional_sub_28b10. Pinned x86 signed wrap behavior.
int __fastcall IgiDisp_WorldYToPanelY(int worldY) {
    return worldY - g_mapViewY + 32;
}
// RVA 0x2a830. Font 1 width table at RVA 0x32c32c; ECX is full index.
int __fastcall IgiDisp_GetSingleByteCharWidth(unsigned int character) {
    return g_bitmapFontSlots[1].glyphWidths[character];
}
// RVA 0x313c0, queue provisional_sub_313c0. Tail dispatch preserves helper result.
void __fastcall IgiDisp_RefreshAndNotifyZones() {
    IgiDisp_RefreshDirtyPanels();
    IgiZone_NotifyActiveReverse(0);
}
// RVA 0x31e70, queue provisional_sub_31e70. FreeSlot zeros pixels before FreeBitmap.
void __fastcall IgiDisp_FreeStaticBitmaps() {
    GraphBitmap *bitmap = g_igiStaticBitmaps;
    do {
        Game_FreeSlot(bitmap);
        Graph_FreeBitmap(bitmap++);
    } while (bitmap < g_igiStaticBitmaps + 8);
}
// RVA 0x32270, queue provisional_sub_32270.
void __fastcall IgiDisp_FreeCursorBitmap() {
    Graph_FreeBitmap(&provisional_cursorBitmap);
}
// RVA 0x32590, queue provisional_sub_32590. CRT cdecl fflush returns int.
int __fastcall CFile_Flush(CFileStream *file) {
    return fflush(file->stream);
}
}
// Existing canonical ABI/name at 0x596a0; original spelling remains unknown.
int __fastcall provisional_font_596a0(int fontIndex, unsigned char first, unsigned char second);
extern "C" int __fastcall IgiDisp_GetMultiByteCharWidth(unsigned int character) {
    return provisional_font_596a0(1, (unsigned char)character, 0);
}

#include "unit_id_handle.h"
// Matches the existing Pathsrch.c owner views; entries are validated UnitIds.
struct PathSearchQueue {
    UnitId entries[1000];
    int tail;
    int head;
    unsigned count;
    int searchSteps;
};
// Pixmap.c load/save at 0x181e0/0x18320 pass pixels, width, height, palette
// to Bmp_Load/Bmp_Save. This is distinct from GraphBitmap's ownership flag.
struct Pixmap {
    unsigned char *pixels;
    int width;
    int height;
    unsigned char *palette;
};
extern "C" {
// RVA 0x5fb0, queue provisional_sub_5fb0; unsigned count < 1.
int __fastcall PathSearch_QueueIsEmpty(PathSearchQueue *queue) {
    return queue->count == 0;
}
// RVA 0x181d0, queue provisional_sub_181d0. Store order follows load commit.
void __fastcall Pixmap_Init(Pixmap *pixmap) {
    pixmap->pixels = 0;
    pixmap->palette = 0;
    pixmap->width = 0;
    pixmap->height = 0;
}
}
