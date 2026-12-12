#include "graph_draw.h"
#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x17f830, formerly provisional_sub_17f830.
// Existing external spellings are retained; these local names describe their
// observed roles in the quit confirmation renderer (not proven original names).
#define g_quitTextX data_20c1c0
#define g_quitTextY data_20c1c4
#define g_quitPanelX data_20c1cc
#define g_quitPanelY data_20c1d0
#define g_quitPanelWidth data_20c1d4
#define g_quitPanelHeight data_20c1d8
extern "C" {
extern int g_quitTextX, g_quitTextY;
extern int g_quitPanelX, g_quitPanelY, g_quitPanelWidth, g_quitPanelHeight;
extern char *g_shellTextCursor;
extern char g_shellTextBufferA[], g_shellTextBufferB[];
extern unsigned char g_paletteRemaps[];
extern const char g_shellQuitKeyLabel[], g_shellQuitMessageLabel[], g_shellStringFormat[];
__declspec(dllimport) int __cdecl sprintf(char *, const char *, ...);
int __fastcall provisional_sub_40dd0(const char *, char *, int, int);
void __fastcall provisional_sub_5a900(int, int, const char *, int, int, unsigned char *, void *, void *);
void __fastcall Graph_FillBitmapRect(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, int);
}

static __inline char *Shell_QuitLocalizedText(const char *label)
{
    g_shellTextCursor = g_shellTextCursor == g_shellTextBufferA
        ? g_shellTextBufferB : g_shellTextBufferA;
    g_shellTextCursor[0] = 0;
    provisional_sub_40dd0(label, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

extern "C" void __fastcall Shell_DrawQuitConfirmation()
{
    char key[100];
    char message[400];
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0,
        g_quitPanelX, g_quitPanelY, g_quitPanelWidth, g_quitPanelHeight, 0);
    sprintf(key, DR_STR(g_shellStringFormat, "%s"),
        Shell_QuitLocalizedText(DR_STR(g_shellQuitKeyLabel, "SS_REALLY_QUIT_KEY")));
    key[1] = 0;
    sprintf(message, Shell_QuitLocalizedText(DR_STR(g_shellQuitMessageLabel, "SS_REALLY_QUIT")), key);
    provisional_sub_5a900(g_quitTextX, g_quitTextY, message, 0, 0, g_paletteRemaps, 0, 0);
}
