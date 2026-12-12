// Fog.c initialization at RVA 0x19c70 ([0x19c70, 0x1a10c), 1180 bytes).
// Provenance: promoted from legacy @provisional_sub_19c70@16 to semantic
// symbol @Fog_Init@16. Caller at RVA 0x3da83 passes 3 in ECX (unused),
// fogtile path in EDX, blackEnabled in [esp+4], and fogEnabled in [esp+8].

#include "win32_shims/io.h"
#include <string.h>

#include "game_error.h"
#include "game_report.h"
#include "retail_strings.h"

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned char g_fogLowEnabled;
extern unsigned char g_fogHighEnabled;
extern unsigned char g_bypassTileVisibility;
extern unsigned char fogReady;
extern unsigned short **g_teamVisibleTiles[9], **g_teamHighVisibilityTiles[9];
extern int altitude[67][20];
extern int variationCount;
extern unsigned char *fogtiles[][81];
// Retail .rdata IEEE 754 double 65536.0 at RVA 0x1b2130 (referenced only at 0x19e16).
extern const double g_fogAltitudeFixedScale;

int __cdecl Game_OpenDescriptor(const char *path, int oflag, ...);
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
// Legacy bound extern for RVA 0x1def0 (fog/overview rectangle update).
void __fastcall Mapgrid_MarkDirtyRect(int x, int y, int width, int height, int mask);

// Externally bound retail .data string symbols in Fog.c (verified via DR_STR / DR_ASSERT_AT).
extern const char fog_1cd930[];
extern const char fog_1cd950[];
extern const char fog_1cd964[];
extern const char fog_1cd96c[];
extern const char fog_1cd98c[];
extern const char fog_1cd9a8[];
extern const char fog_1cd9c8[];
extern const char fog_1cd9ec[];
extern const char fog_1cda0c[];
extern const char fog_1cda34[];
extern const char fog_1cda54[];
extern const char fog_1cda80[];
extern const char fog_1cda90[];
extern const char fog_1cdab0[];
extern const char fog_1cdad0[];
extern const char fog_1cdaf4[];
extern const char fog_1cdb14[];
extern const char fog_1ce030[];
extern const char fog_1ce050[];
extern const char fog_1ce070[];
extern const char fog_1ce088[];
extern const char fog_1ce0a8[];
extern const char fog_1ce0c4[];
}

static inline void Fog_ReportFileError(
    int line, const char *file, int level, const char *format, const char *path) {
    g_errorFile = file;
    g_errorLine = line;
    Game_Error(level, format, path);
}

static inline void Fog_LoadFogTileFile(const char *path) {
    memset(fogtiles, 0, sizeof(fogtiles[0]));
    variationCount = 0;
    if (!*path)
        return;

    int fd = Game_OpenDescriptor(path, 0x8000);
    if (fd == -1) {
        Fog_ReportFileError(
            822,
            DR_STR(fog_1cd930, "D:\\Dev\\Projects\\DarkReign\\Fog.c"),
            0,
            DR_STR(fog_1cd950, "Fogtile file [%s]"),
            path);
    }

    char magic[4];
    int version;
    int variation;
    if (_read(fd, magic, 4) != 4 ||
        strncmp(magic, DR_STR(fog_1cd964, "FOGT"), 4)) {
        Fog_ReportFileError(
            828,
            DR_STR(fog_1cd96c, "D:\\Dev\\Projects\\DarkReign\\Fog.c"),
            4,
            DR_STR(fog_1cd98c, "Invalid fogtile file [%s]"),
            path);
    }

    if (_read(fd, &version, 4) != 4) {
        Fog_ReportFileError(
            834,
            DR_STR(fog_1cd9a8, "D:\\Dev\\Projects\\DarkReign\\Fog.c"),
            4,
            DR_STR(fog_1cd9c8, "Invalid fogtile file (version) [%s]"),
            path);
    }

    if (version != 0x101) {
        Fog_ReportFileError(
            886,
            DR_STR(fog_1cdaf4, "D:\\Dev\\Projects\\DarkReign\\Fog.c"),
            4,
            DR_STR(fog_1cdb14, "Unsupported fogtile file version [%s]"),
            path);
    } else {
        if (_read(fd, &variation, 4) != 4 || variation < 0 || variation > 1) {
            Fog_ReportFileError(
                847,
                DR_STR(fog_1cd9ec, "D:\\Dev\\Projects\\DarkReign\\Fog.c"),
                4,
                DR_STR(fog_1cda0c, "Invalid fogtile file (variations) [%s]"),
                path);
        }
        variationCount = variation;
        for (variation = 0; variation < variationCount; ++variation) {
            int tileLengths[81];
            int totalBytes = 0;
            if (_read(fd, tileLengths, sizeof(tileLengths)) != sizeof(tileLengths)) {
                Fog_ReportFileError(
                    860,
                    DR_STR(fog_1cda34, "D:\\Dev\\Projects\\DarkReign\\Fog.c"),
                    4,
                    DR_STR(fog_1cda54, "Invalid fogtile file (length table) [%s]"),
                    path);
            }
            for (int tileIndex = 0; tileIndex < 81; ++tileIndex)
                totalBytes += tileLengths[tileIndex];

            fogtiles[variation][0] = (unsigned char *)Game_Allocate(totalBytes);
            if (!fogtiles[variation][0]) {
                DR_ASSERT_FILE_AT(
                    869,
                    fog_1cda90, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    fog_1cda80, "fogtiles[v][0]");
            }
            if (_read(fd, fogtiles[variation][0], totalBytes) != totalBytes) {
                Fog_ReportFileError(
                    874,
                    DR_STR(fog_1cdab0, "D:\\Dev\\Projects\\DarkReign\\Fog.c"),
                    4,
                    DR_STR(fog_1cdad0, "Invalid fogtile file (tiles) [%s]"),
                    path);
            }
            for (int offsetIndex = 1; offsetIndex < 81; ++offsetIndex)
                fogtiles[variation][offsetIndex] =
                    fogtiles[variation][offsetIndex - 1] + tileLengths[offsetIndex - 1];
        }
    }

    _close(fd);
}

extern "C" void __fastcall Fog_Init(
    int unusedMode, const char *fogTilePath, int blackEnabled, int fogEnabled) {
    g_reportFile = DR_STR(fog_1ce030, "D:\\Dev\\Projects\\DarkReign\\Fog.c");
    g_reportLine = 1283;
    unsigned short initialVisibility = 0;
    Game_Report(
        64,
        DR_STR(fog_1ce050, "blackenabled=%d fogenabled=%d"),
        blackEnabled,
        fogEnabled);

    g_fogLowEnabled = (unsigned char)fogEnabled;
    g_fogHighEnabled = (unsigned char)blackEnabled;
    g_bypassTileVisibility = 0;

    if (!g_fogHighEnabled)
        initialVisibility = 0x8000;
    if (!g_fogLowEnabled)
        ++initialVisibility;

    for (int level = 0; level < 2; ++level) {
        for (int team = 0; team < 9; ++team) {
            unsigned short **&rows = (level ? g_teamHighVisibilityTiles : g_teamVisibleTiles)[team];
            rows = (unsigned short **)Game_Allocate(g_mapHeight * sizeof(*rows));
            if (!rows) {
                DR_ASSERT_FILE_AT(
                    1302,
                    fog_1ce088, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    fog_1ce070, "seeingmap[level][team]");
            }
            rows[0] = (unsigned short *)Game_Allocate(
                (g_mapHeight * g_mapWidth + 1) * sizeof(**rows));
            if (!rows[0]) {
                DR_ASSERT_FILE_AT(
                    1305,
                    fog_1ce0c4, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    fog_1ce0a8, "seeingmap[level][team][0]");
            }
            for (int y = 1; y < g_mapHeight; ++y)
                rows[y] = rows[y - 1] + g_mapWidth;
            for (int row = 0; row < g_mapHeight; ++row) {
                for (int x = 0; x < g_mapWidth; ++x)
                    rows[row][x] = initialVisibility;
            }
        }
    }

    for (int deltaIndex = 0; deltaIndex < 67; ++deltaIndex) {
        for (int radius = 0; radius < 20; ++radius) {
            if (!radius)
                altitude[deltaIndex][radius] = (int)0x80000000;
            else
                altitude[deltaIndex][radius] = int(double(deltaIndex - 33) / radius * g_fogAltitudeFixedScale);
        }
    }

    Fog_LoadFogTileFile(fogTilePath);
    fogReady = 1;
    Mapgrid_MarkDirtyRect(0, 0, g_mapWidth, g_mapHeight, 65535);
}
