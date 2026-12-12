#include <cstddef>
#include <cstdint>
#include <cstring>

extern "C" {
extern unsigned char g_paletteShadeBytes[];
}

namespace {

// Skip `rows` full rows of format-zero RLE data (gap byte, then run header byte
// with bit 7 = remap flag and bits 0..6 = literal count, followed by literal bytes).
static const uint8_t *skipFormat0Rows(const uint8_t *src, int sourceWidth, int rows) {
    for (int r = 0; r < rows; ++r) {
        int rem = sourceWidth;
        while (rem > 0) {
            int gap = *src++;
            rem -= gap;
            if (rem <= 0) break;
            uint8_t hdr = *src++;
            int run = hdr & 0x7F;
            src += run;
            rem -= run;
        }
    }
    return src;
}

// Generic format-zero row decoder with caller-supplied run drawer.
// Calls `drawRun(dst, src, count, isRemapped)` for each visible literal/remapped segment.
template <typename DrawFn>
static void drawFormat0Generic(
    uint8_t *dest,
    int pitch,
    const uint8_t *src,
    int sourceWidth,
    int sourceX,
    int sourceY,
    int clipWidth,
    int clipHeight,
    DrawFn &&drawRun) {
    if (clipWidth <= 0 || clipHeight <= 0 || sourceWidth <= 0) return;
    src = skipFormat0Rows(src, sourceWidth, sourceY);
    const int clipEnd = sourceX + clipWidth;

    for (int row = 0; row < clipHeight; ++row) {
        uint8_t *rowDst = dest + static_cast<ptrdiff_t>(row) * pitch;
        int x = 0;
        while (x < sourceWidth) {
            int gap = *src++;
            x += gap;
            if (x >= sourceWidth) break;

            uint8_t hdr = *src++;
            bool isRemapped = (hdr & 0x80) != 0;
            int run = hdr & 0x7F;
            const uint8_t *runData = src;
            src += run;

            int segStart = x > sourceX ? x : sourceX;
            int segEnd = (x + run) < clipEnd ? (x + run) : clipEnd;
            if (segStart < segEnd) {
                int skip = segStart - x;
                int count = segEnd - segStart;
                drawRun(rowDst + (segStart - sourceX), runData + skip, count, isRemapped, row);
            }
            x += run;
        }
    }
}

}  // namespace

extern "C" {

void Raster_Fill(unsigned char *pixels, int rowTail, int width, int height, int color) {
    if (!pixels || width <= 0 || height <= 0) return;
    uint8_t c = static_cast<uint8_t>(color);
    for (int y = 0; y < height; ++y) {
        std::memset(pixels, c, static_cast<size_t>(width));
        pixels += width + rowTail;
    }
}

void Raster_Copy(
    const unsigned char *source,
    unsigned char *destination,
    int sourceTail,
    int destinationTail,
    int width,
    int height) {
    if (!source || !destination || width <= 0 || height <= 0) return;
    for (int y = 0; y < height; ++y) {
        std::memcpy(destination, source, static_cast<size_t>(width));
        source += width + sourceTail;
        destination += width + destinationTail;
    }
}

void Raster_CopyRemapped(
    const unsigned char *source,
    unsigned char *destination,
    int sourceTail,
    int destinationTail,
    int width,
    int height,
    const unsigned char *remapTable) {
    if (!source || !destination || !remapTable || width <= 0 || height <= 0) return;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            destination[x] = remapTable[source[x]];
        }
        source += width + sourceTail;
        destination += width + destinationTail;
    }
}

void Raster_CopyTransparent(
    const unsigned char *source,
    unsigned char *destination,
    int sourceTail,
    int destinationTail,
    int width,
    int height) {
    if (!source || !destination || width <= 0 || height <= 0) return;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            uint8_t px = source[x];
            if (px != 0) destination[x] = px;
        }
        source += width + sourceTail;
        destination += width + destinationTail;
    }
}

void Raster_CopyTransparentRemapped(
    unsigned char *destination,
    const unsigned char *source,
    int width,
    int height,
    int destinationTail,
    int sourceTail,
    const unsigned char *remapTable) {
    if (!source || !destination || !remapTable || width <= 0 || height <= 0) return;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            uint8_t px = source[x];
            if (px != 0) destination[x] = remapTable[px];
        }
        source += width + sourceTail;
        destination += width + destinationTail;
    }
}

void Raster_ConvertIndexedTo8(
    void *dest,
    const void *src,
    int height,
    int width,
    int srcPitch,
    int destPitch,
    const uint32_t *remap) {
    if (!dest || !src || !remap || width <= 0 || height <= 0) return;
    const uint8_t *s = static_cast<const uint8_t *>(src);
    uint8_t *d = static_cast<uint8_t *>(dest);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            d[x] = static_cast<uint8_t>(remap[s[x]] & 0xFFu);
        }
        s += srcPitch;
        d += destPitch;
    }
}

void Raster_ConvertIndexedTo16(
    void *dest,
    const void *src,
    int height,
    int width,
    int srcPitch,
    int destPitch,
    const uint32_t *remap) {
    if (!dest || !src || !remap || width <= 0 || height <= 0) return;
    const uint8_t *s = static_cast<const uint8_t *>(src);
    uint8_t *d = static_cast<uint8_t *>(dest);
    for (int y = 0; y < height; ++y) {
        uint16_t *d16 = reinterpret_cast<uint16_t *>(d);
        for (int x = 0; x < width; ++x) {
            d16[x] = static_cast<uint16_t>(remap[s[x]] & 0xFFFFu);
        }
        s += srcPitch;
        d += destPitch;
    }
}

void Raster_ConvertIndexedTo24(
    void *dest,
    const void *src,
    int height,
    int width,
    int srcPitch,
    int destPitch,
    const uint32_t *palette) {
    if (!dest || !src || !palette || width <= 0 || height <= 0) return;
    const uint8_t *s = static_cast<const uint8_t *>(src);
    uint8_t *d = static_cast<uint8_t *>(dest);
    for (int y = 0; y < height; ++y) {
        uint8_t *rowOut = d;
        for (int x = 0; x < width; ++x) {
            uint32_t c = palette[s[x]];
            rowOut[0] = static_cast<uint8_t>(c & 0xFFu);
            rowOut[1] = static_cast<uint8_t>((c >> 8) & 0xFFu);
            rowOut[2] = static_cast<uint8_t>((c >> 16) & 0xFFu);
            rowOut += 3;
        }
        s += srcPitch;
        d += destPitch;
    }
}

void Raster_ConvertIndexedTo32(
    void *dest,
    const void *src,
    int height,
    int width,
    int srcPitch,
    int destPitch,
    const uint32_t *remap) {
    if (!dest || !src || !remap || width <= 0 || height <= 0) return;
    const uint8_t *s = static_cast<const uint8_t *>(src);
    uint8_t *d = static_cast<uint8_t *>(dest);
    for (int y = 0; y < height; ++y) {
        uint32_t *d32 = reinterpret_cast<uint32_t *>(d);
        for (int x = 0; x < width; ++x) {
            d32[x] = remap[s[x]];
        }
        s += srcPitch;
        d += destPitch;
    }
}

void Raster_DrawPacked(
    unsigned char *dest,
    int pitch,
    const void *encoded,
    int sourceWidth,
    int sourceX,
    int sourceY,
    int clipWidth,
    int clipHeight,
    const unsigned char *remapTable) {
    drawFormat0Generic(
        dest, pitch, static_cast<const uint8_t *>(encoded),
        sourceWidth, sourceX, sourceY, clipWidth, clipHeight,
        [remapTable](uint8_t *dst, const uint8_t *runData, int count, bool isRemapped, int) {
            if (isRemapped) {
                for (int i = 0; i < count; ++i) dst[i] = remapTable[runData[i]];
            } else {
                std::memcpy(dst, runData, static_cast<size_t>(count));
            }
        });
}

void Raster_DrawPacked1(
    unsigned char *dest,
    int pitch,
    const void *encoded,
    int sourceWidth,
    int sourceX,
    int sourceY,
    int clipWidth,
    int clipHeight,
    const unsigned char *remapTable) {
    drawFormat0Generic(
        dest, pitch, static_cast<const uint8_t *>(encoded),
        sourceWidth, sourceX, sourceY, clipWidth, clipHeight,
        [remapTable](uint8_t *dst, const uint8_t *runData, int count, bool, int) {
            for (int i = 0; i < count; ++i) dst[i] = remapTable[runData[i]];
        });
}

void Raster_DrawPacked2(
    unsigned char *dest,
    int pitch,
    const void *encoded,
    int sourceWidth,
    int sourceX,
    int sourceY,
    int clipWidth,
    int clipHeight,
    const unsigned char *remapTable) {
    drawFormat0Generic(
        dest, pitch, static_cast<const uint8_t *>(encoded),
        sourceWidth, sourceX, sourceY, clipWidth, clipHeight,
        [remapTable](uint8_t *dst, const uint8_t *, int count, bool, int) {
            for (int i = 0; i < count; ++i) dst[i] = remapTable[dst[i]];
        });
}

void Raster_DrawPackedTinted(
    unsigned char *dest,
    int pitch,
    const void *encoded,
    int sourceWidth,
    int sourceX,
    int sourceY,
    int clipWidth,
    int clipHeight,
    const unsigned char *remapTable,
    int tint,
    int originalY) {
    uint8_t tintByte = static_cast<uint8_t>(tint);
    drawFormat0Generic(
        dest, pitch, static_cast<const uint8_t *>(encoded),
        sourceWidth, sourceX, sourceY, clipWidth, clipHeight,
        [remapTable, tintByte, originalY](
            uint8_t *dst, const uint8_t *runData, int count, bool isRemapped, int row) {
            int curY = originalY + row;
            for (int i = 0; i < count; ++i) {
                uintptr_t parity = (static_cast<uintptr_t>(curY) + reinterpret_cast<uintptr_t>(dst + i)) & 1u;
                if (parity == 0) {
                    dst[i] = tintByte;
                } else {
                    dst[i] = isRemapped ? remapTable[runData[i]] : runData[i];
                }
            }
        });
}

void Raster_BlendPacked(
    unsigned char *dest,
    int pitch,
    const void *encoded,
    int sourceWidth,
    int sourceX,
    int sourceY,
    int clipWidth,
    int clipHeight,
    const unsigned char *remapTable,
    const unsigned char *blendTable) {
    drawFormat0Generic(
        dest, pitch, static_cast<const uint8_t *>(encoded),
        sourceWidth, sourceX, sourceY, clipWidth, clipHeight,
        [remapTable, blendTable](uint8_t *dst, const uint8_t *runData, int count, bool isRemapped, int) {
            for (int i = 0; i < count; ++i) {
                uint8_t srcPx = isRemapped ? remapTable[runData[i]] : runData[i];
                dst[i] = blendTable[(static_cast<unsigned>(srcPx) << 8) | dst[i]];
            }
        });
}

void Raster_BlendPackedAlternate(
    unsigned char *dest,
    int pitch,
    const void *encoded,
    int sourceWidth,
    int sourceX,
    int sourceY,
    int clipWidth,
    int clipHeight,
    const unsigned char *remapTable,
    const unsigned char *blendTable) {
    drawFormat0Generic(
        dest, pitch, static_cast<const uint8_t *>(encoded),
        sourceWidth, sourceX, sourceY, clipWidth, clipHeight,
        [remapTable, blendTable](uint8_t *dst, const uint8_t *runData, int count, bool isRemapped, int) {
            for (int i = 0; i < count; ++i) {
                uint8_t srcPx = isRemapped ? remapTable[runData[i]] : runData[i];
                dst[i] = blendTable[(static_cast<unsigned>(dst[i]) << 8) | srcPx];
            }
        });
}

// SSPR format1: alternating gap length byte and covered length byte (no literal bytes).
void Raster_DrawPackedFormat1(
    unsigned char *dest,
    int pitch,
    const void *encoded,
    int sourceWidth,
    int sourceX,
    int sourceY,
    int clipWidth,
    int clipHeight,
    const unsigned char *remapTable) {
    if (clipWidth <= 0 || clipHeight <= 0 || sourceWidth <= 0) return;
    const uint8_t *src = static_cast<const uint8_t *>(encoded);
    for (int r = 0; r < sourceY; ++r) {
        int rem = sourceWidth;
        while (rem > 0) {
            rem -= *src++;
            if (rem <= 0) break;
            rem -= *src++;
        }
    }
    const int clipEnd = sourceX + clipWidth;
    for (int row = 0; row < clipHeight; ++row) {
        uint8_t *rowDst = dest + static_cast<ptrdiff_t>(row) * pitch;
        int x = 0;
        while (x < sourceWidth) {
            int gap = *src++;
            x += gap;
            if (x >= sourceWidth) break;
            int run = *src++;
            int segStart = x > sourceX ? x : sourceX;
            int segEnd = (x + run) < clipEnd ? (x + run) : clipEnd;
            for (int px = segStart; px < segEnd; ++px) {
                uint8_t &d = rowDst[px - sourceX];
                d = remapTable[d];
            }
            x += run;
        }
    }
}

// LSPR format2: pairs of (span_length, table_row); row 0 = transparent, nonzero = remap_table[(table_row << 8) | dst].
void Raster_DrawPackedFormat2(
    unsigned char *dest,
    int pitch,
    const void *encoded,
    int sourceWidth,
    int sourceX,
    int sourceY,
    int clipWidth,
    int clipHeight,
    const unsigned char *remapTable) {
    if (clipWidth <= 0 || clipHeight <= 0 || sourceWidth <= 0) return;
    const uint8_t *src = static_cast<const uint8_t *>(encoded);
    for (int r = 0; r < sourceY; ++r) {
        int rem = sourceWidth;
        while (rem > 0) {
            rem -= src[0];
            src += 2;
        }
    }
    const int clipEnd = sourceX + clipWidth;
    for (int row = 0; row < clipHeight; ++row) {
        uint8_t *rowDst = dest + static_cast<ptrdiff_t>(row) * pitch;
        int x = 0;
        while (x < sourceWidth) {
            int span = src[0];
            uint8_t tableRow = src[1];
            src += 2;
            if (tableRow != 0) {
                int segStart = x > sourceX ? x : sourceX;
                int segEnd = (x + span) < clipEnd ? (x + span) : clipEnd;
                const unsigned base = static_cast<unsigned>(tableRow) << 8;
                for (int px = segStart; px < segEnd; ++px) {
                    uint8_t &d = rowDst[px - sourceX];
                    d = remapTable[base | d];
                }
            }
            x += span;
        }
    }
}

void Raster_DrawWorldMark(
    unsigned char *framebuffer,
    const unsigned short *samples,
    unsigned char *scratch,
    int x,
    int y,
    int side) {
    if (!framebuffer || !samples || !scratch || side <= 0) return;
    constexpr int kFbPitch = 640;
    uint8_t *fbStart = framebuffer + static_cast<ptrdiff_t>(y) * kFbPitch + x;

    // Stage background square into scratch
    for (int r = 0; r < side; ++r) {
        std::memcpy(scratch + static_cast<ptrdiff_t>(r) * side, fbStart + static_cast<ptrdiff_t>(r) * kFbPitch, static_cast<size_t>(side));
    }

    // Apply 4-byte sample records: (uint16_t srcIdx, uint8_t shade, uint8_t pad)
    const uint8_t *s = reinterpret_cast<const uint8_t *>(samples);
    for (int r = 0; r < side; ++r) {
        uint8_t *dstRow = fbStart + static_cast<ptrdiff_t>(r) * kFbPitch;
        for (int c = 0; c < side; ++c) {
            uint16_t srcIdx = static_cast<uint16_t>(s[0] | (static_cast<uint16_t>(s[1]) << 8));
            uint8_t shade = s[2];
            s += 4;
            uint8_t bg = scratch[srcIdx];
            dstRow[c] = g_paletteShadeBytes[(static_cast<unsigned>(shade) << 8) | bg];
        }
    }
}

void Raster_DrawPhaseEffect(
    unsigned char *destination,
    const void *mask,
    unsigned char *scratch,
    int drawX,
    int drawY,
    int size,
    int clipLeft,
    int clipTop,
    int clipRight,
    int clipBottom) {
    if (!destination || !mask || !scratch || size <= 0) return;
    constexpr int kScreenPitch = 640;
    if (drawX > clipRight || drawY > clipBottom) return;
    int right = drawX + size;
    int bottom = drawY + size;
    if (right < clipLeft || bottom < clipTop) return;

    int maskX = 0;
    int maskY = 0;
    int left = drawX;
    int top = drawY;
    if (left < clipLeft) {
        maskX = clipLeft - left;
        left = clipLeft;
    }
    if (top < clipTop) {
        maskY = clipTop - top;
        top = clipTop;
    }
    if (right > clipRight) right = clipRight;
    if (bottom > clipBottom) bottom = clipBottom;

    int visW = right - left;
    int visH = bottom - top;
    if (visW <= 0 || visH <= 0) return;

    uint8_t *dstStart = destination + static_cast<ptrdiff_t>(top) * kScreenPitch + left;
    for (int r = 0; r < visH; ++r) {
        std::memcpy(
            scratch + static_cast<ptrdiff_t>(maskY + r) * size + maskX,
            dstStart + static_cast<ptrdiff_t>(r) * kScreenPitch,
            static_cast<size_t>(visW));
    }

    const uint8_t *maskBytes = static_cast<const uint8_t *>(mask);
    for (int r = 0; r < visH; ++r) {
        uint8_t *dstRow = dstStart + static_cast<ptrdiff_t>(r) * kScreenPitch;
        const uint8_t *s = maskBytes + (static_cast<ptrdiff_t>(maskY + r) * size + maskX) * 4;
        for (int c = 0; c < visW; ++c) {
            uint16_t srcIdx = static_cast<uint16_t>(s[0] | (static_cast<uint16_t>(s[1]) << 8));
            uint8_t shade = s[2];
            s += 4;
            uint8_t bg = scratch[srcIdx];
            dstRow[c] = g_paletteShadeBytes[(static_cast<unsigned>(shade) << 8) | bg];
        }
    }
}

void Raster_ApplyVisibility(
    unsigned char *destination,
    int destinationPitch,
    int x,
    int y,
    int width,
    int height,
    const unsigned short *seeing,
    int seeingPitch,
    const unsigned char *shades) {
    if (!destination || !seeing || !shades || width <= 0 || height <= 0) return;
    uint8_t *dstRow = destination + static_cast<ptrdiff_t>(y) * destinationPitch + x;
    const uint8_t *seeRow = reinterpret_cast<const uint8_t *>(seeing);
    for (int r = 0; r < height; ++r) {
        const uint16_t *see = reinterpret_cast<const uint16_t *>(seeRow);
        for (int c = 0; c < width; ++c) {
            uint16_t v = see[c];
            if ((v & 0x8000u) == 0) {
                dstRow[c] = 0;
            } else if ((v & 0x7FFFu) == 0) {
                dstRow[c] = shades[dstRow[c]];
            }
        }
        dstRow += destinationPitch;
        seeRow += seeingPitch;
    }
}

}  // extern "C"
