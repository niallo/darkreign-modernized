#include "game_error.h"

#include <fcntl.h>
#include "win32_shims/io.h"
#include <string.h>
#include <sys/stat.h>

extern "C" {
int __cdecl Game_OpenDescriptor(const char *path, int flags, ...);
extern unsigned char g_paletteEffectRgb0[256];
extern unsigned char g_paletteEffectRgb1[256];
extern unsigned char g_paletteEffectRgb2[256];
extern unsigned char g_paletteBaseRgb0[256];
extern unsigned char g_paletteBaseRgb1[256];
extern unsigned char g_paletteBaseRgb2[256];
extern unsigned char g_paletteRgb555[0x8000];
extern unsigned char g_paletteBlend0[0x10000];
extern unsigned char *g_paletteShadeTable;
extern unsigned char g_paletteBlend1[0x10000];
extern unsigned char g_paletteBlend2[0x10000];
extern const char g_paletteWriteOpenFile[];
extern const char g_paletteWriteOpenFormat[];
extern const char g_paletteWriteId[];
}

extern "C" void __fastcall Palette_SaveInfo(const char *path) {
    int version = 0x102;
    int fd = Game_OpenDescriptor(path, _O_BINARY | _O_TRUNC | _O_CREAT | _O_WRONLY, _S_IREAD | _S_IWRITE);
    if (fd == -1) {
        g_errorFile = g_paletteWriteOpenFile;
        g_errorLine = 324;
        Game_Error(1, g_paletteWriteOpenFormat, path);
    }

    _write(fd, g_paletteWriteId, 4);
    _write(fd, &version, sizeof(version));
    _write(fd, g_paletteEffectRgb0, sizeof(g_paletteEffectRgb0));
    _write(fd, g_paletteEffectRgb1, sizeof(g_paletteEffectRgb1));
    _write(fd, g_paletteEffectRgb2, sizeof(g_paletteEffectRgb2));
    _write(fd, g_paletteBaseRgb0, sizeof(g_paletteBaseRgb0));
    _write(fd, g_paletteBaseRgb1, sizeof(g_paletteBaseRgb1));
    _write(fd, g_paletteBaseRgb2, sizeof(g_paletteBaseRgb2));
    _write(fd, g_paletteRgb555, sizeof(g_paletteRgb555));
    _write(fd, g_paletteBlend0, sizeof(g_paletteBlend0));
    _write(fd, g_paletteShadeTable, 0x4100);
    _write(fd, g_paletteBlend1, sizeof(g_paletteBlend1));
    _write(fd, g_paletteBlend2, sizeof(g_paletteBlend2));
    _close(fd);
}
