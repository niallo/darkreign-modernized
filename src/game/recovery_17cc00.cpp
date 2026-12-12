#include <string.h>
#include <stdio.h>
#include "retail_strings.h"
#include "graph_draw.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x17cc00, queue provisional_sub_17cc00.
// Register inputs are an activation flag pointer and save name; three stack
// inputs are the edit box, output text and prompt-length destination.
struct EditBox;
extern "C" {
extern char *g_shellTextCursor;
extern char g_shellTextBufferA[], g_shellTextBufferB[];
extern const char g_savePromptName[], g_savePromptFormat[], g_saveFileSuffix[], g_savePromptLengthName[];
extern int g_saveEditLeft, g_saveEditTop, g_saveEditWidth;
extern int g_saveClearLeft, g_saveClearTop, g_saveClearWidth, g_saveClearHeight;
int __fastcall provisional_sub_40dd0(const char *, char *, int, int);
void __fastcall EditBox_Init(EditBox *, int, int, int, unsigned char, char *, unsigned short, int, int, int, int);
void __fastcall EditBox_Draw(EditBox *);
void __fastcall Graph_FillBitmapRect(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, int);
}
static inline const char *SaveDialog_Lookup(const char *key) {
    g_shellTextCursor = g_shellTextCursor == g_shellTextBufferA ? g_shellTextBufferB : g_shellTextBufferA;
    *g_shellTextCursor = 0;
    provisional_sub_40dd0(key, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}
extern "C" void __fastcall SaveDialog_InitName(int *active, const char *saveName,
    EditBox *editBox, char *text, int *promptLength) {
    *active = 1;
    sprintf(text, DR_STR(g_savePromptFormat, "%s %s"),
        SaveDialog_Lookup(DR_STR(g_savePromptName, "SS_SAVE_PROMPT")), saveName);
    strlen(text); // Retail also performs an unused strlen before the suffix check.
    if (!memcmp(DR_STR(g_saveFileSuffix, ".sav"), text + strlen(text) - 4, 5))
        text[strlen(text) - 4] = 0;
    *promptLength = strlen(SaveDialog_Lookup(DR_STR(g_savePromptLengthName, "SS_SAVE_PROMPT"))) + 1;
    EditBox_Init(editBox, g_saveEditLeft, g_saveEditTop, g_saveEditWidth,
        1, text, 65535, strlen(text), *promptLength, 239, 0);
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, g_saveClearLeft,
        g_saveClearTop, g_saveClearWidth, g_saveClearHeight, 0);
    EditBox_Draw(editBox);
}
