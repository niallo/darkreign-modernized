// GOG 2.1.0.46 DKREIGN.EXE decoded [0x736d0, 0x7393b) (619 bytes).
// Unitinit.c routine @Unit_UpdateShadowDisplay@4 (queue symbol @provisional_sub_736d0@4).
// Updates a unit's shadow SortDisplayElement frame, rotation, and screen position,
// interpolating shadow offset from terrain height when the unit is airborne (movemode == 0).
#include "map_element.h"
#include "retail_strings.h"
#include "sortdisp.h"
#include "sprite.h"
#include "unit.h"
#include "unit_part.h"

namespace {

struct UnitMoveProgressStorage {
    unsigned char unknown1c8[0x1d0 - 0x1c8];
    int prevTileX;                                    // +0x1d0
    int prevTileY;                                    // +0x1d4
    unsigned char unknown1d8[2];                      // +0x1d8..+0x1d9
    unsigned char moveProgress;                       // +0x1da
};

struct UnitShadowLayout {
    SquadMember base;
    unsigned char unknown21c[784 - sizeof(SquadMember)];
    SortDisplayElement *shadowDisplay;                // arm64: 784
};

struct ScreenPoint {
    int x;
    int y;
};

static inline int unitPrevTileX(SquadMember *unit) {
    return reinterpret_cast<UnitMoveProgressStorage *>(unit->unknown1c8)->prevTileX;
}

static inline int unitPrevTileY(SquadMember *unit) {
    return reinterpret_cast<UnitMoveProgressStorage *>(unit->unknown1c8)->prevTileY;
}

static inline unsigned char unitMoveProgress(SquadMember *unit) {
    return reinterpret_cast<UnitMoveProgressStorage *>(unit->unknown1c8)->moveProgress;
}

static inline SortDisplayElement *unitShadowDisplay(SquadMember *unit) {
    return reinterpret_cast<UnitShadowLayout *>(unit)->shadowDisplay;
}

} // namespace

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Unit_FogTerrainModifier(SquadMember *unit);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
Sprite *__fastcall SortDisplay_GetSprite(SortDisplayElement *element);
int __fastcall Sprite_GetFrameCount(const Sprite *sprite);
int __fastcall UnitPart_GetSpriteFrame(UnitPart *part);
int __fastcall Sprite_GetRotationCount(const Sprite *sprite);
int __fastcall Direction_ToSpriteRotation(unsigned direction, int rotationCount);
void __fastcall UnitPart_GetPosition(UnitPart *part, ScreenPoint *out);
void __fastcall SortDisplay_SetPosition(SortDisplayElement *element, int x, int y);

extern int g_mapWidth;
extern int g_mapHeight;

// Externally bound Unitinit.c assert/file strings (RVAs 0x1e75e8..0x1e7840).
extern const char g_shadowUpdateUnitCondition[];
extern const char g_shadowUpdateUnitFile[];
extern const char g_shadowUpdateBasePartCondition[];
extern const char g_shadowUpdateBasePartFile[];
extern const char g_shadowUpdateBaseDisplayCondition[];
extern const char g_shadowUpdateBaseDisplayFile[];
extern const char g_shadowUpdateTileXMinCondition[];
extern const char g_shadowUpdateTileXMinFile[];
extern const char g_shadowUpdateTileYMinCondition[];
extern const char g_shadowUpdateTileYMinFile[];
extern const char g_shadowUpdateTileXMaxCondition[];
extern const char g_shadowUpdateTileXMaxFile[];
extern const char g_shadowUpdateTileYMaxCondition[];
extern const char g_shadowUpdateTileYMaxFile[];
extern const char g_shadowUpdateDestTileFile[];
extern const char g_shadowUpdatePrevTileFile[];
extern const char g_shadowFrameUnitCondition[];
extern const char g_shadowFrameUnitFile[];
extern const char g_shadowFrameBasePartCondition[];
extern const char g_shadowFrameBasePartFile[];
extern const char g_shadowFrameSpriteCondition[];
extern const char g_shadowFrameSpriteFile[];
}

static inline void computeShadowFrameAndRotation(SquadMember *unit, Sprite *shadowSprite,
                                                 int &outFrame, int &outRotation) {
    if (!reinterpret_cast<unsigned long>(unit))
        DR_ASSERT_AT(1188, g_shadowFrameUnitFile, g_shadowFrameUnitCondition, "u");
    if (!unit->parts)
        DR_ASSERT_AT(1189, g_shadowFrameBasePartFile, g_shadowFrameBasePartCondition, "u->basepart");
    if (!shadowSprite)
        DR_ASSERT_AT(1190, g_shadowFrameSpriteFile, g_shadowFrameSpriteCondition, "shadowsprite");

    int frameCount = Sprite_GetFrameCount(shadowSprite);
    int partFrame = UnitPart_GetSpriteFrame(unit->parts);
    outFrame = (frameCount - 1 < partFrame) ? (frameCount - 1) : partFrame;

    int rotationCount = Sprite_GetRotationCount(shadowSprite);
    outRotation = Direction_ToSpriteRotation(unit->parts->direction, rotationCount);
}

extern "C" void __fastcall Unit_UpdateShadowDisplay(SquadMember *unit) {
    if (!unit)
        DR_ASSERT_AT(1126, g_shadowUpdateUnitFile, g_shadowUpdateUnitCondition, "u");
    if (!unitShadowDisplay(unit))
        return;

    if (!unit->parts)
        DR_ASSERT_AT(1134, g_shadowUpdateBasePartFile, g_shadowUpdateBasePartCondition, "u->basepart");
    if (!unit->parts->display)
        DR_ASSERT_AT(1135, g_shadowUpdateBaseDisplayFile, g_shadowUpdateBaseDisplayCondition,
                     "u->basepart->display");
    if (unit->x <= 0)
        DR_ASSERT_AT(1136, g_shadowUpdateTileXMinFile, g_shadowUpdateTileXMinCondition,
                     "u->tilepos.x > 0");
    if (unit->y <= 0)
        DR_ASSERT_AT(1137, g_shadowUpdateTileYMinFile, g_shadowUpdateTileYMinCondition,
                     "u->tilepos.y > 0");
    if (unit->x >= g_mapWidth)
        DR_ASSERT_AT(1138, g_shadowUpdateTileXMaxFile, g_shadowUpdateTileXMaxCondition,
                     "u->tilepos.x < mapsizex");
    if (unit->y >= g_mapHeight)
        DR_ASSERT_AT(1139, g_shadowUpdateTileYMaxFile, g_shadowUpdateTileYMaxCondition,
                     "u->tilepos.y < mapsizey");

    int shadowOffset;
    if (unit->field08 == 0) {
        int altitude = Unit_FogTerrainModifier(unit);
        int destHeight = Line_MapElementAt(
                             unit->x, unit->y,
                             DR_STR(g_shadowUpdateDestTileFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c"),
                             1144)
                             ->words[6] &
                         0x1f;
        int prevHeight = Line_MapElementAt(
                             unitPrevTileX(unit), unitPrevTileY(unit),
                             DR_STR(g_shadowUpdatePrevTileFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c"),
                             1151)
                             ->words[6] &
                         0x1f;
        unsigned char progress = unitMoveProgress(unit);
        if (progress >= 99)
            progress = 99;
        int delta = prevHeight - destHeight;
        shadowOffset =
            ((static_cast<int>(progress) * delta) * 2) / 100 +
            (altitude - prevHeight) * 2 + 2;
    } else {
        shadowOffset = 2;
    }

    Sprite *shadowSprite = SortDisplay_GetSprite(unitShadowDisplay(unit));
    int frame;
    int rotation;
    computeShadowFrameAndRotation(unit, shadowSprite, frame, rotation);

    ScreenPoint pos;
    UnitPart_GetPosition(unit->parts, &pos);
    pos.x += shadowOffset;
    pos.y += shadowOffset / 2;

    SortDisplay_SetFrame(unitShadowDisplay(unit), frame);
    SortDisplay_SetDirection(unitShadowDisplay(unit), rotation);
    SortDisplay_SetPosition(unitShadowDisplay(unit), pos.x, pos.y);
}
