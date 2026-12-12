#include "game_report.h"

#include <stdio.h>

extern "C" {
extern unsigned long g_crcTable[256];
extern const char g_crcFileMode[];
extern const char g_crcSourcePath[];
extern const char g_crcFileFormat[];

void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
}

extern "C" unsigned long __fastcall Crc_File(const char *filename) {
    FILE *file = fopen(filename, g_crcFileMode);
    if (!file) {
        return 0;
    }

    unsigned long crc = 0xffffffffUL;
    unsigned char *buffer = static_cast<unsigned char *>(Game_Allocate(0x10000));
    unsigned long totalLength = 0;
    unsigned int bytesRead;

    do {
        bytesRead = fread(buffer, 1, 0x10000, file);
        totalLength += bytesRead;

        const unsigned char *data = buffer;
        unsigned int count = bytesRead;
        unsigned long work = ~crc;
        if (count) {
            do {
                work = (work << 8) ^ g_crcTable[(work >> 24) ^ *data++];
            } while (--count);
        }
        crc = ~work;
    } while (bytesRead == 0x10000);

    Game_FreeSlot(&buffer);
    fclose(file);

    g_reportFile = g_crcSourcePath;
    g_reportLine = 234;
    Game_Report(0x1000, g_crcFileFormat, crc, totalLength, filename);

    return ~crc;
}
