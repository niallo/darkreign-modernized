// GOG 2.1.0.46 DKREIGN.EXE RVA [0x55bf0, 0x55c34) (68 bytes).
// Retail source unit: D:\Dev\Projects\DarkReign\blip.c.
// Existing binding: @setBlipLife@8.
//
// Asserts btype != NULL (line 210) and btype->form == BF_CIRCLE (line 211),
// clamps life to >= 0, and stores it into btype->life (+0x08).

#include "retail_strings.h"

enum BlipForm {
    BF_CIRCLE = 0
};

struct BlipType {
    int form;        // +0x00
    int color;       // +0x04
    int life;        // +0x08
    int speed;       // +0x0c
    int repeats;     // +0x10
    BlipType *next;  // +0x14
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
extern const char g_blipLifeAssertBtype[];       // RVA 0x1db32c ("btype")
extern const char retail_source_path_001db334[]; // RVA 0x1db334 ("D:\\Dev\\Projects\\DarkReign\\blip.c")
extern const char g_blipLifeAssertFormCircle[];  // RVA 0x1db358 ("btype->form == BF_CIRCLE")
extern const char retail_source_path_001db374[]; // RVA 0x1db374 ("D:\\Dev\\Projects\\DarkReign\\blip.c")

void __fastcall setBlipLife(BlipType *btype, int life)
{
    if (!btype) {
        DR_ASSERT_FILE_AT(
            210,
            retail_source_path_001db334,
            "D:\\Dev\\Projects\\DarkReign\\blip.c",
            g_blipLifeAssertBtype,
            "btype");
    }
    if (btype->form != BF_CIRCLE) {
        DR_ASSERT_FILE_AT(
            211,
            retail_source_path_001db374,
            "D:\\Dev\\Projects\\DarkReign\\blip.c",
            g_blipLifeAssertFormCircle,
            "btype->form == BF_CIRCLE");
    }

    if (life <= 0) {
        life = 0;
    }

    btype->life = life;
}
}
