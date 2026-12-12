#include <string.h>
#include "graph.h"

#include "overlay_type.h"

extern "C" {
OverlayType g_overlayTypes[150];
int g_overlayTypeCount = 0;
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_overlayTypeLimitCondition[] = "nroverlaytypes<MAXOVERLAYTYPES";
extern const char g_overlayTypeLimitFile[] = "D:\\Dev\\Projects\\DarkReign\\Ovl.c";
}

extern "C" void __fastcall OverlayType_Reset(OverlayType *type, int index) {
    memset(type, 0, sizeof(*type));
    type->unknown00[0] = 0;
    type->name[0] = 0;
    type->bitmap.pixels = 0;
    type->bitmap.width = 0;
    type->bitmap.height = 0;
    type->unknown154[0] = 0;
    type->unknown154[1] = 0;
    type->unknown154[2] = 0;
    type->explosions = 0;
    type->index = index;
    type->unknown168[0] = 0;
    type->unknown168[1] = 0;
    type->unknown168[2] = 0;
    type->bitmap.externalPixels = 1;
    type->unknown168[3] = 0;
    type->flags &= ~1u;
    type->liveCount = 0;
    type->flags &= ~0x7f8u;
    type->flags &= ~4u;
    type->flags &= ~2u;
}

extern "C" OverlayType *__fastcall OverlayType_Allocate() {
    if (g_overlayTypeCount >= 150)
        Game_Assert(167, g_overlayTypeLimitFile, g_overlayTypeLimitCondition);
    OverlayType *type = &g_overlayTypes[g_overlayTypeCount];
    OverlayType_Reset(type, g_overlayTypeCount);
    ++g_overlayTypeCount;
    return type;
}

extern "C" void __fastcall OverlayType_FreeBitmap(OverlayType *type) {
    if (type->bitmap.pixels)
        Graph_FreeBitmap(&type->bitmap);
}

extern "C" int __fastcall OverlayType_GetCount() {
    return g_overlayTypeCount;
}

extern "C" int __fastcall OverlayType_FindIndex(const char *name) {
    for (int index = 0; index < g_overlayTypeCount; ++index) {
        if (_stricmp(g_overlayTypes[index].name, name) == 0)
            return index;
    }
    return -1;
}
