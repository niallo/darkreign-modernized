// GOG 2.1.0.46 DKREIGN.EXE RVA [0x55b60, 0x55be4) (132 bytes).
// Existing binding: @setBlipRGB@16 (blip.c routine at 0x55b60).
// Asserts btype != NULL (line 196) and btype->form == BF_CIRCLE (line 197),
// clamps red, green, and blue to [0, 31], and stores the packed 15-bit RGB555
// color value (((red << 5) + green) << 5) + blue into btype->color (+0x04).

#include "retail_strings.h"

enum BlipForm {
    BF_CIRCLE = 0
};

struct BlipType {
    int form;           // +0x00
    int color;          // +0x04
    int life;           // +0x08
    int speed;          // +0x0c
    int repeats;        // +0x10
    BlipType *next;     // +0x14
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition); // 0x28740
extern const char g_blipAssertBtype[];            // 0x1db2c0 ("btype")
extern const char retail_source_path_001db2c8[];  // 0x1db2c8 ("D:\\Dev\\Projects\\DarkReign\\blip.c")
extern const char g_blipAssertFormCircle[];       // 0x1db2ec ("btype->form == BF_CIRCLE")
extern const char retail_source_path_001db308[];  // 0x1db308 ("D:\\Dev\\Projects\\DarkReign\\blip.c")

void __fastcall setBlipRGB(BlipType *btype, int red, int green, int blue) {
    if (!btype) {
        DR_ASSERT_FILE_AT(
            196,
            retail_source_path_001db2c8,
            "D:\\Dev\\Projects\\DarkReign\\blip.c",
            g_blipAssertBtype,
            "btype");
    }
    if (btype->form != BF_CIRCLE) {
        DR_ASSERT_FILE_AT(
            197,
            retail_source_path_001db308,
            "D:\\Dev\\Projects\\DarkReign\\blip.c",
            g_blipAssertFormCircle,
            "btype->form == BF_CIRCLE");
    }

    if (red >= 31) {
        red = 31;
    }
    if (red <= 0) {
        red = 0;
    }
    if (green >= 31) {
        green = 31;
    }
    if (green <= 0) {
        green = 0;
    }
    if (blue >= 31) {
        blue = 31;
    }
    if (blue <= 0) {
        blue = 0;
    }

    btype->color = (((red << 5) + green) << 5) + blue;
}
}
