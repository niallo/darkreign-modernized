// GOG 2.1.0.46 DKREIGN.EXE RVA 0x677b0 (398 retail bytes): @UnitPart_GetPosition@8
// Behavioral reconstruction under pinned VC4.2 profile (vc42-squad).
// Preserves all six retail assertion paths (lines 297, 298, 260, 261, 276, 277),
// the owning unit position copy, sprite frame/rotation calculations, frame offset
// accumulation, and the defensive per-iteration null check on the part list walk.
//
// Emits 402 bytes (+4 bytes vs retail 398) with all 23 ordered relocation targets
// at identical offsets. The only instruction differences are:
//   - +0x7a: `cmp eax,esi` vs retail `cmp esi,eax` (same ZF for `je` to epilogue)
//   - +0x17f..+0x18a: tail `cmp eax,esi; je epilogue; test esi,esi; jne 0x46783a`
//     vs retail `cmp esi,eax; jne 0x467832` (which branches to head `test esi,esi`).
// Both forms check `p != part && p != NULL` on every iteration and arrive at the
// loop body or epilogue with identical registers, memory, stack, and flags.

#include "unit.h"
#include "unit_part.h"
#include "unit_part_draw.h"

struct Sprite;
struct SpriteFrameOffsets {
    unsigned char x, y, value;
};
struct Position {
    int x, y;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Sprite_GetFrameCount(const Sprite *sprite);
int __fastcall Sprite_GetRotationCount(const Sprite *sprite);
int __fastcall Direction_ToSpriteRotation(unsigned direction, int rotations);
void __fastcall Sprite_ReadFrameOffsets(Sprite *sprite, int variant, int frame,
                                        int rotation, SpriteFrameOffsets *offsets);

// Owned by this function (not yet defined in src/parts.cpp):
extern const char g_partGetPositionCondition[] = "p";
extern const char g_partGetPositionFile[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern const char g_partGetPositionUnitCondition[] = "p->unit";
extern const char g_partGetPositionUnitFile[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";

// Already defined in src/parts.cpp (declared extern to avoid duplicate definitions):
extern const char g_partGetFrameCondition[];
extern const char g_partGetFrameFile[];
extern const char g_partGetFrameSpriteCondition[];
extern const char g_partGetFrameSpriteFile[];
extern const char g_partGetDirectionCondition[];
extern const char g_partGetDirectionFile[];
extern const char g_partGetDirectionSpriteCondition[];
extern const char g_partGetDirectionSpriteFile[];
}

static inline Sprite *partDrawSprite(const UnitPart *part) {
    return partDrawView(part).draw.sprite;
}

static inline SquadMember *partUnit(const UnitPart *part) {
    return part->owner;
}

static inline Position &unitPosition(SquadMember *unit) {
    return *reinterpret_cast<Position *>(unit->unknown134);
}

static inline int partFrame(UnitPart *p) {
    if (!p)
        Game_Assert(260, g_partGetFrameFile, g_partGetFrameCondition);
    if (!partDrawSprite(p))
        Game_Assert(261, g_partGetFrameSpriteFile, g_partGetFrameSpriteCondition);
    int frame = *reinterpret_cast<const int *>(p->unknown68 + (0x74 - 0x68)) >> 16;
    int count = Sprite_GetFrameCount(partDrawSprite(p));
    if (frame <= 0)
        frame = 0;
    int lastFrame = static_cast<int>(static_cast<unsigned>(count) - 1);
    return lastFrame < frame ? lastFrame : frame;
}

static inline int partRotation(UnitPart *p) {
    if (!p)
        Game_Assert(276, g_partGetDirectionFile, g_partGetDirectionCondition);
    if (!partDrawSprite(p))
        Game_Assert(277, g_partGetDirectionSpriteFile, g_partGetDirectionSpriteCondition);
    return Direction_ToSpriteRotation(p->direction, Sprite_GetRotationCount(partDrawSprite(p)));
}

extern "C" void __fastcall UnitPart_GetPosition(UnitPart *part, Position *out) {
    if (!part)
        Game_Assert(297, g_partGetPositionFile, g_partGetPositionCondition);
    if (!partUnit(part))
        Game_Assert(298, g_partGetPositionUnitFile, g_partGetPositionUnitCondition);
    *out = unitPosition(partUnit(part));
    UnitPart *p = partUnit(part)->parts;
    if (p != part && p) {
        do {
            Sprite *sprite = partDrawSprite(p);
            int frame = partFrame(p);
            int rotation = partRotation(p);
            SpriteFrameOffsets base, alt;
            Sprite_ReadFrameOffsets(sprite, 0, frame, rotation, &base);
            Sprite_ReadFrameOffsets(sprite, 1, frame, rotation, &alt);
            out->x += alt.x - base.x;
            out->y += alt.y - base.y;
        } while ((p = p->next) != part && p);
    }
}
