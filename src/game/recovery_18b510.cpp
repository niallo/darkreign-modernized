#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE [0x18b500, 0x18b6b0) (396 B code + 36 B switch table = 432 B).
// Note: Queue span [0x18b510, 0x18b68c) (380 B) missed the 16-byte prologue at
// 0x18b500..0x18b50f. The true function entry is RVA 0x18b500 (referenced as
// handler pointer at RVA 0x18b6d2 in Anim_RegisterWindowHandler, legacy binding
// @Anim_WindowHandler@0 -> @Anim_WindowHandler@24).
//
// RedWin 'ANIM' control window procedure (__fastcall, 6 args / ret 0x10):
// - msg 1 (create): opens Smacker movie, allocates owned buffer if param2 == NULL,
//   attaches Smacker output buffer, records dimensions, decodes first frame.
// - msg 2 (destroy): closes Smacker movie.
// - msg 3 (tick): if SmackWait returns 0, loops via SmackGoto(movie, 1) when
//   style bit 0x80000 is set or posts destroy (msg 2) at end of movie; otherwise
//   advances frame and decodes next frame.
// - msg 16 (paint): if an owned buffer was allocated, blits it to the draw bitmap.
// - default: forwards to Redwin_DefaultControlProc.

#include "graph_draw.h"

struct SmackerMovie {
    dr_ulong32 version;
    dr_ulong32 width;
    dr_ulong32 height;
    dr_ulong32 frames;
    unsigned char reserved[0x364];
    dr_ulong32 frameNum;
};

DR_I386_SIZE_CHECK(SmackerMovieSizeCheck, sizeof(SmackerMovie) == 0x378);

struct AnimControl {
#ifdef DR_PORT_LP64
    unsigned char reserved0[0x20];
    dr_ulong32 style;        // +0x20 (0x80000 = loop animation)
    unsigned char reserved1[0x4];
    void *ownedBuffer;          // +0x28
    unsigned char reserved2[0x38];
    int x;                      // +0x68
    int y;                      // +0x6c
    int width;                  // +0x70
    int height;                 // +0x74
    unsigned char reserved3[0x20];
    SmackerMovie *movie;        // +0x98
    void *buffer;               // +0xa0
#else
    unsigned char reserved0[0x14];
    dr_ulong32 style;        // +0x14 (0x80000 = loop animation)
    unsigned char reserved1[0x4];
    void *ownedBuffer;          // +0x1c
    unsigned char reserved2[0x20];
    int x;                      // +0x40
    int y;                      // +0x44
    int width;                  // +0x48
    int height;                 // +0x4c
    unsigned char reserved3[0x18];
    SmackerMovie *movie;        // +0x68
    void *buffer;               // +0x6c
#endif
};

DR_I386_SIZE_CHECK(AnimControlSizeCheck, sizeof(AnimControl) == 0x70);

typedef SmackerMovie *(__stdcall *SmackerOpenFn)(
    const char *path,
    dr_ulong32 flags,
    long extraBuf);
typedef dr_ulong32 (__stdcall *SmackerCopyToBufferFn)(
    SmackerMovie *movie,
    dr_ulong32 left,
    dr_ulong32 top,
    dr_ulong32 pitch,
    dr_ulong32 destHeight,
    void *pixels,
    dr_ulong32 flags);
typedef dr_ulong32 (__stdcall *SmackerDoFrameFn)(SmackerMovie *movie);
typedef void (__stdcall *SmackerNextFrameFn)(SmackerMovie *movie);
typedef void (__stdcall *SmackerGotoFn)(SmackerMovie *movie, dr_ulong32 frame);
typedef dr_ulong32 (__stdcall *SmackerWaitFn)(SmackerMovie *movie);
typedef void (__stdcall *SmackerCloseFn)(SmackerMovie *movie);

extern "C" {
void *__fastcall Game_Allocate(dr_ulong32 size);                                     // RVA 0x26220
void __fastcall Graph_BlitBitmap(
    GraphBitmap *dst,
    int dstFlags,
    int clipFlags,
    int dstX,
    int dstY,
    const GraphBitmap *src,
    int srcX,
    int srcY,
    int srcWidth,
    int srcHeight);                                                                     // RVA 0x9ec90
int __fastcall Redwin_SendMessage(
    void *control,
    unsigned int message,
    dr_iptr param1,
    dr_iptr param2,
    dr_iptr param3,
    dr_iptr param4);                                                                        // RVA 0x188f80
int __fastcall Redwin_DefaultControlProc(
    void *control,
    unsigned int message,
    dr_iptr param1,
    dr_iptr param2,
    dr_iptr param3,
    dr_iptr param4);                                                                        // RVA 0x189030

extern SmackerCloseFn const g_smackerClose;               // RVA 0x368934 (smackw32.DLL ord 18)
extern SmackerNextFrameFn const g_smackerNextFrame;       // RVA 0x368938 (smackw32.DLL ord 21)
extern SmackerGotoFn const g_smackerGoto;                 // RVA 0x36893c (smackw32.DLL ord 27)
extern SmackerWaitFn const g_smackerWait;                 // RVA 0x368940 (smackw32.DLL ord 32)
extern SmackerCopyToBufferFn const g_smackerCopyToBuffer; // RVA 0x368944 (smackw32.DLL ord 23)
extern SmackerDoFrameFn const g_smackerDoFrame;           // RVA 0x368948 (smackw32.DLL ord 19)
extern SmackerOpenFn const g_smackerOpen;                 // RVA 0x36894c (smackw32.DLL ord 14)
}

extern "C" int __fastcall Anim_WindowHandler(
    AnimControl *control,
    unsigned int message,
    dr_iptr param1,
    dr_iptr param2,
    dr_iptr param3,
    dr_iptr param4)
{
    switch ((unsigned short)message) {
    case 1:
        control->buffer = (void *)param2;
        control->movie = g_smackerOpen((const char *)param1, 0, 0);
        if (!control->movie) {
            return -1;
        }
        if (!control->buffer) {
            param3 = control->movie->width;
            param4 = control->movie->height;
            void *pixels = Game_Allocate((dr_ulong32)(param4 * param3));
            control->buffer = pixels;
            control->ownedBuffer = pixels;
            g_smackerCopyToBuffer(control->movie, 0, 0, (dr_ulong32)param3, (dr_ulong32)param4, pixels, 0);
        } else {
            g_smackerCopyToBuffer(
                control->movie,
                control->x,
                control->y,
                (dr_ulong32)param3,
                (dr_ulong32)param4,
                control->buffer,
                0);
        }
        control->width = control->movie->width;
        control->height = control->movie->height;
        g_smackerDoFrame(control->movie);
        break;

    case 2:
        g_smackerClose(control->movie);
        break;

    case 3:
        if (!g_smackerWait(control->movie)) {
            if (control->movie->frameNum >= control->movie->frames - 1) {
                if (control->style & 0x80000) {
                    g_smackerGoto(control->movie, 1);
                } else {
                    return Redwin_SendMessage(control, 2, 0, 0, 0, 0);
                }
            } else {
                g_smackerNextFrame(control->movie);
            }
            g_smackerDoFrame(control->movie);
        }
        break;

    case 16:
        if (control->ownedBuffer) {
            GraphBitmap bitmap;
            bitmap.pixels = (unsigned char *)control->ownedBuffer;
            bitmap.width = control->width;
            bitmap.height = control->height;
            Graph_BlitBitmap(
                Graph_GetDrawBitmap(),
                0,
                0,
                control->x,
                control->y,
                &bitmap,
                0,
                0,
                control->width,
                control->height);
        }
        break;
    }

    return Redwin_DefaultControlProc(control, message, param1, param2, param3, param4);
}
