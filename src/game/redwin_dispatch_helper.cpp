#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x179d80, 0x179e7c) (252 bytes).
// Queue symbol: provisional_sub_179d80.
// Semantic name: Redwin_CreateTwoLineGraphicButton (creates a RedWin 'BTTN' control,
// loads its '.FLT' resource, attaches two stacked 'TEXT' label children split at
// half height, and configures its 'PIXL' graphic chunk and placement rectangle).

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
    const char *resourceName, unsigned int typeTag, void *existingHandle);

// RVA 0x18c360 (@Redwin_FindChunk@8)
RedwinPixelChunk *__fastcall Redwin_FindChunk(
    void *resourceHandle, unsigned int chunkTag);
}

extern "C" void *__fastcall Redwin_CreateTwoLineGraphicButton(
    void *parent,
    int x,
    int y,
    int width,
    int height,
    int buttonId,
    const char *topLabelText,
    const char *bottomLabelText,
    const char *resourceName,
    int spriteX,
    int spriteY) {
    void *button;
    void *resource;
    RedwinPixelChunk *chunk;

    button = RedWin_CreateControl(
        0x4254544e, parent, 0, x, y, width, height, buttonId, 0, 0, 0);
    if (button) {
        resource = Redwin_LoadResource(resourceName, 0x2e464c54, 0);
        Redwin_SendMessage(button, 0x80, (dr_iptr)resource, 0, 0, 0);
        chunk = Redwin_FindChunk(resource, 0x5049584c);
        RedWin_CreateControl(
            0x54455854, button, 0xa3, 0, 4, width, height / 2, (dr_iptr)topLabelText, 2, 3, 4);
        RedWin_CreateControl(
            0x54455854, button, 0xa3, 0, height / 2 - 3, width, height / 2, (dr_iptr)bottomLabelText, 2, 3, 4);
        if (chunk) {
            Redwin_SendMessage(button, 0x11, (dr_iptr)chunk, -1, -1, 0);
            Redwin_SendMessage(button, 0x12, spriteX, spriteY, chunk->width, chunk->height);
        }
    }
    return button;
}
