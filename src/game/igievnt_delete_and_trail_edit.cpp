// GOG 2.1.0.46 DKREIGN.EXE:
//   - RVA [0xba050, 0xba116) (198 bytes): @IgiEvnt_OnDeleteButton@4
//     Button callback for save-menu Delete button zone 0x07 ("IGI_MEDELE",
//     registered in IgiEvnt_InitMenuZones at RVA 0xbe882).
//   - RVA [0xb7a60, 0xb7ab1) (81 bytes): @IgiEvnt_OnTrailNameEdit@4
//     Edit-box callback for trail-name edit zone 0x41 (registered in
//     IgiEvnt_InitTrailZones at RVA 0xbefb1).
#include "win32_shims/io.h"
#include "igievnt_button_callbacks.h"
#include "retail_strings.h"

struct Slist {
    unsigned char unknown00[0x38];
    int scrollY; // +0x38
};

extern "C" {
// Bound retail globals:
extern Slist *g_igiSaveListBox;       // .data RVA 0x3474fc (_g_igiSaveListBox)
extern char g_igiSaveFilenameBuf[];   // .data RVA 0x347500 (_g_igiSaveFilenameBuf)
extern char g_saveDirectory[];        // .data RVA 0x34e300 (_g_saveDirectory)

// Retail .data strings for Path_JoinParts in IgiEvnt_OnDeleteButton
// (proposed bindings for unbound retail .data literals):
extern const char g_igiDeleteSaveExtension[];   // .data RVA 0x1f9dfc (".sav")
extern const char g_igiDeleteSaveSecondPart[];  // .data RVA 0x1f9e04 ("")
extern const char g_igiDeleteSaveFirstPart[];   // .data RVA 0x1f9e08 ("")

// Claimed/bound callees:
void __fastcall Path_JoinParts(char *destination, const char *root,
                               const char *first, const char *second,
                               const char *name, const char *extension); // RVA 0x3f730
void __fastcall Slist_Clear(Slist *list);                                // RVA 0x34f60
// Semantic alias for claimed @provisional_Slist_c_routine_at_0x34fe0@8 (RVA 0x34fe0):
int __fastcall provisional_Slist_c_routine_at_0x34fe0(Slist *list, const char *directory);
int __fastcall Slist_Scroll(Slist *list, int dx, int dy);                // RVA 0x35510
void __fastcall IgiDisp_DrawEditBoxZone(int zoneId);                     // RVA 0x2e690

// Unbound callees (proposed bindings):
unsigned char __fastcall IgiEvnt_HandleEditBoxEvent(int zoneId);         // RVA 0xb25b0
int __fastcall Slist_SetSelectedItem(void *list, const char *text,
                                     void *data, int itemId, int width); // RVA 0x35750
}

extern "C" void __fastcall IgiEvnt_OnDeleteButton(int event)
{
    char savePath[260];

    IgiZone_Invalidate(7);
    if (IgiEvnt_HandleButtonEvent(7, event, 0) == 1) {
        char *cursor = g_igiSaveFilenameBuf;
        int done = 0;
        while (!done) {
            if (*cursor == '.') {
                done = 1;
                *cursor = '\0';
            } else if (*cursor == '\0') {
                done = 1;
            } else {
                cursor++;
            }
        }

        Path_JoinParts(savePath,
                       g_saveDirectory,
                       DR_STR(g_igiDeleteSaveFirstPart, ""),
                       DR_STR(g_igiDeleteSaveSecondPart, ""),
                       g_igiSaveFilenameBuf,
                       DR_STR(g_igiDeleteSaveExtension, ".sav"));
        _unlink(savePath);

        int savedScrollY = g_igiSaveListBox->scrollY;
        Slist_Clear(g_igiSaveListBox);
        provisional_Slist_c_routine_at_0x34fe0(g_igiSaveListBox, g_saveDirectory);
        Slist_Scroll(g_igiSaveListBox, 0, savedScrollY);
        IgiZone_Invalidate(9);
    }
}

extern "C" void __fastcall IgiEvnt_OnTrailNameEdit(int event)
{
    switch (event) {
    case 0:
        IgiDisp_DrawEditBoxZone(0x41);
        break;
    case 2:
        if (g_igiSelectedTrailIndex != -1) {
            if (IgiEvnt_HandleEditBoxEvent(0x41)) {
                Slist_SetSelectedItem(g_igiTrailListBox,
                                      g_igiTrailNameBuf,
                                      0,
                                      g_igiSelectedGlobalTrailNum,
                                      0);
                IgiZone_Invalidate(0x42);
            }
        }
        break;
    }
}
