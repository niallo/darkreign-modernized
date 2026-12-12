// LP64 override for src/ovl_remove_overlay_effect.cpp (Ovl_RemoveOverlayEffect, RVA 0x768f0).
// On LP64, OverlayEffect::name is an 8-byte char* (not two unsigned shorts),
// so width, height, and data sit at +8, +10, and +16.

#include "retail_strings.h"

struct OverlayEffectEntry {
    char *name;
    short width;
    short height;
    unsigned char *data;
};

struct MapTileCell {
    unsigned char pad0[0x0c];
    unsigned short shade : 5;
    unsigned short otherBits : 11;
};

extern "C" {
OverlayEffectEntry *__fastcall provisional_overlay_lookup_at_16510(const char *name);
int __fastcall Map_IsInteriorTile(int tileX, int tileY);
MapTileCell *__fastcall Line_MapElementAt(int tileX, int tileY, const char *file, int line);
void __fastcall Map_SetTileEffect(int tileX, int tileY, int effect);
void __cdecl Game_Error(int level, const char *fmt, ...);

extern const char *g_errorFile;
extern int g_errorLine;
extern unsigned char g_suppressDisplayState;

extern const char retail_source_path_001e8524[];
extern const char retail_source_path_001e8544[];
extern const char g_ovlErrNoOverlayEffectsEntry[];
}

extern "C" void __fastcall Ovl_RemoveOverlayEffect(const char *name, int baseX, int baseY) {
    OverlayEffectEntry *entry = provisional_overlay_lookup_at_16510(name);
    if (entry != 0) {
        unsigned char *data = entry->data;
        for (int y = 0; y < entry->height; y++) {
            int tileY = baseY + y;
            for (int x = 0; x < entry->width; x++) {
                int tileX = baseX + x;
                if (Map_IsInteriorTile(tileX, tileY)) {
                    MapTileCell *cell = Line_MapElementAt(
                        tileX,
                        tileY,
                        DR_STR(retail_source_path_001e8524, "D:\\Dev\\Projects\\DarkReign\\Ovl.c"),
                        843);
                    if (*data != 0x1f) {
                        Map_SetTileEffect(tileX, tileY, 0x1f);
                    }
                    data++;
                    int shade = (int)cell->shade - (int)(*data);
                    data++;
                    if (!g_suppressDisplayState) {
                        if (shade <= 0) {
                            shade = 0;
                        }
                        if (shade >= 16) {
                            shade = 16;
                        }
                        cell->shade = (unsigned short)shade;
                    }
                }
            }
        }
    } else {
        g_errorFile = DR_STR(retail_source_path_001e8544, "D:\\Dev\\Projects\\DarkReign\\Ovl.c");
        g_errorLine = 862;
        Game_Error(
            4,
            DR_STR(g_ovlErrNoOverlayEffectsEntry, "No overlay effects entry for [%s]"),
            name);
    }
}
