#include "packman.h"
#include "game_error.h"
#include "palette_intensity.h"

#include <fcntl.h>
#include "win32_shims/io.h"
#include <string.h>
#include <sys/stat.h>

struct PackmanFile;

extern "C" {
int __cdecl Game_OpenDescriptor(const char *path, int flags, ...);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
PackmanFile *__fastcall Packman_OpenFile(const char *path, const PackClass *packClass);
unsigned __fastcall Packman_ReadFile(void *destination, unsigned size, PackmanFile *file);
void __fastcall Packman_CloseFile(PackmanFile *file);
void __fastcall Palette_BuildColorEffects();
void __fastcall Palette_BuildShadeMaps();

const PackClass *g_palettePackClass = {};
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
extern int g_paletteDivisionTable[0x2000];
extern const double g_paletteIntensityStep;
extern const double g_paletteIntensityScale;
extern const double g_paletteIntensityCenter;

extern const char g_paletteClassCondition[] = "pclass";
extern const char g_paletteClassFile[] = "D:\\Dev\\Projects\\DarkReign\\Palstuff.c";
extern const char g_paletteProbeId[] = "PALS";
extern const char g_paletteReadOpenFile[] = "D:\\Dev\\Projects\\DarkReign\\Palstuff.c";
extern const char g_paletteReadOpenFormat[] = "Palette info file [%s]";
extern const char g_paletteReadId[] = "PALS";
extern const char g_paletteReadIdFile[] = "D:\\Dev\\Projects\\DarkReign\\Palstuff.c";
extern const char g_paletteReadIdFormat[] = "Invalid palette info file (id) [%s]";
extern const char g_paletteReadVersionFile[] = "D:\\Dev\\Projects\\DarkReign\\Palstuff.c";
extern const char g_paletteReadVersionFormat[] = "Invalid palette info file (version) [%s]";
extern const char g_paletteWriteOpenFile[] = "D:\\Dev\\Projects\\DarkReign\\Palstuff.c";
extern const char g_paletteWriteOpenFormat[] = "Palette info file [%s]";
extern const char g_paletteWriteId[] = "PALS";
}

extern "C" void __fastcall Palette_SetPackClass(const PackClass *packClass) {
    if (!packClass)
        Game_Assert(32, g_paletteClassFile, g_paletteClassCondition);
    g_palettePackClass = packClass;
}

static inline void buildIntensityTables() {
    for (int i = -4096; i < 4096; ++i)
        g_paletteDivisionTable[i + 4096] = i / 24;

    int column;
    int offset;
    int row;
    row = 0;
    offset = 0;
    for (; row < 128; ++row) {
        for (column = 0; column < 128; ++column, ++offset) {
            int intensity = static_cast<int>((column + row - 128) * g_paletteIntensityScale * g_paletteIntensityStep + g_paletteIntensityCenter);
            if (intensity < 0)
                intensity = 0;
            if (intensity >= 64)
                intensity = 63;
            g_paletteIntensity.values[offset] = intensity;
        }
        offset += 128;
    }
}

extern "C" void __fastcall Palette_BuildIntensityTables() {
    buildIntensityTables();
}

extern "C" unsigned __fastcall Palette_ProbeInfo(const char *path) {
    int fd = Game_OpenDescriptor(path, _O_BINARY);
    if (fd == -1)
        return 0;
    char id[4];
    int version;
    if (_read(fd, id, sizeof(id)) == sizeof(id) && strncmp(id, g_paletteProbeId, sizeof(id)) == 0) {
        _read(fd, &version, sizeof(version));
        if (version != 0x102) {
            _close(fd);
            return 0;
        }
        _close(fd);
        return 1;
    }
    _close(fd);
    return 0;
}

extern "C" unsigned __fastcall Palette_LoadInfo(const char *path) {
    PackmanFile *file = Packman_OpenFile(path, g_palettePackClass);
    if (!file) {
        g_errorFile = g_paletteReadOpenFile;
        g_errorLine = 243;
        Game_Error(0, g_paletteReadOpenFormat, path);
    }

    char id[4];
    int version;
    if (Packman_ReadFile(id, sizeof(id), file) != sizeof(id) || strncmp(id, g_paletteReadId, sizeof(id)) != 0) {
        g_errorFile = g_paletteReadIdFile;
        g_errorLine = 249;
        Game_Error(4, g_paletteReadIdFormat, path);
    }
    Packman_ReadFile(&version, sizeof(version), file);
    if (version != 0x102) {
        g_errorFile = g_paletteReadVersionFile;
        g_errorLine = 282;
        Game_Error(4, g_paletteReadVersionFormat, path);
    } else {
        Packman_ReadFile(g_paletteEffectRgb0, sizeof(g_paletteEffectRgb0), file);
        Packman_ReadFile(g_paletteEffectRgb1, sizeof(g_paletteEffectRgb1), file);
        Packman_ReadFile(g_paletteEffectRgb2, sizeof(g_paletteEffectRgb2), file);
        Packman_ReadFile(g_paletteBaseRgb0, sizeof(g_paletteBaseRgb0), file);
        Packman_ReadFile(g_paletteBaseRgb1, sizeof(g_paletteBaseRgb1), file);
        Packman_ReadFile(g_paletteBaseRgb2, sizeof(g_paletteBaseRgb2), file);
        Packman_ReadFile(g_paletteRgb555, sizeof(g_paletteRgb555), file);
        Packman_ReadFile(g_paletteBlend0, sizeof(g_paletteBlend0), file);
        Packman_ReadFile(g_paletteShadeTable, 0x4100, file);
        Packman_ReadFile(g_paletteBlend1, sizeof(g_paletteBlend1), file);
        Packman_ReadFile(g_paletteBlend2, sizeof(g_paletteBlend2), file);
    }
    Packman_CloseFile(file);

    buildIntensityTables();
    Palette_BuildColorEffects();
    Palette_BuildShadeMaps();
    return 1;
}
