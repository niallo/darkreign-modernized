#include "dr_types.h"
// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA [0x75f00, 0x7603f) (319 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (lines 533, 534, 557, plus inlined
// Ovl_SetFrame at line 286 and Ovl_ApplyFrame at lines 462, 463).
// Queue symbol: @Ovl_SetAnimation@12.

#include "overlay.h"
#include "retail_strings.h"
#include "sprite.h"

struct SpriteSectionInfo {
    int startFrame;
    int frameCount;
    int step;
    int variants;
};

extern "C" {
extern const char *g_errorFile;
extern int g_errorLine;

extern const char ovl_condition_286[];
extern const char ovl_file_286[];
extern const char ovl_condition_462[];
extern const char ovl_file_462[];
extern const char ovl_condition_463[];
extern const char ovl_file_463[];
extern const char ovl_condition_533[];
extern const char retail_source_path_001e8324[];
extern const char ovl_condition_534[];
extern const char retail_source_path_001e8354[];
extern const char retail_source_path_001e8374[];
extern const char ovl_error_typed_animation[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __cdecl Game_Error(int level, const char *format, ...);
void __fastcall Sprite_ReadSectionInfo(Sprite *sprite, int index, SpriteSectionInfo *info);
}

static inline void Ovl_ApplyFrame(Overlay *ovl, int frame) {
    if (!ovl) {
        DR_ASSERT_AT(462, ovl_file_462, ovl_condition_462, "ovl");
    }
    if (!ovl->display) {
        DR_ASSERT_AT(463, ovl_file_463, ovl_condition_463, "ovl->display");
    }
    if (!ovl->markedForRemoval && !ovl->hiddenByFog) {
        SortDisplay_SetFrame(ovl->display, (unsigned)frame);
    }
}

static inline void Ovl_SetFrame(Overlay *ovl, int frame) {
    if (!ovl) {
        DR_ASSERT_AT(286, ovl_file_286, ovl_condition_286, "ovl");
    }
    ovl->frame = frame;
    if (ovl->typeIndex == -1) {
        Ovl_ApplyFrame(ovl, frame);
    }
}

extern "C" void __fastcall Ovl_SetAnimation(Overlay *ovl, int sectionIndex, int speed) {
    if (!ovl) {
        DR_ASSERT_AT(533, retail_source_path_001e8324, ovl_condition_533, "ovl");
    }
    if (!ovl->display) {
        DR_ASSERT_AT(534, retail_source_path_001e8354, ovl_condition_534, "ovl->display");
    }
    if (ovl->typeIndex == -1) {
        ovl->primaryAnim.type = (AnimType *)(dr_iptr)speed;
        if ((dr_iptr)ovl->primaryAnim.span != sectionIndex) {
            SpriteSectionInfo info;
            Sprite_ReadSectionInfo(ovl->display->sprite, sectionIndex, &info);
            ovl->primaryAnim.span = (AnimSpan *)(dr_iptr)sectionIndex;
            ovl->primaryAnim.step = info.step;
            ovl->primaryAnim.frame = info.startFrame << 16;
            Ovl_SetFrame(ovl, ovl->primaryAnim.frame >> 16);
        }
    } else {
        g_errorFile = DR_STR(retail_source_path_001e8374, "D:\\Dev\\Projects\\DarkReign\\Ovl.c");
        g_errorLine = 557;
        Game_Error(4, DR_STR(ovl_error_typed_animation, "Animation on typed overlay : [%s]"),
                   (const char *)&g_overlayTypes[ovl->typeIndex]);
    }
}
