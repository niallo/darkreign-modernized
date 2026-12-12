#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *expr);
extern const char retail_source_path_001d55f8[]; // "D:\\Dev\\Projects\\DarkReign\\Unitmove.c" (RVA 0x1d55f8)
extern const char retail_source_path_001d562c[]; // "D:\\Dev\\Projects\\DarkReign\\Unitmove.c" (RVA 0x1d562c)
extern const char g_unitStepVectorMinExpr[];     // "vector >= 0" (RVA 0x1d55ec)
extern const char g_unitStepVectorMaxExpr[];     // "vector <= 7" (RVA 0x1d5620)
}

// GOG 2.1.0.46 DKREIGN.EXE decoded [0x410c0, 0x411b2) (242 bytes), Unitmove.c.
// Formerly queued as @provisional_sub_410c0@20.
// Steps tile coordinates (x, y) by one tile in 8-way direction `vector` (0..7,
// counter-clockwise starting from East: E, NE, N, NW, W, SW, S, SE) and writes
// the resulting coordinates to (*outX, *outY).
extern "C" void __fastcall Unit_StepTileByVector(
    int vector, int x, int y, int *outX, int *outY) {
    if (vector < 0) {
        DR_ASSERT_FILE_AT(
            115,
            retail_source_path_001d55f8, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
            g_unitStepVectorMinExpr, "vector >= 0");
    }
    if (vector > 7) {
        DR_ASSERT_FILE_AT(
            116,
            retail_source_path_001d562c, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
            g_unitStepVectorMaxExpr, "vector <= 7");
    }

    switch (vector) {
    case 0:
        *outX = x + 1;
        *outY = y;
        break;
    case 1:
        *outX = x + 1;
        *outY = y - 1;
        break;
    case 2:
        *outX = x;
        *outY = y - 1;
        break;
    case 3:
        *outX = x - 1;
        *outY = y - 1;
        break;
    case 4:
        *outX = x - 1;
        *outY = y;
        break;
    case 5:
        *outX = x - 1;
        *outY = y + 1;
        break;
    case 6:
        *outX = x;
        *outY = y + 1;
        break;
    case 7:
        *outX = x + 1;
        *outY = y + 1;
        break;
    }
}
