// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x716f0, 0x71a84) (916 bytes).
// Companion BMP writer to Bmp_Load (RVA 0x71330, src/bmp_load_71330.cpp).
// Reconstructed as @Bitmap_SaveBmp@24.
// Writes an uncompressed 8-bit or 24-bit bottom-up Windows BMP file from a
// top-down pixel buffer (converting 24-bit RGB scanlines to BGR) and optional
// 256-entry RGB palette for 8-bit images.

#include <stdio.h>
#include <string.h>
#include "retail_strings.h"

#pragma pack(push, 1)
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

extern const char g_bmpWriteBinaryMode[]; // RVA 0x1e6d28 ("wb")
extern const char g_bmpWriteSignature[];  // RVA 0x1e6d2c ("BM")

int __fastcall Bitmap_SaveBmp(const char *path, const unsigned char *pixels,
                              const unsigned char *palette, int width,
                              int height, int depth)
{
    BmpInfoHeader header;
    int paddedRowBytes;
    int y;
    unsigned char *scanline;
    FILE *file;
    int rowBytes;

    if (depth != 8 && depth != 24) {
        return 3;
    }

    file = fopen(path, DR_STR(g_bmpWriteBinaryMode, "wb"));
    if (!file) {
        return 1;
    }

    memmove(header.signature, DR_STR(g_bmpWriteSignature, "BM"), 2);

    if (depth == 8) {
        header.dataOffset = 1078;
        header.headerSize = 40;
        header.width = width;
        header.height = height;
        header.planes = 1;
        header.bitCount = 8;
        header.fileSize = width * height + 1078;
        header.imageSize = width * height;
        header.compression = 0;
        header.xPelsPerMeter = 0;
        header.yPelsPerMeter = 0;
        header.clrUsed = 0;
        header.clrImportant = 0;
    } else if (depth == 24) {
        header.dataOffset = 54;
        header.headerSize = 40;
        header.width = width;
        header.height = height;
        header.planes = 1;
        header.bitCount = 24;
        header.fileSize = width * height * 3 + 54;
        header.imageSize = width * height * 3;
        header.compression = 0;
        header.xPelsPerMeter = 0;
        header.yPelsPerMeter = 0;
        header.clrUsed = 0;
        header.clrImportant = 0;
    }

    if (fwrite(&header, sizeof(BmpInfoHeader), 1, file) != 1) {
        fclose(file);
        _unlink(path);
        return 1;
    }

    if (depth == 8) {
        BmpPaletteQuad paletteBuf[256];

        if (palette) {
            for (int i = 0; i < 256; i++) {
                paletteBuf[i].red = palette[i * 3];
                paletteBuf[i].green = palette[i * 3 + 1];
                paletteBuf[i].blue = palette[i * 3 + 2];
            }
        } else {
            memset(paletteBuf, 0, sizeof(paletteBuf));
        }

        if (fwrite(paletteBuf, sizeof(paletteBuf), 1, file) != 1) {
            fclose(file);
            _unlink(path);
            return 1;
        }
    }

    if (depth == 8) {
        rowBytes = width;
    } else if (depth == 24) {
        rowBytes = width * 3;
    }

    paddedRowBytes = (rowBytes + 3) & ~3;
    scanline = (unsigned char *)Game_Allocate(paddedRowBytes);
    if (!scanline) {
        fclose(file);
        _unlink(path);
        return 1;
    }

    memset(scanline, 0, paddedRowBytes);

    if (pixels) {
        int srcOffset = (height - 1) * rowBytes;
        for (y = 0; y < height; y++, srcOffset -= rowBytes) {
            if (depth == 8) {
                memmove(scanline, pixels + srcOffset, rowBytes);
            } else {
                for (int x = 0; x < rowBytes; x += 3) {
                    scanline[x] = pixels[srcOffset + x + 2];
                    scanline[x + 1] = pixels[srcOffset + x + 1];
                    scanline[x + 2] = pixels[srcOffset + x];
                }
            }

            if (fwrite(scanline, paddedRowBytes, 1, file) != 1) {
                fclose(file);
                _unlink(path);
                Game_FreeSlot(&scanline);
                return 1;
            }
        }
    } else {
        for (y = 0; y < height; y++) {
            if (fwrite(scanline, paddedRowBytes, 1, file) != 1) {
                fclose(file);
                _unlink(path);
                Game_FreeSlot(&scanline);
                return 1;
            }
        }
    }

    fclose(file);
    Game_FreeSlot(&scanline);
    return 0;
}
}
