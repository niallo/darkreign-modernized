// Recovery of GOG 2.1.0.46 DKREIGN.EXE [0x15590, 0x1567b) (235 bytes).
// Queue symbol: provisional_sub_15590 (Crc32.c line 234).
// Updates a running CRC-32 seed over the contents of a file in 64 KiB chunks,
// logs the intermediate inverted CRC, total byte length and filename via
// Game_Report, and returns the finalized CRC-32 (or 0 if fopen fails).
#include "game_report.h"
#include "retail_strings.h"

#include <stdio.h>

extern "C" {
extern unsigned long g_crcTable[256];
extern const char g_crcFileMode[];
extern const char g_crcSourcePath[];
extern const char g_crcFileFormat[];

void *__fastcall Game_Allocate(unsigned int size);
void __fastcall Game_FreeSlot(void *slot);
}

static inline unsigned long Crc32_UpdateBuffer(unsigned long crc, const unsigned char *data, unsigned int count) {
    if (count) {
        do {
            crc = (crc << 8) ^ g_crcTable[(crc >> 24) ^ *data++];
        } while (--count);
    }
    return crc;
}

extern "C" unsigned long __fastcall Crc32_UpdateFile(unsigned long seed, const char *filename) {
    FILE *file = fopen(filename, DR_STR(g_crcFileMode, "rb"));
    if (!file) {
        return 0;
    }

    unsigned long crc = ~seed;
    unsigned char *buffer = static_cast<unsigned char *>(Game_Allocate(0x10000));
    unsigned long totalLength = 0;
    unsigned int bytesRead;

    do {
        crc = ~crc;
        bytesRead = fread(buffer, 1, 0x10000, file);
        totalLength += bytesRead;
        crc = ~Crc32_UpdateBuffer(crc, buffer, bytesRead);
    } while (bytesRead == 0x10000);

    Game_FreeSlot(&buffer);
    fclose(file);

    g_reportFile = DR_STR(g_crcSourcePath, "D:\\Dev\\Projects\\DarkReign\\Crc32.c");
    g_reportLine = 234;
    Game_Report(0x1000, DR_STR(g_crcFileFormat, "CRC: %08xh LENGTH: %8u FILENAME: %s "), crc, totalLength, filename);

    return ~crc;
}
