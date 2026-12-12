#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x179e80, 0x179f66) (230 bytes).
// Queue symbol: provisional_sub_179e80.
// Semantic name: Redwin_CreatePositionedGraphicButton (creates a RedWin 'BTTN'
// control, loads its '.FLT' graphic resource, attaches a 'TEXT' label child at
// (labelX, labelY) or centered if both are negative, and configures its 'PIXL'
// graphic chunk and placement rectangle).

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

extern "C" void *__fastcall Redwin_CreatePositionedGraphicButton(
    void *parent,
    int x,
    int y,
    int width,
    int height,
    int buttonId,
    const char *labelText,
    int labelX,
    int labelY,
    const char *resourceName,
    int spriteX,
    int spriteY) {
    void *button = RedWin_CreateControl(
        0x4254544e, parent, 0, x, y, width, height, buttonId, 0, 0, 0);
    if (button) {
        void *resource = Redwin_LoadResource(resourceName, 0x2e464c54, 0);
        Redwin_SendMessage(button, 0x80, (dr_iptr)resource, 0, 0, 0);
        RedwinPixelChunk *chunk = Redwin_FindChunk(resource, 0x5049584c);
        int textStyle = 3;
        if (labelX < 0 && labelY < 0) {
            textStyle = 0xa3;
            labelX = 0;
            labelY = 0;
        }
        RedWin_CreateControl(
            0x54455854, button, textStyle, labelX, labelY, width, height,
            (dr_iptr)labelText, 2, 3, 4);
        if (chunk) {
            Redwin_SendMessage(button, 0x11, (dr_iptr)chunk, -1, -1, 0);
            Redwin_SendMessage(
                button, 0x12, spriteX, spriteY, chunk->width, chunk->height);
        }
    }
    return button;
}
