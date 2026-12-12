#include "cursor_info.h"
#include "game_error.h"
#include <fcntl.h>
#include "win32_shims/io.h"
#include <string.h>



extern "C" {
CursorInfo g_cursorInfo = {};
int __fastcall Cursor_GetCount() { return g_cursorInfo.cursorCount; }
extern int g_currentCursor, g_currentCursorFrame;
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __cdecl Game_OpenDescriptor(const char *name, int flags, ...);

#define MESSAGE(line, text) \
    extern const char cursorFile##line[]; \
    extern const char cursorText##line[]

MESSAGE(103, "Cursor file [%s]");
MESSAGE(109, "Invalid cursor file [%s]");
MESSAGE(115, "Invalid cursor file version [%s]");
MESSAGE(129, "Invalid nr frames [%s]");
MESSAGE(137, "cursorinfo.frames");
MESSAGE(141, "Invalid frame data [%s]");
MESSAGE(147, "Invalid nr cursors [%s]");
MESSAGE(154, "cursorinfo.cursors");
MESSAGE(168, "Invalid cursor in [%s]");
MESSAGE(176, "framelist");
MESSAGE(180, "Invalid cursor framelist [%s]");
MESSAGE(189, "Unsupported cursor file version [%s]");
#undef MESSAGE
extern const char cursorMagic[];
}

static inline void ResetState()
{
    g_currentCursor = -1;
    g_cursorInfo.frameCount = 0;
    g_cursorInfo.frames = 0;
    g_cursorInfo.cursorCount = 0;
    g_cursorInfo.cursors = 0;
    g_currentCursorFrame = 0;
}


static inline void ReleaseData()
{
    if (g_cursorInfo.frames) {
        g_cursorInfo.frameCount = 0;
        Game_FreeSlot(&g_cursorInfo.frames);
        g_cursorInfo.frames = 0;
    }
    if (g_cursorInfo.cursors) {
        for (int i = 0; i < g_cursorInfo.cursorCount; ++i)
            Game_FreeSlot(&g_cursorInfo.cursors[i].frameList);
        g_cursorInfo.cursorCount = 0;
        Game_FreeSlot(&g_cursorInfo.cursors);
        g_cursorInfo.cursors = 0;
    }
}


#define REPORT(line, category) do { \
    g_errorFile = cursorFile##line; \
    g_errorLine = line; \
    Game_Error(category, cursorText##line, filename); \
} while (0)

// These pointer homes reproduce observed stack accesses on VC4.2.
// The original declarations and name are unknown.
extern "C" int __fastcall provisional_sub_66e90(const char *volatile filename)
{
    char magic[4];
    int version, frameCount, cursorCount;
    ReleaseData();
    ResetState();
    int fd = Game_OpenDescriptor(filename, _O_BINARY);
    if (fd == -1)
        REPORT(103, 0);
    if (_read(fd, magic, 4) != 4 || strncmp(magic, cursorMagic, 4))
        REPORT(109, 4);
    if (_read(fd, &version, 4) != 4)
        REPORT(115, 4);
    if (version != 0x200) {
        REPORT(189, 4);
    } else {
        if (_read(fd, &frameCount, 4) != 4)
            REPORT(129, 4);
        g_cursorInfo.frameCount = frameCount;
        unsigned frameBytes = frameCount * 1024u;
        g_cursorInfo.frames = (unsigned char *)Game_Allocate(frameBytes);
        if (!g_cursorInfo.frames)
            Game_Assert(137, cursorFile137, cursorText137);
        if (_read(fd, g_cursorInfo.frames, frameBytes) != frameBytes)
            REPORT(141, 4);
        if (_read(fd, &cursorCount, 4) != 4)
            REPORT(147, 4);
        g_cursorInfo.cursorCount = cursorCount;
        g_cursorInfo.cursors = (CursorDefinition *)Game_Allocate(cursorCount * sizeof(CursorDefinition));
        if (!g_cursorInfo.cursors)
            Game_Assert(154, cursorFile154, cursorText154);
        for (int i = 0; i < cursorCount; ++i) {
            _read(fd, &g_cursorInfo.cursors[i].hotX, 4);
            _read(fd, &g_cursorInfo.cursors[i].hotY, 4);
            int count;
            if (_read(fd, &count, 4) != 4)
                REPORT(168, 4);
            g_cursorInfo.cursors[i].frameCount = count;
            unsigned listBytes = count * sizeof(int);
            int *volatile frameList;
            if (!(frameList = (int *)Game_Allocate(listBytes)))
                Game_Assert(176, cursorFile176, cursorText176);
            if (_read(fd, frameList, listBytes) != listBytes)
                REPORT(180, 4);
            g_cursorInfo.cursors[i].frameList = frameList;
        }
    }
    _close(fd);
    return 1;
}

