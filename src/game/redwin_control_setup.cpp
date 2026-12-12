#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x17a1c0, 0x17a627) (1127 bytes).
// Queue symbol: provisional_sub_17a1c0.
// Semantic name: Shell_CreateNavigationButtons (creates the four directional cube
// navigation buttons and their localized text overlays on a shell screen).

#include "header_settings.h"

struct RedwinPixelChunk {
    unsigned char header[12];
    unsigned short width;   // +0x0c
    unsigned short height;  // +0x0e
};

extern "C" {
// RVA 0x40dd0 (@TextTable_Lookup@16)
int __fastcall provisional_sub_40dd0(const char *key, char *outBuffer, int maxLength, int flags);

// RVA 0x188f80 (@Redwin_SendMessage@24)
int __fastcall Redwin_SendMessage(
    void *window, unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x18ae70 (@RedWin_CreateControl@44)
void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x18c360 (@Redwin_FindChunk@8)
RedwinPixelChunk *__fastcall Redwin_FindChunk(void *resourceHandle, unsigned int chunkTag);

extern ShellHeaderSettings headerSettings; // RVA 0x20c220 (_headerSettings)
extern char *g_shellTextCursor;            // RVA 0x20c210 (_g_shellTextCursor)
extern void *g_shellCubeUp;                // RVA 0x20c6e0 (_g_shellCubeUp)
extern void *g_shellCubeDown;              // RVA 0x20c6e4 (_g_shellCubeDown)
extern void *g_shellCubeLeft;              // RVA 0x20c6e8 (_g_shellCubeLeft)
extern void *g_shellCubeRight;             // RVA 0x20c6ec (_g_shellCubeRight)
extern void *g_shellMouseDown;             // RVA 0x20c6f0 (_g_shellMouseDown)
extern char g_shellTextBufferA[];          // RVA 0x312a18 (_g_shellTextBufferA)
extern char g_shellTextBufferB[];          // RVA 0x312dc0 (_g_shellTextBufferB)
extern int g_singleByteText;               // RVA 0x32bfe0 (_g_singleByteText)
}

static inline char *Shell_LookupButtonText(const char *labelKey) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(labelKey, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

extern "C" void __fastcall Shell_CreateNavigationButtons(
    void *parentWindow,
    const char *topLabelKey,
    const char *bottomLabelKey,
    const char *leftLabelKey,
    const char *rightLabelKey) {
    RedwinPixelChunk *chunk;
    void *button;

    if (topLabelKey) {
        chunk = Redwin_FindChunk(g_shellCubeUp, 0x5049584c);
        if (chunk) {
            button = RedWin_CreateControl(
                0x4254544e, parentWindow, 0, 0x118, 0, 0x50, 0x32, 0x64, 0, 0, 0);
            Redwin_SendMessage(button, 0x11, (dr_iptr)chunk, -1, -1, 0);
            Redwin_SendMessage(button, 0x12, 0x122, 0, chunk->width, chunk->height);
            if (g_singleByteText) {
                RedWin_CreateControl(
                    0x54455854, button, 0x23, 0x28, 0x19, 0, 0,
                    (dr_iptr)Shell_LookupButtonText(topLabelKey), 2, 3, 4);
            } else {
                RedWin_CreateControl(
                    0x54455854, button, 0x23, 0x28, 0x21, 0, 0,
                    (dr_iptr)Shell_LookupButtonText(topLabelKey), 2, 3, 4);
            }
        }
    }

    if (bottomLabelKey) {
        if (headerSettings.currentScreen == 0x19) {
            chunk = Redwin_FindChunk(g_shellMouseDown, 0x5049584c);
        } else {
            chunk = Redwin_FindChunk(g_shellCubeDown, 0x5049584c);
        }
        if (chunk) {
            button = RedWin_CreateControl(
                0x4254544e, parentWindow, 0, 0x118, 0x1ae, 0x50, 0x32, 0x65, 0, 0, 0);
            Redwin_SendMessage(button, 0x11, (dr_iptr)chunk, -1, -1, 0);
            if (headerSettings.currentScreen == 0x19) {
                Redwin_SendMessage(button, 0x12, 0x122, 0x1bd, chunk->width, chunk->height);
            } else {
                Redwin_SendMessage(button, 0x12, 0x122, 0x1bd, chunk->width, chunk->height);
            }
            if (g_singleByteText) {
                RedWin_CreateControl(
                    0x54455854, button, 0x63, 0x28, 0x1b, 0, 0,
                    (dr_iptr)Shell_LookupButtonText(bottomLabelKey), 2, 3, 4);
            } else {
                RedWin_CreateControl(
                    0x54455854, button, 0x63, 0x28, 0x17, 0, 0,
                    (dr_iptr)Shell_LookupButtonText(bottomLabelKey), 2, 3, 4);
            }
        }
    }

    if (leftLabelKey) {
        chunk = Redwin_FindChunk(g_shellCubeLeft, 0x5049584c);
        if (chunk) {
            button = RedWin_CreateControl(
                0x4254544e, parentWindow, 0, 0, 0xc8, 0x50, 0x50, 0x66, 0, 0, 0);
            Redwin_SendMessage(button, 0x11, (dr_iptr)chunk, -1, -1, 0);
            Redwin_SendMessage(button, 0x12, 0, 0xd2, chunk->width, chunk->height);
            if (g_singleByteText) {
                RedWin_CreateControl(
                    0x54455854, button, 0x83, 0x25, 0x28, 0, 0,
                    (dr_iptr)Shell_LookupButtonText(leftLabelKey), 2, 3, 4);
            } else {
                RedWin_CreateControl(
                    0x54455854, button, 0x83, 0x21, 0x28, 0, 0,
                    (dr_iptr)Shell_LookupButtonText(leftLabelKey), 2, 3, 4);
            }
        }
    }

    if (rightLabelKey) {
        chunk = Redwin_FindChunk(g_shellCubeRight, 0x5049584c);
        if (chunk) {
            button = RedWin_CreateControl(
                0x4254544e, parentWindow, 0, 0x230, 0xc8, 0x50, 0x50, 0x67, 0, 0, 0);
            Redwin_SendMessage(button, 0x11, (dr_iptr)chunk, -1, -1, 0);
            Redwin_SendMessage(button, 0x12, 0x253, 0xd2, chunk->width, chunk->height);
            RedWin_CreateControl(
                0x54455854, button, 0x93, 0x2f, 0x28, 0, 0,
                (dr_iptr)Shell_LookupButtonText(rightLabelKey), 2, 3, 4);
        }
    }
}
