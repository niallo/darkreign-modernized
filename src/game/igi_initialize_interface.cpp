// Independent reconstruction of decoded GOG 2.1.0.46 DKREIGN.EXE RVA 0x32280.
// Names prefixed provisional express operand roles, not recovered original names.
#include "graph.h"
#include "game_error.h"
struct BitmapInput { const char *name; unsigned short width, height; unsigned flags; };
extern "C" {
extern BitmapInput provisional_bitmapInputs[29];
extern GraphBitmap provisional_bitmaps[29], provisional_cursorBitmap;
extern int g_singleByteText;
extern char g_runLoadingRoot[], g_igiDirectory[];
extern const char provisional_suffix[], provisional_empty[], provisional_font0[], provisional_font1[], provisional_font2[];
extern const char provisional_fontFile[], provisional_fontError[], provisional_colorKey0[], provisional_colorDefault0[];
extern const char provisional_colorKey1[], provisional_colorDefault1[], provisional_bitmapFile[], provisional_bitmapError[];
void __fastcall Igi_InitDisplayState();
void __fastcall Igidisp_LoadBitmap(GraphBitmap *, const char *, int, int);
void __fastcall Igi_LoadStaticBitmaps();
void __fastcall Font_InitBitmapCache(unsigned);
unsigned __fastcall Font_LoadBitmapSlot(const char *, int);
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
const unsigned char *__fastcall Text_LookUp(const char *, int, const char *);
void __fastcall Font_SetAlternateColor(int, unsigned char);
void __fastcall Minimap_Initialize();
void __fastcall Graph_ScaleBitmapHelper(GraphBitmap *);
int __fastcall NetSession_IsActive();
void __fastcall Net_SetChatMessageCallback(void (__fastcall *)());
void __fastcall Net_SetChatSpecialCallback(void (__fastcall *)());
void __fastcall Chat_PostMessageAndCheckCheat();
void __fastcall Igizone_ResetNetworkPause();
void __fastcall IgiEvnt_SetNetPauseState();
void __fastcall Mouse_SetPosition(int, int);
}
static inline void loadFont(char *path, const char *name, int slot) {
    Path_JoinParts(path, g_runLoadingRoot, g_igiDirectory, name, provisional_empty, provisional_suffix);
    if (!Font_LoadBitmapSlot(path, slot)) {
        g_errorFile = provisional_fontFile;
        g_errorLine = 5717;
        Game_Error(0, provisional_fontError, path);
    }
}
extern "C" void __fastcall provisional_sub_32280() {
    char path[260];
    Igi_InitDisplayState();
    for (unsigned short i = 0; i < 29; ++i)
        Igidisp_LoadBitmap(&provisional_bitmaps[i], provisional_bitmapInputs[i].name,
                           provisional_bitmapInputs[i].width, provisional_bitmapInputs[i].height);
    Igi_LoadStaticBitmaps();
    if (g_singleByteText) {
        Font_InitBitmapCache(38400);
        loadFont(path, provisional_font0, 0);
        loadFont(path, provisional_font1, 1);
        loadFont(path, provisional_font2, 2);
    } else {
        Font_SetAlternateColor(0, *Text_LookUp(provisional_colorKey0, 1, provisional_colorDefault0));
        Font_SetAlternateColor(1, *Text_LookUp(provisional_colorKey1, 1, provisional_colorDefault1));
    }
    Minimap_Initialize();
    if (!Graph_InitBitmap(&provisional_cursorBitmap, 64, 50, 0)) {
        g_errorFile = provisional_bitmapFile;
        g_errorLine = 5980;
        Game_Error(4, provisional_bitmapError);
    }
    Graph_ScaleBitmapHelper(&provisional_cursorBitmap);
    if (NetSession_IsActive()) {
        Net_SetChatMessageCallback(Chat_PostMessageAndCheckCheat);
        Igizone_ResetNetworkPause();
        Net_SetChatSpecialCallback(IgiEvnt_SetNetPauseState);
    }
    Mouse_SetPosition(224, 256);
}

// Original name unknown. No arguments at caller RVA 0x16db6; plain RET at 0x32587.
// Bitmap array bounds and 16-byte stride follow the decoded cleanup loops.
extern "C" {
extern GraphBitmap g_overviewBitmap, g_overviewTerrain, g_igiStaticBitmaps[8];
void __fastcall Game_FreeSlot(void *);
void __fastcall Font_FreeBitmapCache();
void __fastcall Font_ReleaseSingleByteSlot(int);
void __fastcall Igizone_ShutdownNetworkPause();
}
extern "C" void __fastcall provisional_sub_324e0() {
    Graph_FreeBitmap(&g_overviewBitmap);
    Graph_FreeBitmap(&g_overviewTerrain);
    for (GraphBitmap *bitmap = g_igiStaticBitmaps;
         bitmap < g_igiStaticBitmaps + 8; ++bitmap) {
        Game_FreeSlot(bitmap);
        Graph_FreeBitmap(bitmap);
    }
    if (g_singleByteText) {
        Font_ReleaseSingleByteSlot(2);
        Font_ReleaseSingleByteSlot(1);
        Font_ReleaseSingleByteSlot(0);
        Font_FreeBitmapCache();
    }
    for (unsigned short i = 0; i < 29; ++i) {
        Game_FreeSlot(&provisional_bitmaps[i]);
        Graph_FreeBitmap(&provisional_bitmaps[i]);
    }
    Graph_FreeBitmap(&provisional_cursorBitmap);
    if (NetSession_IsActive()) {
        Net_SetChatSpecialCallback(0);
        Igizone_ShutdownNetworkPause();
    }
}
