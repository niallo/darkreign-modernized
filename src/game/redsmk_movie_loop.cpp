#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE [0x18b9d0, 0x18bdf2) (1058 bytes).
// Queue symbol: provisional_sub_18b9d0 (Shell/redsmk.c).
// Opens a Smacker (.smk) movie and plays it centered on the 640x480 display:
// - Fullscreen 320x240 movies (unless g_disable16BitMovies is set) temporarily
//   switch fullscreen depth to 16-bit, reacquire and flush input queues, play
//   frames onto the back surface, and restore 8-bit depth on completion.
// - Other fullscreen movies clear the screen, apply per-frame palettes, and
//   present via the back surface.
// - Windowed movies clear the screen, center into the draw bitmap, apply
//   per-frame palettes, and present via Redwin_PresentAndStepPaletteFade.
// Returns 1 if playback ran to completion/interrupt, or 0 on open/bitmap error.

#include "game_report.h"
#include "sdl_video.h"
#include "graph_draw.h"
#include "graph_fill.h"
#include "retail_strings.h"

struct SmackerMovie {
    dr_ulong32 version;
    dr_ulong32 width;
    dr_ulong32 height;
    dr_ulong32 frames;
    unsigned char reserved0[0x58];
    dr_ulong32 newPalette;
    unsigned char palette[0x300];
    unsigned char reserved1[0x8];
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
typedef unsigned long (__stdcall *SmackerWaitFn)(SmackerMovie *movie);
typedef void (__stdcall *SmackerCloseFn)(SmackerMovie *movie);

extern "C" {
int __fastcall Video_IsFullscreen();                                                  // RVA 0x14ee0
void __fastcall Video_DrawOnBackSurface(VideoSurfaceCallback draw, void *context);    // RVA 0x15140
void __fastcall Video_CopyBackToPrimary();                                            // RVA 0x15280
void __fastcall Video_SetFullscreenDepth(int depth);                                  // RVA 0x152b0
void __fastcall Key_ClearState();                                                     // RVA 0x25090
void __fastcall Key_Acquire();                                                        // RVA 0x25190
void __fastcall Key_ClearEvents();                                                    // RVA 0x25630
void __fastcall Event_ClearQueue();                                                   // RVA 0x64490 (legacy @sub_64490@0)
void __fastcall Mouse_ClearPacketQueue();                                             // RVA 0x86ac0
void __fastcall Mouse_Acquire();                                                      // RVA 0x86df0
void __fastcall BackBuffer_Unlock();                                                  // RVA 0x9ccf0
void __fastcall Graph_ClearScreens();                                                 // RVA 0xa0cd0
void __fastcall provisional_sub_188670(
    const unsigned char *palette, int start, int count);                              // RVA 0x188670
void __fastcall Redwin_StepPaletteFade();                                             // RVA 0x188750
void __fastcall Redwin_PresentAndStepPaletteFade();                                   // RVA 0x1887c0
int __fastcall provisional_sub_18b3d0();                                         // RVA 0x18b3d0
void __fastcall RedSmk_CopyCentered16BitFrame(
    unsigned char *pixels, int pitch, int height, void *context);                     // RVA 0x18b730
void __fastcall RedSmk_AttachPrimarySurface(
    unsigned char *pixels, int pitch, int height, void *context);                     // RVA 0x18b890
void __fastcall RedSmk_DecodePrimarySurfaceFrame(
    unsigned char *pixels, int pitch, int height, void *context);                     // RVA 0x18b8d0

extern unsigned char g_disable16BitMovies;                                            // RVA 0x34f16d

extern SmackerOpenFn const g_smackerOpen;                                             // RVA 0x36894c (smackw32.DLL ord 14)
extern SmackerCopyToBufferFn const g_smackerCopyToBuffer;                             // RVA 0x368944 (smackw32.DLL ord 23)
extern SmackerDoFrameFn const g_smackerDoFrame;                                       // RVA 0x368948 (smackw32.DLL ord 19)
extern SmackerNextFrameFn const g_smackerNextFrame;                                   // RVA 0x368938 (smackw32.DLL ord 21)
extern SmackerWaitFn const g_smackerWait;                                             // RVA 0x368940 (smackw32.DLL ord 32)
extern SmackerCloseFn const g_smackerClose;                                           // RVA 0x368934 (smackw32.DLL ord 18)

extern const char g_redsmkFileChange16Bit[];                                          // RVA 0x20f254
extern const char g_redsmkMsgChange16Bit[];                                           // RVA 0x20f280
extern const char g_redsmkFileReacquire16Bit[];                                       // RVA 0x20f294
extern const char g_redsmkMsgReacquire16Bit[];                                        // RVA 0x20f2c0
extern const char g_redsmkFileMouseFlush16Bit[];                                      // RVA 0x20f2dc
extern const char g_redsmkMsgMouseFlush16Bit[];                                       // RVA 0x20f308
extern const char g_redsmkFileKeyFlush16Bit[];                                        // RVA 0x20f318
extern const char g_redsmkMsgKeyFlush16Bit[];                                         // RVA 0x20f344
extern const char g_redsmkFileEventFlush16Bit[];                                      // RVA 0x20f358
extern const char g_redsmkMsgEventFlush16Bit[];                                       // RVA 0x20f384
extern const char g_redsmkFileChange8Bit[];                                           // RVA 0x20f394
extern const char g_redsmkMsgChange8Bit[];                                            // RVA 0x20f3c0
extern const char g_redsmkFileReacquire8Bit[];                                        // RVA 0x20f3d0
extern const char g_redsmkMsgReacquire8Bit[];                                         // RVA 0x20f3fc
extern const char g_redsmkFileMouseFlush8Bit[];                                       // RVA 0x20f418
extern const char g_redsmkMsgMouseFlush8Bit[];                                        // RVA 0x20f444
extern const char g_redsmkFileKeyFlush8Bit[];                                         // RVA 0x20f454
extern const char g_redsmkMsgKeyFlush8Bit[];                                          // RVA 0x20f480
extern const char g_redsmkFileEventFlush8Bit[];                                       // RVA 0x20f494
extern const char g_redsmkMsgEventFlush8Bit[];                                        // RVA 0x20f4c0
}

extern "C" int g_redwinPaletteScale, g_redwinPaletteFadeStep;

// RedWin starts with a black palette and no pending fade. The first
// windowed movie would otherwise decode entirely into black. Keep the
// shell's original transition state (and flip count) on return.
struct MoviePaletteScope {
    bool start = g_redwinPaletteScale == 0 && g_redwinPaletteFadeStep == 0;
    explicit MoviePaletteScope(const SmackerMovie &movie) {
        dr_sdl_video_movie_area(movie.width, movie.height);
        if (start) g_redwinPaletteFadeStep = 32;
    }
    ~MoviePaletteScope() {
        dr_sdl_video_movie_area(0, 0);
        if (start) g_redwinPaletteScale = g_redwinPaletteFadeStep = 0;
    }
};

extern "C" int __fastcall RedSmk_PlayCenteredMovie(const char *path)
{
    SmackerMovie *movie = g_smackerOpen(path, 0xfe000UL, -1);
    if (movie == 0) {
        return 0;
    }

    MoviePaletteScope paletteScope(*movie);
    if (Video_IsFullscreen() && movie->width == 320UL && movie->height == 240UL && !g_disable16BitMovies) {
        BackBuffer_Unlock();
        Video_SetFullscreenDepth(16);
        g_reportFile = DR_STR(g_redsmkFileChange16Bit, "D:\\Dev\\Projects\\DarkReign\\Shell\\redsmk.c");
        g_reportLine = 248;
        Game_Report(512, DR_STR(g_redsmkMsgChange16Bit, "Change to 16 bit"));

        Key_Acquire();
        Mouse_Acquire();
        g_reportFile = DR_STR(g_redsmkFileReacquire16Bit, "D:\\Dev\\Projects\\DarkReign\\Shell\\redsmk.c");
        g_reportLine = 256;
        Game_Report(512, DR_STR(g_redsmkMsgReacquire16Bit, "Reacquired mouse and keys"));

        Mouse_ClearPacketQueue();
        g_reportFile = DR_STR(g_redsmkFileMouseFlush16Bit, "D:\\Dev\\Projects\\DarkReign\\Shell\\redsmk.c");
        g_reportLine = 259;
        Game_Report(512, DR_STR(g_redsmkMsgMouseFlush16Bit, "Mouse Q flushed"));

        Key_ClearEvents();
        g_reportFile = DR_STR(g_redsmkFileKeyFlush16Bit, "D:\\Dev\\Projects\\DarkReign\\Shell\\redsmk.c");
        g_reportLine = 262;
        Game_Report(512, DR_STR(g_redsmkMsgKeyFlush16Bit, "Keyboard Q flushed"));

        Event_ClearQueue();
        g_reportFile = DR_STR(g_redsmkFileEventFlush16Bit, "D:\\Dev\\Projects\\DarkReign\\Shell\\redsmk.c");
        g_reportLine = 265;
        Game_Report(512, DR_STR(g_redsmkMsgEventFlush16Bit, "Event Q flushed"));

        Key_ClearState();
        Video_DrawOnBackSurface(RedSmk_CopyCentered16BitFrame, movie);

        do {
            Video_DrawOnBackSurface(RedSmk_DecodePrimarySurfaceFrame, movie);
            Video_CopyBackToPrimary();
            g_smackerNextFrame(movie);
            while (g_smackerWait(movie)) {
            }
        } while (movie->frameNum < movie->frames - 1 && !provisional_sub_18b3d0());

        g_smackerClose(movie);
        BackBuffer_Unlock();
        Video_SetFullscreenDepth(8);
        g_reportFile = DR_STR(g_redsmkFileChange8Bit, "D:\\Dev\\Projects\\DarkReign\\Shell\\redsmk.c");
        g_reportLine = 287;
        Game_Report(512, DR_STR(g_redsmkMsgChange8Bit, "Change to 8 bit"));

        Key_Acquire();
        Mouse_Acquire();
        g_reportFile = DR_STR(g_redsmkFileReacquire8Bit, "D:\\Dev\\Projects\\DarkReign\\Shell\\redsmk.c");
        g_reportLine = 295;
        Game_Report(512, DR_STR(g_redsmkMsgReacquire8Bit, "Reacquired mouse and keys"));

        Mouse_ClearPacketQueue();
        g_reportFile = DR_STR(g_redsmkFileMouseFlush8Bit, "D:\\Dev\\Projects\\DarkReign\\Shell\\redsmk.c");
        g_reportLine = 298;
        Game_Report(512, DR_STR(g_redsmkMsgMouseFlush8Bit, "Mouse Q flushed"));

        Key_ClearEvents();
        g_reportFile = DR_STR(g_redsmkFileKeyFlush8Bit, "D:\\Dev\\Projects\\DarkReign\\Shell\\redsmk.c");
        g_reportLine = 301;
        Game_Report(512, DR_STR(g_redsmkMsgKeyFlush8Bit, "Keyboard Q flushed"));

        Event_ClearQueue();
        g_reportFile = DR_STR(g_redsmkFileEventFlush8Bit, "D:\\Dev\\Projects\\DarkReign\\Shell\\redsmk.c");
        g_reportLine = 304;
        Game_Report(512, DR_STR(g_redsmkMsgEventFlush8Bit, "Event Q flushed"));

        Key_ClearState();
        return 1;
    }

    if (Video_IsFullscreen()) {
        Graph_ClearScreens();
        Graph_FillBitmap(Graph_GetDrawBitmap(), 0, 0, 0);
        BackBuffer_Unlock();

        Video_DrawOnBackSurface(RedSmk_AttachPrimarySurface, movie);

        do {
            if (movie->newPalette) {
                provisional_sub_188670(movie->palette, 0, 256);
            }
            Video_DrawOnBackSurface(RedSmk_DecodePrimarySurfaceFrame, movie);
            Video_CopyBackToPrimary();
            Redwin_StepPaletteFade();
            g_smackerNextFrame(movie);
            while (g_smackerWait(movie)) {
            }
        } while (movie->frameNum < movie->frames - 1 && !provisional_sub_18b3d0());

        g_smackerClose(movie);
        Graph_ClearScreens();
        Graph_FillBitmap(Graph_GetDrawBitmap(), 0, 0, 0);
        BackBuffer_Unlock();
        return 1;
    }

    Graph_ClearScreens();
    Graph_FillBitmap(Graph_GetDrawBitmap(), 0, 0, 0);
    BackBuffer_Unlock();

    GraphBitmap *bitmap = Graph_GetDrawBitmap();
    if (bitmap == 0) {
        return 0;
    }

    g_smackerCopyToBuffer(
        movie,
        (640UL - movie->width) >> 1,
        (480UL - movie->height) >> 1,
        640UL,
        480UL,
        bitmap->pixels,
        0);

    do {
        if (movie->newPalette) {
            provisional_sub_188670(movie->palette, 0, 256);
        }
        if (Graph_GetDrawBitmap() == 0) {
            return 0;
        }
        g_smackerDoFrame(movie);
        Redwin_PresentAndStepPaletteFade();
        g_smackerNextFrame(movie);
        while (g_smackerWait(movie)) {
        }
    } while (movie->frameNum < movie->frames - 1 && !provisional_sub_18b3d0());

    g_smackerClose(movie);
    Graph_ClearScreens();
    Graph_FillBitmap(Graph_GetDrawBitmap(), 0, 0, 0);
    BackBuffer_Unlock();
    return 1;
}
