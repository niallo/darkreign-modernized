// Independent reconstruction of decoded GOG 2.1.0.46 DKREIGN.EXE RVA 0x31ea0..0x32075 (469 bytes).
// Provisional symbol: provisional_sub_31ea0.
// Source unit evidence: D:\Dev\Projects\DarkReign\Igidisp.c (line 5717 in loadFont).
// External data bindings reuse existing names from config/bindings.json; original names remain provisional.
#include "game_error.h"
#include "graph.h"
#include "retail_strings.h"

struct IgiBitmapInput {
    const char *name;
    unsigned short width;
    unsigned short height;
    unsigned flags;
};

extern "C" {
extern IgiBitmapInput provisional_bitmapInputs[29];
extern GraphBitmap provisional_bitmaps[29];
extern int g_singleByteText;
extern char g_runLoadingRoot[];
extern char g_igiDirectory[];
extern const char provisional_suffix[];
extern const char provisional_empty[];
extern const char provisional_font0[];
extern const char provisional_font1[];
extern const char provisional_font2[];
extern const char provisional_fontFile[];
extern const char provisional_fontError[];
extern const char provisional_colorKey0[];
extern const char provisional_colorDefault0[];
extern const char provisional_colorKey1[];
extern const char provisional_colorDefault1[];

void __fastcall Igidisp_LoadBitmap(GraphBitmap *bitmap, const char *name, int width, int height);
void __fastcall Igi_LoadStaticBitmaps();
unsigned __fastcall Font_InitBitmapCache(unsigned capacity);
unsigned __fastcall Font_LoadBitmapSlot(const char *path, int index);
void __fastcall Path_JoinParts(char *output, const char *root, const char *subdir,
                               const char *name, const char *stem, const char *extension);
const unsigned char *__fastcall Text_LookUp(const char *key, int reportMissing, const char *fallback);
void __fastcall Font_SetAlternateColor(int index, unsigned char color);
}

static inline void loadIgiFontSlot(char *path, const char *fontName, int slotIndex) {
    Path_JoinParts(path, g_runLoadingRoot, g_igiDirectory, fontName,
                   DR_STR(provisional_empty, ""), DR_STR(provisional_suffix, ""));
    if (!Font_LoadBitmapSlot(path, slotIndex)) {
        g_errorFile = DR_STR(provisional_fontFile, "D:\\Dev\\Projects\\DarkReign\\Igidisp.c");
        g_errorLine = 5717;
        Game_Error(0, DR_STR(provisional_fontError, "Font file [%s]"), path);
    }
}

extern "C" void __fastcall Igidisp_LoadBitmapsAndFonts() {
    char path[260];
    for (unsigned short i = 0; i < 29; ++i) {
        Igidisp_LoadBitmap(&provisional_bitmaps[i], provisional_bitmapInputs[i].name,
                           provisional_bitmapInputs[i].width, provisional_bitmapInputs[i].height);
    }
    Igi_LoadStaticBitmaps();
    if (g_singleByteText) {
        Font_InitBitmapCache(38400);
        loadIgiFontSlot(path, DR_STR(provisional_font0, "font12w.pcx"), 0);
        loadIgiFontSlot(path, DR_STR(provisional_font1, "font12t.pcx"), 1);
        loadIgiFontSlot(path, DR_STR(provisional_font2, "font16.pcx"), 2);
    } else {
        Font_SetAlternateColor(
            0, *Text_LookUp(DR_STR(provisional_colorKey0, "IGI_FNT_WHITE_COLOUR"),
                            1, DR_STR(provisional_colorDefault0, "")));
        Font_SetAlternateColor(
            1, *Text_LookUp(DR_STR(provisional_colorKey1, "IGI_FNT_TEAM_COLOUR"),
                            1, DR_STR(provisional_colorDefault1, "")));
    }
}
