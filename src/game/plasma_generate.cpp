#include <MATH.H>
#include <STRING.H>
#include "game_error.h"
#include "game_report.h"

extern "C" {
__declspec(dllimport) unsigned long __stdcall timeGetTime();
void *__fastcall Game_Allocate(unsigned);
void __fastcall Game_FreeSlot(void *);
void __fastcall Plasma_Subdivide(short, short, short, short);

extern short plasmaWidth, plasmaShift, plasmaMask;
extern unsigned plasmaSeed;
extern unsigned char *plasmaData;
extern const char plasmaErrorPath[], plasmaReportPath[];
extern const char plasmaAllocationText[], plasmaTimingText[];
}

static inline unsigned char nextCorner()
{
    plasmaSeed = 2273u * plasmaSeed + 31;
    return (unsigned char)(plasmaSeed % 143 + 1);
}

static inline void pixel(int x, int y, unsigned char color)
{
    unsigned char *row = plasmaData + (y << plasmaShift);
    row[x] = color;
}

extern "C" void __fastcall provisional_sub_58540(
    unsigned char *dest, short width, short height, unsigned char roughness, unsigned seed)
{
    unsigned long start = timeGetTime();
    plasmaSeed = seed;
    plasmaWidth = width;
    short largest = height > width ? height : width;
    short shift = (short)(log((double)largest) / log(2.0)) + 1;
    int side = (int)pow(2.0, (double)shift);
    plasmaShift = shift;
    plasmaData = (unsigned char *)Game_Allocate(side * side);
    if (!plasmaData) {
        g_errorFile = plasmaErrorPath;
        g_errorLine = 115;
        Game_Error(3, plasmaAllocationText);
    }
    memset(plasmaData, 0, side * side);
    pixel(0, 0, nextCorner());
    pixel(side - 1, 0, nextCorner());
    pixel(0, side - 1, nextCorner());
    pixel(side - 1, side - 1, nextCorner());
    plasmaMask = (short)(0xffff >> roughness);
    Plasma_Subdivide(0, 0, (short)(side - 1), (short)(side - 1));
    for (int y = 0; y < height; ++y) {
        memcpy(dest + y * width, plasmaData + y * side, width);
    }
    Game_FreeSlot(&plasmaData);
    unsigned long elapsed = timeGetTime() - start;
    g_reportFile = plasmaReportPath;
    g_reportLine = 151;
    Game_Report(0x1000, plasmaTimingText, width, height, elapsed);
}
