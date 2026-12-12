// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x67e40, 0x67ff5).
// Standalone UnitPart_ApplyTypeDrawInfo TU preserving src/unit_part*.cpp anchors.
#include "unit_part.h"
#include "unit_part_draw.h"
#include "firing_part.h"
#include "explosion.h"
#include "sortdisp.h"
#include "anim.h"
#include "retail_strings.h"

struct PartDrawView {
    unsigned char pad00[0x50];
    PartDrawInfo draw;      // +0x50 (part->unknown30 + 0x20)
    int useWeaponAnimation; // +0x60
};

extern "C" {
extern const char g_partsAssertCondP[];
extern const char g_partsAssertFile[];
extern const char g_partsAssertCondType[];
extern const char g_partGetFrameCondition[], g_partGetFrameFile[];
extern const char g_partGetFrameSpriteCondition[], g_partGetFrameSpriteFile[];
extern const char g_partGetDirectionCondition[], g_partGetDirectionFile[];
extern const char g_partGetDirectionSpriteCondition[], g_partGetDirectionSpriteFile[];
extern const char g_partGetSpriteCondition[], g_partGetSpriteFile[];

void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall UnitPart_GetPosition(UnitPart *part, ExplosionPosition *out);
void __fastcall Anim_Start(FiringPart *part, int id, int speed, int isAnim);
void __fastcall SortDisplay_SetPosition(SortDisplayElement *display, int x, int y);
void __fastcall SortDisplay_SetSprite(SortDisplayElement *display, Sprite *sprite);
int __fastcall Sprite_GetFrameCount(const Sprite *sprite);
int __fastcall Sprite_GetRotationCount(const Sprite *sprite);
int __fastcall Direction_ToSpriteRotation(unsigned direction, int rotations);
}

static inline PartDrawView &partDrawView(UnitPart *part) {
    return *reinterpret_cast<PartDrawView *>(part);
}

static inline Sprite *partDrawSprite(UnitPart *part) {
    return partDrawView(part).draw.sprite;
}

static inline int __fastcall UnitPart_GetSpriteFrameInline(UnitPart *part) {
    if (!part)
        Game_Assert(260, g_partGetFrameFile, g_partGetFrameCondition);
    if (!partDrawSprite(part))
        Game_Assert(261, g_partGetFrameSpriteFile, g_partGetFrameSpriteCondition);
    int frame = *reinterpret_cast<const int *>(part->unknown68 + (0x74 - 0x68)) >> 16;
    int count = Sprite_GetFrameCount(partDrawSprite(part));
    if (frame <= 0)
        frame = 0;
    int lastFrame = static_cast<int>(static_cast<unsigned>(count) - 1);
    return lastFrame < frame ? lastFrame : frame;
}

static inline int __fastcall UnitPart_GetSpriteDirectionInline(UnitPart *part) {
    if (!part)
        Game_Assert(276, g_partGetDirectionFile, g_partGetDirectionCondition);
    if (!partDrawSprite(part))
        Game_Assert(277, g_partGetDirectionSpriteFile, g_partGetDirectionSpriteCondition);
    return Direction_ToSpriteRotation(part->direction, Sprite_GetRotationCount(partDrawSprite(part)));
}

static inline Sprite *__fastcall UnitPart_GetSpriteInline(UnitPart *part) {
    if (!part)
        Game_Assert(329, g_partGetSpriteFile, g_partGetSpriteCondition);
    return partDrawSprite(part);
}

extern "C" void __fastcall UnitPart_ApplyTypeDrawInfo(UnitPart *part) {
    if (!part)
        Game_Assert(450, DR_STR(g_partsAssertFile, "D:\\Dev\\Projects\\DarkReign\\Parts.c"),
                    DR_STR(g_partsAssertCondP, "p"));
    const PartDrawInfo *info = reinterpret_cast<const PartDrawInfo *>(
        reinterpret_cast<const char *>(part->type) + 0x10);
    PartDrawInfo &draw = partDrawView(part).draw;
    draw.sprite = info->sprite;
    draw.frame = info->frame;
    draw.animation = info->animation;
    int extra = info->extra;
    partDrawView(part).useWeaponAnimation = 0;
    draw.extra = extra;
    if (!part->type)
        Game_Assert(1728, DR_STR(g_partsAssertFile, "D:\\Dev\\Projects\\DarkReign\\Parts.c"),
                    DR_STR(g_partsAssertCondType, "p->type"));
    if (draw.animation == -1)
        Anim_Start(reinterpret_cast<FiringPart *>(part), draw.frame, 65536, 0);
    else
        Anim_Start(reinterpret_cast<FiringPart *>(part), draw.animation, 65536, 1);
    ExplosionPosition pos;
    UnitPart_GetPosition(part, &pos);
    SortDisplay_SetPosition(part->display, pos.x, pos.y);
    SortDisplay_SetFrame(part->display, UnitPart_GetSpriteFrameInline(part));
    SortDisplay_SetDirection(part->display, UnitPart_GetSpriteDirectionInline(part));
    SortDisplay_SetSprite(part->display, UnitPart_GetSpriteInline(part));
    partDrawView(part).useWeaponAnimation = 1;
}
