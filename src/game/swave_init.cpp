#include <math.h>
#include <stdio.h>
#include "game_error.h"
#include "pcx.h"

struct WorldMarkSet;
extern "C" {
extern WorldMarkSet *g_worldMarkSets, *waveTail;
extern short g_worldMarkSize;
extern unsigned char *g_worldMarkScratch;
extern const unsigned short *g_worldMarkMasks[16];
void *__fastcall Game_Allocate(unsigned);
extern char g_graphicsPath[];
GraphBitmap waveBitmap = {};
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char waveAllocFile[];
extern const char waveLoadFile[];
extern const char waveScratchFile[];
extern const char waveCondition[];
extern const char wavePattern[];
extern const char waveLoadError[];
extern const char waveScratchError[];
extern const double waveSlope;
extern const double waveIntercept;
extern const double waveRound;
}

struct WaveMaskInput {
    unsigned char shades[256];
    char name[16];
};

extern "C" void __fastcall provisional_sub_54730() {
    g_worldMarkSets = 0;
    waveTail = 0;
    g_worldMarkSize = 32;
    for (int frame = 0; frame < 16; ++frame) {
        unsigned short *mask = static_cast<unsigned short *>(
            Game_Allocate(g_worldMarkSize * g_worldMarkSize * (2 * sizeof(unsigned short))));
        if (!mask) Game_Assert(327, waveAllocFile, waveCondition);

        WaveMaskInput input;
        sprintf(input.name, wavePattern, 'a' + frame);
        if (!Pcx_LoadBitmap(g_graphicsPath, input.name, &waveBitmap, g_worldMarkSize, g_worldMarkSize)) {
            g_errorFile = waveLoadFile;
            g_errorLine = 313;
            Game_Error(4, waveLoadError, input.name);
        }

        short phase = static_cast<short>(frame);
        if (phase >= 8) phase = 15 - phase;
        short half = g_worldMarkSize >> 1;
        double focal = (phase * waveSlope + waveIntercept) * half;
        int radiusSquared = half * half;
        double limit = radiusSquared - focal * focal;
        for (unsigned short i = 0; i < 256; ++i) {
            int adjustment;
            if (i < 128)
                adjustment = ((8 - phase) * (128 - i)) / 12;
            else
                adjustment = ((phase - 9) * (i - 128)) / 11;
            input.shades[i] = static_cast<unsigned char>(i + adjustment) >> 2;
        }

        // The zero-pixel lookup selects the first character of the formatted name.
        const unsigned char *end = reinterpret_cast<const unsigned char *>(&input) + sizeof(input.shades);
        unsigned short index = 0;
        unsigned short *sample = mask;
        for (short y = -half; y < half; ++y) {
            int yOffset = half + y;
            for (short x = -half; x < half;) {
                int xSquared = x * x;
                int ySquared = y * y;
                if (xSquared + ySquared >= limit) {
                    *sample = index;
                } else {
                    double depth = sqrt(static_cast<double>(radiusSquared - ySquared - xSquared));
                    short fromY = static_cast<short>(y / depth * focal + waveRound) + half;
                    short fromX = static_cast<short>(x / depth * focal + waveRound);
                    *sample = fromY * g_worldMarkSize + fromX + half;
                }
                short pixelX = x++;
                ++sample;
                ++index;
                int row = yOffset * g_worldMarkSize + half;
                *sample++ = end[-waveBitmap.pixels[row + pixelX]];
            }
        }
        Graph_FreeBitmap(&waveBitmap);
        g_worldMarkMasks[frame] = mask;
    }
    g_worldMarkScratch = static_cast<unsigned char *>(Game_Allocate(g_worldMarkSize * g_worldMarkSize));
    if (!g_worldMarkScratch) {
        g_errorFile = waveScratchFile;
        g_errorLine = 514;
        Game_Error(3, waveScratchError);
    }
}
