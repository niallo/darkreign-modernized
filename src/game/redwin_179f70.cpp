#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x179f70, 0x17a041) (209 bytes).
// Queue symbol: provisional_sub_179f70.
// Semantic name: Shell_CreateGraphicButton (creates a RedWin 'BTTN' control,
// loads a '.FLT' graphic resource, attaches it and its 'PIXL' chunk, creates a
// child 'TEXT' label control, and sets the button graphic bounds divided by
// frameCount).

struct RedwinPixelChunk {
    unsigned char header[12];
    unsigned short width;   // +0x0c
    unsigned short height;  // +0x0e
};

extern "C" {
// RVA 0x188f80 (@Redwin_SendMessage@24)
int __fastcall Redwin_SendMessage(
    void *window, unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x18ae70 (@RedWin_CreateControl@44)
void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x18c210 (@Redwin_LoadResource@12)
void *__fastcall Redwin_LoadResource(
    const char *resourceName, unsigned int typeTag, int flags);

// RVA 0x18c360 (@Redwin_FindChunk@8)
RedwinPixelChunk *__fastcall Redwin_FindChunk(
    void *resourceHandle, unsigned int chunkTag);
}

extern "C" void *__fastcall Shell_CreateGraphicButton(
    void *parentWindow,
    int x,
    int y,
    int width,
    int height,
    int buttonId,
    const char *labelText,
    const char *resourceName,
    int artX,
    int artY,
    int frameCount) {
    void *button = RedWin_CreateControl(
        0x4254544e, parentWindow, 0, x, y, width, height, buttonId, 0, 0, 0);
    if (button) {
        void *resource = Redwin_LoadResource(resourceName, 0x2e464c54, 0);
        Redwin_SendMessage(button, 0x80, (dr_iptr)resource, 0, 0, 0);
        RedwinPixelChunk *pixelChunk = Redwin_FindChunk(resource, 0x5049584c);
        RedWin_CreateControl(
            0x54455854, button, 0xa3, 0, 0, width, height, (dr_iptr)labelText, 2, 3, 4);
        if (pixelChunk) {
            Redwin_SendMessage(button, 0x11, (dr_iptr)pixelChunk, 0, 0, 0);
            Redwin_SendMessage(
                button, 0x12, artX, artY, pixelChunk->width, pixelChunk->height / frameCount);
        }
    }
    return button;
}
