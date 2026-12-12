// LP64 override for src/recovery_68e10.cpp (Part_RestartDefaultAnim, RVA 0x68e10).
// Uses canonical LP64 UnitPartDrawView (unit_part_draw.h) so draw.frame (+128)
// and draw.animation (+132) are read instead of i386/misaligned +124/+128.

#include "retail_strings.h"
#include "unit_part.h"
#include "unit_part_draw.h"

extern "C" {
extern char drawCondition1727[];
extern char drawFile1727[];
extern char drawCondition1728[];
extern char drawFile1728[];

void __fastcall Game_Assert(int line, const char *file, const char *cond);
void __fastcall Anim_Start(UnitPart *part, int animId, int rate, int loopFlag);
void __fastcall Part_RestartDefaultAnim(UnitPart *p);
}

void __fastcall Part_RestartDefaultAnim(UnitPart *p) {
    if (!p) {
        DR_ASSERT_FILE_AT(
            1727,
            drawFile1727,
            "D:\\Dev\\Projects\\DarkReign\\Parts.c",
            drawCondition1727,
            "p");
    }
    if (!p->type) {
        DR_ASSERT_FILE_AT(
            1728,
            drawFile1728,
            "D:\\Dev\\Projects\\DarkReign\\Parts.c",
            drawCondition1728,
            "p->type");
    }
    const PartDrawInfo &draw = partDrawView(p).draw;
    if (draw.animation == -1) {
        Anim_Start(p, draw.frame, 0x10000, 0);
    } else {
        Anim_Start(p, draw.animation, 0x10000, 1);
    }
}
