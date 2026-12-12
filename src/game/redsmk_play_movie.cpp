#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE [0x18b8f0, 0x18b9c1) (209 bytes).
// Queue symbol: @RedSmk_PlayMovie@12 (Shell/redsmk.c).
// Opens a Smacker (.smk) movie and plays its frames until the final frame is
// reached or a pending RedWin mouse/key event interrupts playback.
// Legacy binding note: Redwin_HasPendingInputEvent at RVA 0x18b3d0 is
// currently claimed as @provisional_sub_18b3d0@0 in src/redwin_pending_events.cpp.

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

typedef void (__fastcall *VideoSurfaceCallback)(
    unsigned char *pixels,
    int pitch,
    int height,
    void *context);

typedef SmackerMovie *(__stdcall *SmackerOpenFn)(
    const char *path,
    unsigned long flags,
    long extraBuf);
typedef unsigned long (__stdcall *SmackerCopyToBufferFn)(
    SmackerMovie *movie,
    unsigned long left,
    unsigned long top,
    unsigned long pitch,
    unsigned long destHeight,
    void *pixels,
    unsigned long flags);
typedef unsigned long (__stdcall *SmackerDoFrameFn)(SmackerMovie *movie);
typedef void (__stdcall *SmackerNextFrameFn)(SmackerMovie *movie);
typedef void (__stdcall *SmackerCloseFn)(SmackerMovie *movie);

extern "C" {
int __fastcall Video_IsFullscreen();                                                    // RVA 0x14ee0
void __fastcall Video_DrawOnPrimarySurface(VideoSurfaceCallback draw, void *context);   // RVA 0x15000
void __fastcall Redwin_StepPaletteFade();                                               // RVA 0x188750
void __fastcall Redwin_PresentAndStepPaletteFade();                                     // RVA 0x1887c0
int __fastcall provisional_sub_18b3d0();                                           // RVA 0x18b3d0 (@provisional_sub_18b3d0@0)
void __fastcall RedSmk_AttachPrimarySurface(
    unsigned char *pixels, int pitch, int height, void *context);                       // RVA 0x18b890
void __fastcall RedSmk_DecodePrimarySurfaceFrame(
    unsigned char *pixels, int pitch, int height, void *context);                       // RVA 0x18b8d0

extern SmackerOpenFn const g_smackerOpen;                 // RVA 0x36894c (smackw32.DLL ord 14)
extern SmackerCopyToBufferFn const g_smackerCopyToBuffer; // RVA 0x368944 (smackw32.DLL ord 23)
extern SmackerDoFrameFn const g_smackerDoFrame;           // RVA 0x368948 (smackw32.DLL ord 19)
extern SmackerNextFrameFn const g_smackerNextFrame;       // RVA 0x368938 (smackw32.DLL ord 21)
extern SmackerCloseFn const g_smackerClose;               // RVA 0x368934 (smackw32.DLL ord 18)
}

extern "C" void __fastcall RedSmk_PlayMovie(
    const char *path,
    unsigned long x,
    unsigned long y)
{
    SmackerMovie *movie = g_smackerOpen(path, 0xfe000UL, 0);
    if (movie == 0) {
        return;
    }

    if (Video_IsFullscreen()) {
        Video_DrawOnPrimarySurface(RedSmk_AttachPrimarySurface, movie);
        do {
            Video_DrawOnPrimarySurface(RedSmk_DecodePrimarySurfaceFrame, movie);
            Redwin_StepPaletteFade();
            g_smackerNextFrame(movie);
        } while (movie->frameNum < movie->frames - 1 && !provisional_sub_18b3d0());
    } else {
        GraphBitmap *bitmap = Graph_GetDrawBitmap();
        if (bitmap == 0) {
            return;
        }
        g_smackerCopyToBuffer(movie, x, y, 640UL, 480UL, bitmap->pixels, 0);
        do {
            if (Graph_GetDrawBitmap() == 0) {
                return;
            }
            g_smackerDoFrame(movie);
            Redwin_PresentAndStepPaletteFade();
            g_smackerNextFrame(movie);
        } while (movie->frameNum < movie->frames - 1 && !provisional_sub_18b3d0());
    }

    g_smackerClose(movie);
}
