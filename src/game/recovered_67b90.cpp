#include "unit.h"
#include "unit_part.h"
#include "unit_part_draw.h"
#include "game_report.h"
#include "sortdisp.h"
#include "sprite.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_partLayerUnitCondition[];
extern const char g_partLayerUnitFile[];
}

extern "C" void __fastcall Unit_SetPartRenderLayer(SquadMember *unit, int layer);

extern "C" {
extern unsigned char g_suppressDisplayState;
extern const char g_partStateCondition[];
extern const char g_partStateFile[];
extern const char g_partStateDisplayCondition[];
extern const char g_partStateDisplayFile[];
extern const char g_partPaletteCondition[];
extern const char g_partPaletteFile[];
extern const char g_partPaletteDisplayCondition[];
extern const char g_partPaletteDisplayFile[];
}

extern "C" void __fastcall UnitPart_SetDisplayState(UnitPart *part, unsigned state);

extern "C" void __fastcall UnitPart_SetPalette(UnitPart *part, unsigned palette);

extern "C" {
extern const char g_partResetCondition[];
extern const char g_partResetAssertFile[];
extern const char g_partResetReportFile[];
extern const char g_partResetUnhandledCase[];
}

extern "C" void __fastcall UnitPart_ResetMotion(UnitPart *part);

extern "C" {
extern const char g_partGetDirectionCondition[];
extern const char g_partGetDirectionFile[];
extern const char g_partGetDirectionSpriteCondition[];
extern const char g_partGetDirectionSpriteFile[];
int __fastcall Sprite_GetRotationCount(const Sprite *sprite);
int __fastcall Direction_ToSpriteRotation(unsigned direction, int rotations);
}

static inline Sprite *partDrawSprite(const UnitPart *part) {
    // The draw-info record starts at PART +0x50, with its sprite pointer first.
    return *reinterpret_cast<Sprite *const *>(part->unknown30 + 0x20);
}

static inline int __fastcall UnitPart_GetSpriteDirectionInline(UnitPart *part) {
    if (!part)
        Game_Assert(276, g_partGetDirectionFile, g_partGetDirectionCondition);
    if (!partDrawSprite(part))
        Game_Assert(277, g_partGetDirectionSpriteFile, g_partGetDirectionSpriteCondition);
    return Direction_ToSpriteRotation(part->direction, Sprite_GetRotationCount(partDrawSprite(part)));
}
extern "C" int __fastcall UnitPart_GetSpriteDirection(UnitPart *part);

extern "C" {
extern const char g_partGetSpriteCondition[];
extern const char g_partGetSpriteFile[];
}

static inline Sprite *__fastcall UnitPart_GetSpriteInline(UnitPart *part) {
    if (!part)
        Game_Assert(329, g_partGetSpriteFile, g_partGetSpriteCondition);
    return partDrawSprite(part);
}
extern "C" Sprite *__fastcall UnitPart_GetSprite(UnitPart *part);

extern "C" {
extern const char g_partGetFrameCondition[];
extern const char g_partGetFrameFile[];
extern const char g_partGetFrameSpriteCondition[];
extern const char g_partGetFrameSpriteFile[];
int __fastcall Sprite_GetFrameCount(const Sprite *sprite);
}

static inline int __fastcall UnitPart_GetSpriteFrameInline(UnitPart *part) {
    if (!part)
        Game_Assert(260, g_partGetFrameFile, g_partGetFrameCondition);
    if (!partDrawSprite(part))
        Game_Assert(261, g_partGetFrameSpriteFile, g_partGetFrameSpriteCondition);
    // The signed frame at PART +0x74 uses 16.16 fixed point.
    int frame = *reinterpret_cast<const int *>(part->unknown68 + (0x74 - 0x68)) >> 16;
    int count = Sprite_GetFrameCount(partDrawSprite(part));
    if (frame <= 0)
        frame = 0;
    int lastFrame = static_cast<int>(static_cast<unsigned>(count) - 1);
    return lastFrame < frame ? lastFrame : frame;
}
extern "C" int __fastcall UnitPart_GetSpriteFrame(UnitPart *part);

extern "C" void __fastcall SortDisplay_Show(SortDisplayElement *element);

extern "C" void __fastcall UnitPart_Show(UnitPart *part);

extern "C" void __fastcall SortDisplay_Hide(SortDisplayElement *element);

extern "C" void __fastcall UnitPart_Hide(UnitPart *part);

#include "projectile.h"
#include "part_type.h"
#include "building_id.h"

struct FiringState {
    int state;
    ProjectileTarget target;
    int frame, weapon, clearAfterShot;
};
struct ShotTimer { int remaining; unsigned next; };
// Partial view of PART, using the asserted state and observed field accesses.
struct FiringPart {
    PartType *type;
    int id;
    FiringState current, pending;
    unsigned char drawInfo[8];
    int frame, animation;
    unsigned char useWeaponAnimation;
    unsigned char unknown61[7];
    int reset, mode, stopFrame;
    unsigned char unknown74[12];
    unsigned direction;
    int unknown84;
    ShotTimer timers[4];
    unsigned char unknownA8[12];
    SquadMember *unit;
};

extern "C" {
extern unsigned g_gameTick;
void turnPart(FiringPart *, unsigned);
int canFire(WeaponDefinition *, void *);
int provisional_sub_64100(BuildId *);
int buildingRate(Building *);
int checkShot(SquadMember *, WeaponDefinition *, void *, int);
void Anim_Start(FiringPart *, int, int, int);
}

extern "C" const char partsFiringCondition1358[];
extern "C" const char partsFiringFile1358[];
extern "C" const char partsFiringCondition1257[];
extern "C" const char partsFiringFile1257[];
extern "C" const char partsFiringCondition1258[];
extern "C" const char partsFiringFile1258[];
extern "C" const char partsFiringCondition1215[];
extern "C" const char partsFiringFile1215[];
extern "C" const char partsFiringCondition1216[];
extern "C" const char partsFiringFile1216[];
extern "C" const char partsFiringCondition1217[];
extern "C" const char partsFiringFile1217[];
extern "C" const char partsFiringCondition1295[];
extern "C" const char partsFiringFile1295[];
extern "C" const char partsFiringCondition1296[];
extern "C" const char partsFiringFile1296[];
extern "C" const char partsFiringCondition1242[];
extern "C" const char partsFiringFile1242[];
extern "C" const char partsFiringCondition1277[];
extern "C" const char partsFiringFile1277[];
extern "C" const char partsFiringCondition1278[];
extern "C" const char partsFiringFile1278[];
extern "C" const char partsFiringCondition1279[];
extern "C" const char partsFiringFile1279[];

#define CHECK_SITE(line, expression) do { \
    if (!(expression)) Game_Assert(line, partsFiringFile##line, partsFiringCondition##line); \
} while (0)

static inline unsigned aimDirection(FiringPart *p) {
    CHECK_SITE(1215, p);
    CHECK_SITE(1216, p->current.state == 2);
    CHECK_SITE(1217, p->unit);
    AimPoint from = *reinterpret_cast<AimPoint *>(p->unit->unknown134);
    AimPoint to;
    Target_GetPosition(&p->current.target, &to);
    if (to.x == from.x && to.y == from.y)
        return 0;
    AimVector delta;
    delta.x = float(to.x - from.x);
    delta.y = float(to.y - from.y);
    return AimVector_Direction(&delta);
}

static inline void restoreState(FiringPart *p) {
    p->current = p->pending;
    p->pending.state = 0;
    p->reset = 0;
}

static inline int animationDone(FiringPart *p) {
    if (p->mode == 1) return 2;
    if (p->mode && p->frame != p->stopFrame) return 0;
    return 1;
}

static inline int &slotFrame(WeaponSlot &slot) {
    return *reinterpret_cast<int *>(slot.unknown04 + 4);
}

extern "C" void __fastcall UnitPart_UpdateFiring(FiringPart *p);

#include "explosion.h"

// Appended to the recovered Parts.c TU by replay.py.


extern "C" {
void UnitPart_GetPosition(UnitPart *, ExplosionPosition *);
void SortDisplay_SetPosition(SortDisplayElement *, int, int);
void SortDisplay_SetSprite(SortDisplayElement *, Sprite *);
}

#define PART_ASSERT_SITE(line, condition) \
    extern "C" const char drawCondition##line[]; \
    extern "C" const char drawFile##line[]
PART_ASSERT_SITE(439, "p");
PART_ASSERT_SITE(1727, "p");
PART_ASSERT_SITE(1728, "p->type");
PART_ASSERT_SITE(427, "p");

extern "C" void __fastcall UnitPart_SetDrawInfo(UnitPart *part, const PartDrawInfo *info);


struct TurningPart : UnitPart {
    TurningPart *parent;
};

#include <stddef.h>
struct TurningPartType {
    unsigned char unknown00[40];
    WeaponSlot weapons[4];
    int weaponCount;
    int turnStep;  // LP64: 108
    int turnLimit; // LP64: 112
};
#ifdef DR_PORT_LP64
static_assert(offsetof(TurningPartType, turnStep) == 108, "TurningPartType::turnStep LP64");
static_assert(offsetof(TurningPartType, turnLimit) == 112, "TurningPartType::turnLimit LP64");
#endif

extern "C" const char partsDirectionCondition402[];
extern "C" const char partsDirectionFile402[];

static inline int wrapDirection(int direction) {
    return direction & 0xffffff;
}

static inline int clampDirection(int direction, int high, int low) {
    if (!low && !high)
        direction = low;
    else if (direction >= 0x800000 && direction < low)
        direction = low;
    else if (direction < 0x800000 && high < direction)
        direction = high;
    return direction;
}

static inline void updatePartDisplayDirection(UnitPart *part) {
    if (!part)
        Game_Assert(402, partsDirectionFile402, partsDirectionCondition402);
    SortDisplay_SetDirection(part->display, UnitPart_GetSpriteDirectionInline(part));
}

extern "C" void __fastcall applyPartTurn(TurningPart *part, int delta);

// Independently reconstructed bounded entry, GOG 2.1.0.46 decoded
// RVA [0x67b90,0x67c9e). Original function name remains unknown.
// Reuses the retained Parts.c source operations and partial shared types.
extern "C" void __fastcall provisional_sub_67b90(UnitPart *part) {
    if (!part)
        Game_Assert(427, drawFile427, drawCondition427);
    ExplosionPosition pos;
    UnitPart_GetPosition(part, &pos);
    SortDisplay_SetPosition(part->display, pos.x, pos.y);
    SortDisplay_SetFrame(part->display, UnitPart_GetSpriteFrameInline(part));
    SortDisplay_SetDirection(part->display, UnitPart_GetSpriteDirectionInline(part));
    SortDisplay_SetSprite(part->display, UnitPart_GetSpriteInline(part));
}
