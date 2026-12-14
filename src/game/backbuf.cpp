#include "graph_fill.h"
#include "graph_blit.h"
#include "game_error.h"
#include "game_report.h"
#include "video_present.h"
#include "video.h"
#include "sdl_video.h"
#include "battle_layout.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall Game_Assert(int line, const char *file, const char *condition);

GraphBitmap *g_graphBackBuffer = 0;
int g_graphBackBufferLocked = 0;
GraphDirtyGrid *g_graphActiveDirtyGrid = 0;
GraphClipRect g_graphDefaultWorldClip = {0, 32, 448, 480};
GraphClipRect *g_graphWorldClip = &g_graphDefaultWorldClip;
}
extern "C" const char g_backBufferResetCondition[] = "backbuffer";
extern "C" const char g_backBufferResetFile[] = "D:\\Dev\\Projects\\DarkReign\\Backbuf.c";
extern "C" const char g_backBufferAllocateFile[] = "D:\\Dev\\Projects\\DarkReign\\Backbuf.c";
extern "C" const char g_backBufferAllocateFormat[] = "backbuffer";
extern "C" const char g_backBufferLockCondition[] = "backbuffer";
extern "C" const char g_backBufferLockFile[] = "D:\\Dev\\Projects\\DarkReign\\Backbuf.c";
extern "C" const char g_backBufferWidthCondition[] = "backbuffer->x_size == BACKBUFXSIZE";
extern "C" const char g_backBufferWidthFile[] = "D:\\Dev\\Projects\\DarkReign\\Backbuf.c";
extern "C" const char g_backBufferHeightCondition[] = "backbuffer->y_size == BACKBUFYSIZE";
extern "C" const char g_backBufferHeightFile[] = "D:\\Dev\\Projects\\DarkReign\\Backbuf.c";
extern "C" const char g_backBufferLockErrorFile[] = "D:\\Dev\\Projects\\DarkReign\\Backbuf.c";
extern "C" const char g_backBufferLockErrorFormat[] = "Failed to lock backbuffer : %s";
extern "C" const char g_backBufferUnlockErrorFile[] = "D:\\Dev\\Projects\\DarkReign\\Backbuf.c";
extern "C" const char g_backBufferUnlockErrorFormat[] = "Failed to unlock backbuffer : %s";

static inline void resetBackBuffer() {
    if (!g_graphBackBuffer)
        Game_Assert(30, g_backBufferResetFile, g_backBufferResetCondition);
    g_graphBackBuffer->pixels = 0;
    g_graphBackBuffer->width = 0;
    g_graphBackBuffer->height = 0;
    g_graphBackBuffer->externalPixels = 1;
}

static inline void lockBackBuffer() {
    int result = Engine_LockBackBuffer();
    if (!result) {
        if (!g_graphBackBuffer)
            Game_Assert(75, g_backBufferLockFile, g_backBufferLockCondition);
        g_graphBackBuffer->pixels = Engine_GetBackBufferPixels();
        g_graphBackBuffer->width = Engine_GetBackBufferPitch();
        g_graphBackBuffer->height = Engine_GetBackBufferHeight();
        g_graphBackBuffer->externalPixels = 1;
        if (g_graphBackBuffer->width != 640)
            Game_Assert(80, g_backBufferWidthFile, g_backBufferWidthCondition);
        if (g_graphBackBuffer->height != 480)
            Game_Assert(81, g_backBufferHeightFile, g_backBufferHeightCondition);
        g_graphBackBufferLocked = 1;
    } else {
        g_reportFile = g_backBufferLockErrorFile;
        g_reportLine = 86;
        Game_Report(2, g_backBufferLockErrorFormat, Engine_GraphicsErrorText(result));
        resetBackBuffer();
    }
}

static inline GraphBitmap *activeBackBuffer() {
    if (g_graphBackBufferLocked)
        return g_graphBackBuffer;
    return 0;
}

extern "C" void __fastcall BackBuffer_Initialize() {
    g_graphBackBuffer = static_cast<GraphBitmap *>(Game_Allocate(sizeof(GraphBitmap)));
    if (!g_graphBackBuffer) {
        g_errorFile = g_backBufferAllocateFile;
        g_errorLine = 42;
        Game_Error(3, g_backBufferAllocateFormat);
    }
    resetBackBuffer();
    if (!g_graphBackBufferLocked)
        lockBackBuffer();
    Graph_FillBitmap(activeBackBuffer(), 0, g_graphActiveDirtyGrid, 0);
}

extern "C" void __fastcall BackBuffer_Free() {
    if (g_graphBackBuffer) {
        Game_FreeSlot(&g_graphBackBuffer);
        g_graphBackBuffer = 0;
    }
}

extern "C" GraphBitmap *__fastcall Graph_GetDrawBitmap() {
    if (!g_graphBackBufferLocked)
        lockBackBuffer();
    return activeBackBuffer();
}

extern "C" void __fastcall BackBuffer_Unlock() {
    if (g_graphBackBufferLocked) {
        int result = Engine_UnlockBackBuffer();
        if (!result) {
            resetBackBuffer();
            g_graphBackBufferLocked = 0;
        } else {
            g_reportFile = g_backBufferUnlockErrorFile;
            g_reportLine = 108;
            Game_Report(2, g_backBufferUnlockErrorFormat, Engine_GraphicsErrorText(result));
        }
    }
}

extern "C" {
int __fastcall Mouse_IsCursorVisible();
void __fastcall Engine_PumpMessages();
void __fastcall Mouse_GetCursor(GraphBitmap **bitmap, int *x, int *y);
unsigned char g_backBufferCursorPixels[32 * 32];
GraphBitmap g_backBufferCursorSave = {g_backBufferCursorPixels, 1, 32, 32};
}

extern "C" void __fastcall BackBuffer_Present() {
    int cursorVisible = Mouse_IsCursorVisible();
    Engine_PumpMessages();
    int saveWidth, saveHeight, saveX, saveY;
    int sourceX, sourceY;
    if (cursorVisible) {
        GraphBitmap *dest = Graph_GetDrawBitmap();
        GraphBitmap *cursor;
        int x, y;
        Mouse_GetCursor(&cursor, &x, &y);
        if (battleLayout.extra()) {
            // Composite the pointer after docking so it can straddle the seam.
            dr_sdl_video_world_cursor(cursor->pixels, cursor->width, x, y);
            cursorVisible = 0;
        } else {
            sourceX = 0;
            sourceY = 0;
            saveX = x;
            saveY = y;
            saveWidth = 32;
            saveHeight = 32;
            if (x < 0) {
                saveX = 0;
                saveWidth = x + 32;
            }
            if (y < 0) {
                saveHeight += y;
                saveY = 0;
            }
            if (saveX + saveWidth > dest->width)
                saveWidth = dest->width - saveX;
            if (saveHeight + saveY > dest->height)
                saveHeight = dest->height - saveY;
            if (saveWidth > 0 && saveHeight > 0)
                Graph_BlitBitmap(&g_backBufferCursorSave, 0, 0, 0, 0, dest, saveX, saveY, saveWidth, saveHeight);
            Graph_BlitTransparent(dest, 0, 0, x, y, cursor, 0, 0, 32, 32);
            dr_sdl_video_world_cursor(cursor->pixels, cursor->width, x, y);
        }
    }
    BackBuffer_Unlock();
    Engine_PrepareFlip();
    if (cursorVisible) {
        GraphBitmap *dest = Graph_GetDrawBitmap();
        if (saveWidth > 0 && saveHeight > 0)
            Graph_BlitBitmap(dest, 0, 0, saveX, saveY, &g_backBufferCursorSave,
                             sourceX, sourceY, saveWidth, saveHeight);
    }
    Engine_Flip();
}
