#include "dr_types.h"
// Clean-room recovery of Redwin_CreateGraphicButton_17a120
// Retail RVA: 0x17a120, size: 0x9e (158 bytes)
// Queue symbol: provisional_sub_17a120

struct RedwinPixelChunk {
    unsigned char pad00[0x0c];
    unsigned short width;  // +0x0c
    unsigned short height; // +0x0e
};

extern "C" {
    void *__fastcall RedWin_CreateControl(
        unsigned long classTag,
        void *parent,
        int flags,
        int x,
        int y,
        int width,
        int height,
        dr_iptr arg7,
        dr_iptr arg8,
        dr_iptr arg9,
        dr_iptr arg10); // RVA 0x18ae70 (@RedWin_CreateControl@44)

    void *__fastcall Redwin_LoadResource(
        const char *name,
        unsigned long typeTag,
        int flags); // RVA 0x18c210 (@Redwin_LoadResource@12)

    int __fastcall Redwin_SendMessage(
        void *control,
        int message,
        dr_iptr param1, dr_iptr param2, dr_iptr param3, dr_iptr param4); // RVA 0x188f80 (@Redwin_SendMessage@24)

    RedwinPixelChunk *__fastcall Redwin_FindChunk(
        void *resource,
        unsigned long chunkTag); // RVA 0x18c360 (@Redwin_FindChunk@8)
}

extern "C" void *__fastcall Redwin_CreateGraphicButton_17a120(
    void *parent,
    int x,
    int y,
    const char *resourceName)
{
    void *button = RedWin_CreateControl(
        0x4254544eUL, // 'BTTN'
        parent,
        0,
        x,
        y,
        -1,
        -1,
        0,
        0,
        0,
        0);

    if (button != 0) {
        void *resource = Redwin_LoadResource(resourceName, 0x2e464c54UL, 0); // '.FLT'
        Redwin_SendMessage(button, 0x80, (dr_iptr)resource, 0, 0, 0);

        RedwinPixelChunk *pixelChunk = Redwin_FindChunk(resource, 0x5049584cUL); // 'PIXL'
        if (pixelChunk != 0) {
            Redwin_SendMessage(button, 0x11, (dr_iptr)pixelChunk, 0, 0, 0);
            Redwin_SendMessage(button, 0x12, x, y, pixelChunk->width, pixelChunk->height);
        }
    }

    return button;
}
