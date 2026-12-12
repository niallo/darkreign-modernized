// GOG 2.1.0.46 decoded RVA [0x19480,0x194a9).
// Provisional name; assertion text identifies masknr, not an original API name.
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern char tile_mask_condition_001c9e4c[];
extern char tile_mask_path_001c9e78[];
extern void *g_maskPixmaps[4];

void *__fastcall provisional_Tile_019480(int masknr) {
    if (!(masknr >= 0 && masknr < 4))
        Game_Assert(665, tile_mask_path_001c9e78, tile_mask_condition_001c9e4c);
    return g_maskPixmaps[masknr];
}
}

// Reconstructed translation unit for the Tile.c routine at RVA 0x18450.
//
// Evidence: RVA 0x18450 is entered with the receiver in ECX (the /Gr default
// calling convention for a one-pointer function), asserts that pointer is
// nonnull through Game_Assert(line 120, Tile.c, "pclass") and stores it in the
// shared pack-class slot read by the Tile.c pack loader at 0x18bce.  The
// function name, the pointee type spelling and the constness of the parameter
// remain provisional.

#include "packman.h"

extern "C" {
extern const PackClass *g_tilePackClass;

// Named copies of the two string literals at RVA 0x1c9b44 and 0x1c9b4c.
// Their symbols are proposals only: the admitted binding table does not name
// these two operands yet.
extern const char g_tilePackClassCondition[];
extern const char g_tilePackClassFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);

void __fastcall provisional_Tile_c_018450(const PackClass *pclass) {
    if (!pclass) {
        Game_Assert(120, g_tilePackClassFile, g_tilePackClassCondition);
    }
    g_tilePackClass = pclass;
}

extern const char g_tilePackClassCondition[] = "pclass";
extern const char g_tilePackClassFile[] = "D:\\Dev\\Projects\\DarkReign\\Tile.c";
}
