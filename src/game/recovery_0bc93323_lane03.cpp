// GOG 2.1.0.46 decoded DKREIGN.EXE. Names describe observed effects;
// no-op lifecycle roles and original source names remain unknown.
#include <string.h>
#include "retail_strings.h"
#include "game_error.h"
#include "tile_raster.h"

// Owner view reused from src/slist_get_selected_item.cpp; shared-header
// promotion is reserved to integration. All accessed fields have named roles.
struct SlistItem {
    char *text;
    void *data;
    int itemId, selected, width;
};
struct Slist {
    void *items;
    int left, top, right, bottom;
    int flags, font, selectedFont, columns, columnWidth, itemHeight;
    int defaultColumnWidth, selectedPos, scrollX, scrollY;
    int bgColor, selectedBgColor;
    void *drawFn, *deleteFn;
    SlistItem *selectedItem;
};
extern "C" {
extern int g_mapViewX;
extern char driverName[];
extern signed char g_apEnabledFlag;
extern int g_mapHvaActiveCount, g_mapHvaRate, g_mapHvaEnabled;
extern int g_mapIdLookup[400];
extern int proposed_counts[];
extern const char retail_source_path_001d4678[];
extern const char g_utilsErrorFormat[]; // proposed binding RVA 0x1d469c
int __fastcall Tile_GetHvaActiveCount();
int __fastcall Tile_GetHvaRate();

// Queue provenance: provisional_sub_25180, _26b30, _26d40, _27e60.
// Each consists solely of RET; no incoming direct calls were found by xrefs.
void __fastcall Key_NoOperation() {}
void __fastcall Debug_AllocationNoOperation() {}
void __fastcall Debug_NumericTreeNoOperation() {}
void __fastcall Debug_ModuleNoOperation() {}

// RVA 0x28b00, provisional_sub_28b00. ECX is a scalar pixel coordinate.
int __fastcall Map_WorldToViewX(int worldX) { return worldX - g_mapViewX; }

// RVA 0x30920, provisional_sub_30920. Packed 5:5:5 RGB lookup index.
int __fastcall Palette_LookupRgb555(int red, int green, int blue)
{
    return g_paletteRgb555[((red << 5) + green << 5) + blue];
}
// RVA 0x345e0, provisional_sub_345e0. Returns address, not first character.
char *__fastcall Sound_GetDriverName() { return driverName; }

// RVA 0x356f0, provisional_sub_356f0. Neighbor selection writes +0x4c;
// RVA 0x35700 independently identifies the entry's first field as text.
char *__fastcall Slist_GetSelectedText(Slist *list)
{
    if (list->selectedItem) return list->selectedItem->text;
    return 0;
}
// RVA 0x35b30, provisional_sub_35b30. Signed byte extension is deliberate.
int __fastcall Ap_GetEnabledFlag() { return g_apEnabledFlag; }

// RVA 0x3cf10, provisional_sub_3cf10. Keep intermediate global stores:
// both getter calls and all table/global operand identities are retail-bound.
void __fastcall Map_ResetHvaState()
{
    memset(g_mapIdLookup, 0xff, sizeof(g_mapIdLookup));
    g_mapHvaActiveCount = Tile_GetHvaActiveCount();
    g_mapHvaActiveCount = g_mapHvaActiveCount > 0 ? g_mapHvaActiveCount : 0;
    g_mapHvaActiveCount = g_mapHvaActiveCount < 80 ? g_mapHvaActiveCount : 80;
    g_mapHvaRate = Tile_GetHvaRate();
    g_mapHvaRate = g_mapHvaRate > 1 ? g_mapHvaRate : 1;
    g_mapHvaEnabled = 0;
}
// RVA 0x3ee70, provisional_sub_3ee70. Utils.c diagnostic line 427.
// EAX is the error reporter result, forwarded by the frame-free retail body.
unsigned __fastcall Utils_ReportError(const char *message, int code)
{
    g_errorFile = DR_STR(retail_source_path_001d4678, "D:\\Dev\\Projects\\DarkReign\\Utils.c");
    g_errorLine = 427;
    return Game_Error(4, DR_STR(g_utilsErrorFormat, "Error: %s [%d]"), message, code);
}
// RVA 0x4a6b0, provisional_sub_4a6b0. Only AL is the boolean return value.
unsigned char __fastcall Building_HasPending(int player) { return proposed_counts[player] > 0; }
}
