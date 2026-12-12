#include "retail_strings.h"

struct AibuildTask {
    unsigned char pad00[0x27c];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_636_0[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_636_1[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_636_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_636_3[8];
#endif
    unsigned int flags;
};

extern "C" {
extern char aibuildBtCondition_001d82c4[];
extern char retail_source_path_001d82c8[];

void __fastcall Game_Assert(int line, const char *file, const char *cond);
int __fastcall provisional_sub_4c6c0(AibuildTask *bt, int cell, int extra);
int __fastcall Aibuild_CheckAdjacentPlacement(AibuildTask *bt, int cell, int extra);
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x4cd10, 0x4cd5a), size 74 B.
// Queue symbol: provisional_sub_4cd10. Source: D:\Dev\Projects\DarkReign\Aibuild.c.
extern "C" int __fastcall Aibuild_CheckPlacement(AibuildTask *bt, int cell, int extra) {
    if (!bt) {
        DR_ASSERT_AT(3087, retail_source_path_001d82c8, aibuildBtCondition_001d82c4, "bt");
    }

    if ((bt->flags & 0x100) != 0) {
        return Aibuild_CheckAdjacentPlacement(bt, cell, extra);
    }

    return provisional_sub_4c6c0(bt, cell, extra);
}
