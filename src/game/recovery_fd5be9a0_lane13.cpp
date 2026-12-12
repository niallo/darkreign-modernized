#include "state_views.h"
// GOG 2.1.0.46 DKREIGN.EXE, lane13. Names describe observed roles;
// original names of these queued provisional_sub routines are unknown.
#include "graph_draw.h"
#include "ui_list_base.h"
#include "editor_string.h"
#include "retail_strings.h"

// Same linked-node / secondary UiBounds layout as ui_menu_widget_ctor.cpp.
// Baud menu construction at RVA 0x1703a9 initializes label at +0x2c.
struct MenuTextItem {
    const void **vtable;
    MenuTextItem *next;
    MenuTextItem *previous;
    UiBounds bounds;
    unsigned int flags;
    int reservedState;
    int value;
    EditorString label;
};
extern "C" {
// Constant-return slots: interpretation as dimensions remains provisional.
int __fastcall MultiMenuSerial_GetFixedWidth() { return 585; } // 0x16cf20
int __fastcall MultiMenuSerial_GetFixedHeight() { return 16; } // 0x16cf30
int __fastcall UiMenuItem_GetWidth(MenuTextItem *item) { return item->bounds.width; } // 0x172770
int __fastcall UiMenuItem_GetHeight(MenuTextItem *item) { return item->bounds.height; } // 0x172780
char *__fastcall UiMenuItem_GetLabel(MenuTextItem *item) { return item->label.text; } // 0x172790
int __fastcall MultiMenuIpx_GetFixedWidth() { return 360; } // 0x1756f0
int __fastcall MultiMenuIpx_GetFixedHeight() { return 20; } // 0x175700
int __fastcall MultiMenuActiveNet_GetFixedWidth() { return 360; } // 0x178300
int __fastcall MultiMenuActiveNet_GetFixedHeight() { return 20; } // 0x178310

struct EditBox;
extern int g_saveClearLeft, g_saveClearTop, g_saveClearWidth, g_saveClearHeight;
// Semantic local spellings preserve the already registered COFF identities.
#define g_savePromptClearLeft data_20c1cc
#define g_savePromptClearTop data_20c1d0
#define g_savePromptClearWidth data_20c1d4
#define g_savePromptClearHeight data_20c1d8
extern int g_savePromptClearLeft, g_savePromptClearTop, g_savePromptClearWidth, g_savePromptClearHeight;
void __fastcall Graph_FillBitmapRect(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, int);
void __fastcall EditBox_Draw(EditBox *);
void __fastcall SaveDialog_RedrawNameEdit(EditBox *edit) { // 0x17cbc0
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0,
        g_saveClearLeft, g_saveClearTop, g_saveClearWidth, g_saveClearHeight, 0);
    EditBox_Draw(edit);
}
void __fastcall ShellSaveDialog_RedrawNameEdit(EditBox *edit) { // 0x17f7f0
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0,
        g_savePromptClearLeft, g_savePromptClearTop, g_savePromptClearWidth, g_savePromptClearHeight, 0);
    EditBox_Draw(edit);
}
extern const char g_shellSaveEmptyName[], g_shellSaveDialogExtension[], g_shellSaveEmptySubdirectory[], g_shellSaveEmptyDrive[];
extern char g_saveDirectory[], g_scenarioBaseName[];
#define g_shellSavePromptState data_20bfd4
extern int g_shellSavePromptState;
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
// Reuse the admitted callee's existing identity, with a semantic source spelling.
#define Save_WriteGame provisional_Save_c_routine_at_0x8f6b0
int __fastcall Save_WriteGame(const char *, int);
int __fastcall ShellSaveDialog_SaveName(int *editing, const char *name) { // 0x17f760
    char path[260];
    char firstCharacter = *name;
    if (firstCharacter == *DR_STR(g_shellSaveEmptyName, "")) {
        *editing = 0;
        return 0;
    }
    Path_JoinParts(path, g_saveDirectory,
        DR_STR(g_shellSaveEmptyDrive, ""), DR_STR(g_shellSaveEmptySubdirectory, ""),
        name, DR_STR(g_shellSaveDialogExtension, ".sav"));
    g_scenarioBaseName[0] = 0;
    g_shellPendingTransition = 1;
    int result = Save_WriteGame(path, 1);
    g_shellPendingTransition = 0;
    *editing = 0;
    g_shellSavePromptState = 0;
    return result;
}
}
