#include "retail_strings.h"
#include "sortdisp.h"
#include "sprite.h"
#include "unit_part.h"
#include "unit_part_draw.h"

// Reconstruction of Anim_Start (Parts.c lines 1683-1685, inlining
// UnitPart_GetSpriteFrameInline from Parts.c lines 260-261) at RVA 0x68cf0
// (269 bytes, [0x68cf0, 0x68dfd)).
// Legacy bindings at this RVA: @callee_68cf0@16, @provisional_sub_68cf0@16,
// @startAnimation@16.

namespace {

struct SpriteSectionInfo {
    int startFrame;
    int endFrame;
    int rate;
    int variants;
};

static inline Sprite *&partDrawSprite(UnitPart *p) {
    return partDrawView(p).draw.sprite;
}

static inline int &animationMode(UnitPart *p) {
    return *reinterpret_cast<int *>(p->unknown68 + (0x6c - 0x68));
}

static inline int &animationSection(UnitPart *p) {
    return *reinterpret_cast<int *>(p->unknown68 + (0x70 - 0x68));
}

static inline int &animationFrame(UnitPart *p) {
    return *reinterpret_cast<int *>(p->unknown68 + (0x74 - 0x68));
}

static inline int &animationStep(UnitPart *p) {
    return *reinterpret_cast<int *>(p->unknown68 + (0x78 - 0x68));
}

} // namespace

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Sprite_GetFrameCount(const Sprite *sprite);
void __fastcall Sprite_ReadSectionInfo(Sprite *sprite, int section, SpriteSectionInfo *info);

extern const char g_animStartPartCondition[];
extern const char retail_source_path_001e4b5c[];
extern const char g_animStartTypeCondition[];
extern const char retail_source_path_001e4b88[];
extern const char g_animStartDisplayCondition[];
extern const char retail_source_path_001e4bb8[];
extern const char g_partGetFrameCondition[];
extern const char g_partGetFrameFile[];
extern const char g_partGetFrameSpriteCondition[];
extern const char g_partGetFrameSpriteFile[];
}

static inline int __fastcall UnitPart_GetSpriteFrameInline(UnitPart *part) {
    if (!part)
        DR_ASSERT_FILE_AT(
            260,
            g_partGetFrameFile,
            "D:\\Dev\\Projects\\DarkReign\\Parts.c",
            g_partGetFrameCondition,
            "p");
    if (!partDrawSprite(part))
        DR_ASSERT_FILE_AT(
            261,
            g_partGetFrameSpriteFile,
            "D:\\Dev\\Projects\\DarkReign\\Parts.c",
            g_partGetFrameSpriteCondition,
            "p->dinfo.sprite");
    int frame = animationFrame(part) >> 16;
    int count = Sprite_GetFrameCount(partDrawSprite(part));
    if (frame <= 0)
        frame = 0;
    int lastFrame = static_cast<int>(static_cast<unsigned>(count) - 1);
    return lastFrame < frame ? lastFrame : frame;
}

extern "C" void __fastcall Anim_Start(UnitPart *p, int section, int speed, int mode) {
    if (!p)
        DR_ASSERT_FILE_AT(
            1683,
            retail_source_path_001e4b5c,
            "D:\\Dev\\Projects\\DarkReign\\Parts.c",
            g_animStartPartCondition,
            "p");
    if (!p->type)
        DR_ASSERT_FILE_AT(
            1684,
            retail_source_path_001e4b88,
            "D:\\Dev\\Projects\\DarkReign\\Parts.c",
            g_animStartTypeCondition,
            "p->type");
    if (!p->display)
        DR_ASSERT_FILE_AT(
            1685,
            retail_source_path_001e4bb8,
            "D:\\Dev\\Projects\\DarkReign\\Parts.c",
            g_animStartDisplayCondition,
            "p->display");

    SpriteSectionInfo info;
    Sprite_ReadSectionInfo(partDrawSprite(p), section, &info);

    switch (mode) {
    case 0:
        animationFrame(p) = info.startFrame << 16;
        break;
    case 1:
        if (animationSection(p) != section)
            animationFrame(p) = info.startFrame << 16;
        break;
    case 2:
        animationFrame(p) = info.startFrame << 16;
        break;
    case 3:
        animationFrame(p) = info.endFrame << 16;
        break;
    }

    int step = (speed >> 8) * (info.rate >> 8);
    animationSection(p) = section;
    animationMode(p) = mode;
    animationStep(p) = step;
    SortDisplay_SetFrame(p->display, UnitPart_GetSpriteFrameInline(p));
}
