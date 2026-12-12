// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x71330, 0x716e4) (948 bytes).
// Queue symbol: @provisional_sub_71330@24 (BMP ('BM'/'rb') loader routine).
// Reconstructed as @Bmp_Load@24.
// Loads an uncompressed 8-bit or 24-bit Windows/OS2 BMP file into a top-down
// pixel buffer (converting 24-bit BGR scanlines to RGB) and optionally extracts
// the 256-entry RGB palette for 8-bit images.

#include <stdio.h>
#include <string.h>
#include "retail_strings.h"

#pragma pack(push, 1)
struct BmpCoreHeader {
    char signature[2];
    unsigned int fileSize;
    unsigned short reserved1;
    unsigned short reserved2;
    unsigned int dataOffset;
    unsigned int headerSize;
    unsigned short width;
    unsigned short height;
    unsigned short planes;
    unsigned short bitCount;
};

struct BmpInfoHeader {
    char signature[2];
    unsigned int fileSize;
    unsigned short reserved1;
    unsigned short reserved2;
    unsigned int dataOffset;
    unsigned int headerSize;
    int width;
    int height;
    unsigned short planes;
    unsigned short bitCount;
    unsigned int compression;
    unsigned int imageSize;
    int xPelsPerMeter;
    int yPelsPerMeter;
    unsigned int clrUsed;
    unsigned int clrImportant;
};

union BmpFileHeader {
    char raw[54];
    BmpCoreHeader core;
    BmpInfoHeader info;
};

struct BmpPaletteQuad {
    unsigned char blue;
    unsigned char green;
    unsigned char red;
    unsigned char reserved;
};
#pragma pack(pop)

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);

extern const char g_bmpReadBinaryMode[];      // RVA 0x1e6d20 ("rb")
extern const char g_bmpSignature[];           // RVA 0x1e6d24 ("BM")
BmpPaletteQuad g_bmpPaletteBuffer[256] = {}; // RVA 0x244b28 (1024 bytes)

int __fastcall Bmp_Load(const char *path, unsigned char **pixels,
                        unsigned char **palette, int *width, int *height,
                        int *depth)
{
    BmpFileHeader header;
    int paddedRowBytes;
    int y;
    unsigned char *scanline;
    FILE *file;
    int rowBytes;

    file = fopen(path, DR_STR(g_bmpReadBinaryMode, "rb"));
    if (!file) {
        return 1;
    }

    if (fread(&header, sizeof(BmpFileHeader), 1, file) != 1) {
        fclose(file);
        return 1;
    }

    if (strncmp(header.raw, DR_STR(g_bmpSignature, "BM"), 2) != 0) {
        fclose(file);
        return 2;
    }

    if (header.info.headerSize == 12) {
        *width = header.core.width;
        *height = header.core.height;
        *depth = header.core.bitCount;
        fseek(file, 26, SEEK_SET);
    } else {
        *width = header.info.width;
        *height = header.info.height;
        *depth = header.info.bitCount;
        if (header.info.compression != 0) {
            fclose(file);
            return 3;
        }
    }

    if (*depth != 8 && *depth != 24) {
        fclose(file);
        return 3;
    }

    if (*depth == 8) {
        rowBytes = *width;
    } else if (*depth == 24) {
        rowBytes = *width * 3;
    }

    paddedRowBytes = (rowBytes + 3) & ~3;
    scanline = (unsigned char *)Game_Allocate(paddedRowBytes);
    if (!scanline) {
        fclose(file);
        return 1;
    }

    if (palette) {
        if (*depth == 8) {
            fread(g_bmpPaletteBuffer, 1024, 1, file);
            *palette = (unsigned char *)Game_Allocate(768);
            if (!*palette) {
                fclose(file);
                Game_FreeSlot(&scanline);
                return 1;
            }
            for (int i = 0; i < 256; i++) {
                (*palette)[i * 3]     = g_bmpPaletteBuffer[i].red;
                (*palette)[i * 3 + 1] = g_bmpPaletteBuffer[i].green;
                (*palette)[i * 3 + 2] = g_bmpPaletteBuffer[i].blue;
            }
        } else {
            *palette = 0;
        }
    }

    if (pixels) {
        *pixels = (unsigned char *)Game_Allocate((*height) * rowBytes);
        if (!*pixels) {
            fclose(file);
            Game_FreeSlot(&scanline);
            if (palette && *palette) {
                Game_FreeSlot(palette);
                *palette = 0;
            }
            return 1;
        }

        fseek(file, header.info.dataOffset, SEEK_SET);

        int dstOffset = (*height - 1) * rowBytes;
        for (y = 0; y < *height; y++, dstOffset -= rowBytes) {
            if (fread(scanline, paddedRowBytes, 1, file) != 1) {
                fclose(file);
                Game_FreeSlot(&scanline);
                if (palette && *palette) {
                    Game_FreeSlot(palette);
                    *palette = 0;
                }
                Game_FreeSlot(pixels);
                *pixels = 0;
                return 1;
            }

            if (*depth == 8) {
                memmove(*pixels + dstOffset, scanline, rowBytes);
            } else {
                for (int x = 0; x < rowBytes; x += 3) {
                    (*pixels)[dstOffset + x]     = scanline[x + 2];
                    (*pixels)[dstOffset + x + 1] = scanline[x + 1];
                    (*pixels)[dstOffset + x + 2] = scanline[x];
                }
            }
        }
    }

    fclose(file);
    Game_FreeSlot(&scanline);
    return 0;
}
}
