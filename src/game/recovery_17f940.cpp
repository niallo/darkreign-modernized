// GOG 2.1.0.46 DKREIGN.EXE RVA 0x17f940, queue provisional_sub_17f940.
// Semantic name describes observed save-name prompt preparation; original unknown.
#include <string.h>
#include <stdio.h>
#include "retail_strings.h"
struct EditBox;
extern "C" {
extern char *g_shellTextCursor;
extern char g_shellTextBufferA[], g_shellTextBufferB[];
// Existing geometry bindings, retained without introducing duplicate RVA aliases.
extern int data_20c1c0, data_20c1c4, data_20c1c8;
extern int data_20c1cc, data_20c1d0, data_20c1d4, data_20c1d8;
extern const char g_savePromptKey[], g_saveNameFormat[], g_saveExtension[], g_savePromptRepeatKey[];
int __fastcall provisional_sub_40dd0(const char *, char *, int, int);
void __fastcall EditBox_Init(EditBox *, int, int, int, unsigned char, char *, unsigned short, int, int, int, int);
void __fastcall EditBox_Draw(EditBox *);
void *__fastcall Graph_GetDrawBitmap();
void __fastcall Graph_FillBitmapRect(void *, void *, void *, int, int, int, int, int);
}
static inline char *SaveDialog_Localize(const char *key) {
    g_shellTextCursor = g_shellTextCursor == g_shellTextBufferA ? g_shellTextBufferB : g_shellTextBufferA;
    g_shellTextCursor[0] = 0;
    provisional_sub_40dd0(key, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}
extern "C" void __fastcall SaveDialog_PrepareNameEdit(int *editing, const char *name,
    EditBox *editBox, char *text, int *minimumPosition) {
    *editing = 1;
    sprintf(text, DR_STR(g_saveNameFormat, "%s %s"),
        SaveDialog_Localize(DR_STR(g_savePromptKey, "SS_SAVE_PROMPT")), name);
    // Retail performs an additional unused strlen before testing the suffix.
    strlen(text);
    if (!memcmp(text + strlen(text) - 4, DR_STR(g_saveExtension, ".sav"), 5))
        text[strlen(text) - 4] = 0;
    *minimumPosition = strlen(SaveDialog_Localize(DR_STR(g_savePromptRepeatKey, "SS_SAVE_PROMPT"))) + 1;
    EditBox_Init(editBox, data_20c1c0, data_20c1c4, data_20c1c8,
        1, text, 0xffff, strlen(text), *minimumPosition, 239, 0);
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0,
        data_20c1cc, data_20c1d0, data_20c1d4, data_20c1d8, 0);
    EditBox_Draw(editBox);
}
