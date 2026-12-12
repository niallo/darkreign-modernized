/*
 * Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x411e0, 0x412d0) (240 B)
 * Source unit: D:\Dev\Projects\DarkReign\Unitmove.c (lines 167-168)
 * Legacy/provisional binding: @provisional_sub_411e0@20
 */
#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern const char g_unitMoveVectorMinCondition[];
extern const char retail_source_path_001d5660[];
extern const char g_unitMoveVectorMaxCondition[];
extern const char retail_source_path_001d5694[];
}

extern "C" void __fastcall UnitMove_StepByVector(
    int vector,
    int y,
    int x,
    int *out_y,
    int *out_x)
{
    if (vector < 0) {
        DR_ASSERT_FILE_AT(
            167,
            retail_source_path_001d5660,
            "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
            g_unitMoveVectorMinCondition,
            "vector >= 0");
    }
    if (vector > 7) {
        DR_ASSERT_FILE_AT(
            168,
            retail_source_path_001d5694,
            "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
            g_unitMoveVectorMaxCondition,
            "vector <= 7");
    }

    switch (vector) {
    case 0:
        y--;
        *out_y = y;
        *out_x = x;
        break;
    case 1:
        y--;
        x++;
        *out_y = y;
        *out_x = x;
        break;
    case 2:
        x++;
        *out_y = y;
        *out_x = x;
        break;
    case 3:
        y++;
        x++;
        *out_y = y;
        *out_x = x;
        break;
    case 4:
        y++;
        *out_y = y;
        *out_x = x;
        break;
    case 5:
        y++;
        x--;
        *out_y = y;
        *out_x = x;
        break;
    case 6:
        x--;
        *out_y = y;
        *out_x = x;
        break;
    case 7:
        y--;
        x--;
        *out_y = y;
        *out_x = x;
        break;
    }
}
