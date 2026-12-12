// GOG 2.1.0.46 DKREIGN.EXE decoded [0x73940, 0x739e0) (160 bytes).
// Unitinit.c routine @Unit_GetShadowFrameAndRotation@16 (queue symbol provisional_sub_73940).
// Validates unit, unit->basepart, and shadowsprite, computes the clamped shadow
// animation frame from basepart's current sprite frame and shadowsprite's frame
// count, and maps basepart->direction to shadowsprite's rotation index.
#include "retail_strings.h"
#include "unit.h"
#include "unit_part.h"

struct Sprite;

namespace {

struct UnitShadowBaseStorage {
    unsigned char head[0x218];
    UnitPart *basePart; // +0x218
};

static inline UnitShadowBaseStorage *unitShadowBaseStorage(SquadMember *unit) {
    return reinterpret_cast<UnitShadowBaseStorage *>(unit);
}

} // namespace

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Sprite_GetFrameCount(Sprite *sprite);
int __fastcall Sprite_GetRotationCount(Sprite *sprite);
int __fastcall UnitPart_GetSpriteFrame(UnitPart *part);
int __fastcall Direction_ToSpriteRotation(unsigned direction, int rotationCount);

// Externally bound Unitinit.c assert/file strings (RVAs 0x1e77d0..0x1e7840).
extern const char g_shadowFrameUnitCondition[];     // RVA 0x1e77d0: "u"
extern const char g_shadowFrameUnitFile[];          // RVA 0x1e77d4: "D:\\Dev\\Projects\\DarkReign\\Unitinit.c"
extern const char g_shadowFrameBasePartCondition[]; // RVA 0x1e77fc: "u->basepart"
extern const char g_shadowFrameBasePartFile[];      // RVA 0x1e7808: "D:\\Dev\\Projects\\DarkReign\\Unitinit.c"
extern const char g_shadowFrameSpriteCondition[];   // RVA 0x1e7830: "shadowsprite"
extern const char g_shadowFrameSpriteFile[];        // RVA 0x1e7840: "D:\\Dev\\Projects\\DarkReign\\Unitinit.c"
}

extern "C" void __fastcall Unit_GetShadowFrameAndRotation(
    SquadMember *unit,
    Sprite *shadowSprite,
    int *outFrame,
    int *outRotation) {
    if (!unit)
        DR_ASSERT_AT(1188, g_shadowFrameUnitFile, g_shadowFrameUnitCondition, "u");
    if (!unitShadowBaseStorage(unit)->basePart)
        DR_ASSERT_AT(1189, g_shadowFrameBasePartFile, g_shadowFrameBasePartCondition, "u->basepart");
    if (!shadowSprite)
        DR_ASSERT_AT(1190, g_shadowFrameSpriteFile, g_shadowFrameSpriteCondition, "shadowsprite");

    int frameCount = Sprite_GetFrameCount(shadowSprite);
    *outFrame = UnitPart_GetSpriteFrame(unitShadowBaseStorage(unit)->basePart);
    *outFrame = (frameCount - 1 < *outFrame) ? (frameCount - 1) : *outFrame;

    int rotationCount = Sprite_GetRotationCount(shadowSprite);
    *outRotation = Direction_ToSpriteRotation(
        unitShadowBaseStorage(unit)->basePart->direction,
        rotationCount);
}
