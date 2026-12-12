// Contains reviewed behavioral reconstructions; see config/match-evidence.json
// and docs/drive/behavioral-backlog-admission.md. These are complete, not byte-exact.
#include "unit.h"
#include "unit_part.h"
#include "unit_part_draw.h"
#include "game_report.h"
#include "sortdisp.h"
#include "sprite.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_partLayerUnitCondition[] = "u";
extern const char g_partLayerUnitFile[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
}

extern "C" void __fastcall Unit_SetPartRenderLayer(SquadMember *unit, int layer) {
    if (!unit)
        Game_Assert(379, g_partLayerUnitFile, g_partLayerUnitCondition);
    for (UnitPart *part = unit->parts; part; part = part->next)
        SortDisplay_SetLayer(part->display, layer);
}

extern "C" {
extern unsigned char g_suppressDisplayState;
extern const char g_partStateCondition[] = "p";
extern const char g_partStateFile[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern const char g_partStateDisplayCondition[] = "p->display";
extern const char g_partStateDisplayFile[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern const char g_partPaletteCondition[] = "p";
extern const char g_partPaletteFile[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern const char g_partPaletteDisplayCondition[] = "p->display";
extern const char g_partPaletteDisplayFile[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
}

extern "C" void __fastcall UnitPart_SetDisplayState(UnitPart *part, unsigned state) {
    if (!part)
        Game_Assert(349, g_partStateFile, g_partStateCondition);
    if (!part->display)
        Game_Assert(350, g_partStateDisplayFile, g_partStateDisplayCondition);
    if (!g_suppressDisplayState)
        SortDisplay_SetState(part->display, state);
}

extern "C" void __fastcall UnitPart_SetPalette(UnitPart *part, unsigned palette) {
    if (!part)
        Game_Assert(361, g_partPaletteFile, g_partPaletteCondition);
    if (!part->display)
        Game_Assert(362, g_partPaletteDisplayFile, g_partPaletteDisplayCondition);
    SortDisplay_SetPalette(part->display, palette);
}

extern "C" {
extern const char g_partResetCondition[] = "p";
extern const char g_partResetAssertFile[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern const char g_partResetReportFile[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern const char g_partResetUnhandledCase[] = "Unhandled case";
}

extern "C" void __fastcall UnitPart_ResetMotion(UnitPart *part) {
    if (!part)
        Game_Assert(1623, g_partResetAssertFile, g_partResetCondition);
    switch (part->kind) {
    case 0:
    case 4:
        break;
    case 1:
    case 2:
    case 3:
        part->motionState = 4;
        break;
    default:
        g_reportFile = g_partResetReportFile;
        g_reportLine = 1637;
        Game_Report(1, g_partResetUnhandledCase);
        break;
    }
}

extern "C" {
extern const char g_partGetDirectionCondition[] = "p";
extern const char g_partGetDirectionFile[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern const char g_partGetDirectionSpriteCondition[] = "p->dinfo.sprite";
extern const char g_partGetDirectionSpriteFile[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
int __fastcall Sprite_GetRotationCount(const Sprite *sprite);
int __fastcall Direction_ToSpriteRotation(unsigned direction, int rotations);
}

static inline Sprite *partDrawSprite(const UnitPart *part) {
    return partDrawView(part).draw.sprite;
}

static inline int __fastcall UnitPart_GetSpriteDirectionInline(UnitPart *part) {
    if (!part)
        Game_Assert(276, g_partGetDirectionFile, g_partGetDirectionCondition);
    if (!partDrawSprite(part))
        Game_Assert(277, g_partGetDirectionSpriteFile, g_partGetDirectionSpriteCondition);
    return Direction_ToSpriteRotation(part->direction, Sprite_GetRotationCount(partDrawSprite(part)));
}
extern "C" int __fastcall UnitPart_GetSpriteDirection(UnitPart *part) { return UnitPart_GetSpriteDirectionInline(part); }

extern "C" {
extern const char g_partGetSpriteCondition[] = "p";
extern const char g_partGetSpriteFile[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
}

static inline Sprite *__fastcall UnitPart_GetSpriteInline(UnitPart *part) {
    if (!part)
        Game_Assert(329, g_partGetSpriteFile, g_partGetSpriteCondition);
    return partDrawSprite(part);
}
extern "C" Sprite *__fastcall UnitPart_GetSprite(UnitPart *part) { return UnitPart_GetSpriteInline(part); }

extern "C" {
extern const char g_partGetFrameCondition[] = "p";
extern const char g_partGetFrameFile[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern const char g_partGetFrameSpriteCondition[] = "p->dinfo.sprite";
extern const char g_partGetFrameSpriteFile[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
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
extern "C" int __fastcall UnitPart_GetSpriteFrame(UnitPart *part) { return UnitPart_GetSpriteFrameInline(part); }

extern "C" void __fastcall SortDisplay_Show(SortDisplayElement *element);

extern "C" void __fastcall UnitPart_Show(UnitPart *part) {
    SortDisplay_Show(part->display);
}

extern "C" void __fastcall SortDisplay_Hide(SortDisplayElement *element);

extern "C" void __fastcall UnitPart_Hide(UnitPart *part) {
    SortDisplay_Hide(part->display);
}

#include "projectile.h"
#include "part_type.h"
#include "building_id.h"
#include "unit_type.h"

#include "firing_part.h"
#include <cstring>
#include <unordered_map>

struct alignas(8) DrFiringTarget32 {
    unsigned char raw[32];
};

static std::unordered_map<const FiringState *, DrFiringTarget32> g_drLp64FiringTargets;

extern "C" void dr_lp64_firing_state_set_target(FiringState *state, const void *target32) {
    DrFiringTarget32 t{};
    if (target32) {
        int kind = 0;
        std::memcpy(&kind, target32, sizeof(kind));
        size_t copyLen = (kind == 1) ? 16 : (kind == 2) ? 20 : 32;
        if (kind == 2) copyLen = 24;
        std::memcpy(t.raw, target32, copyLen);
    }
    g_drLp64FiringTargets[state] = t;
    std::memcpy(&state->target, t.raw, sizeof(state->target));
}

static ProjectileTarget *dr_lp64_firing_state_get_target(FiringState *state) {
    auto it = g_drLp64FiringTargets.find(state);
    if (it == g_drLp64FiringTargets.end()) {
        DrFiringTarget32 t{};
        std::memcpy(t.raw, &state->target, sizeof(state->target));
        it = g_drLp64FiringTargets.emplace(state, t).first;
    }
    return reinterpret_cast<ProjectileTarget *>(it->second.raw);
}

static void dr_lp64_firing_state_copy_target(FiringState *dst, const FiringState *src) {
    auto it = g_drLp64FiringTargets.find(src);
    if (it != g_drLp64FiringTargets.end()) {
        g_drLp64FiringTargets[dst] = it->second;
    } else {
        DrFiringTarget32 t{};
        std::memcpy(t.raw, &src->target, sizeof(src->target));
        g_drLp64FiringTargets[dst] = t;
    }
}

extern "C" {
extern unsigned g_gameTick;
void turnPart(FiringPart *, unsigned);
int canFire(WeaponDefinition *, void *);
int provisional_sub_64100(BuildId *);
int buildingRate(Building *);
int checkShot(SquadMember *, WeaponDefinition *, void *, int);
void Anim_Start(FiringPart *, int, int, int);
}

extern "C" const char partsFiringCondition1358[] = "p";
extern "C" const char partsFiringFile1358[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern "C" const char partsFiringCondition1257[] = "p";
extern "C" const char partsFiringFile1257[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern "C" const char partsFiringCondition1258[] = "p->state.state == PS_FIRING";
extern "C" const char partsFiringFile1258[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern "C" const char partsFiringCondition1215[] = "p";
extern "C" const char partsFiringFile1215[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern "C" const char partsFiringCondition1216[] = "p->state.state == PS_FIRING";
extern "C" const char partsFiringFile1216[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern "C" const char partsFiringCondition1217[] = "p->unit";
extern "C" const char partsFiringFile1217[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern "C" const char partsFiringCondition1295[] = "p";
extern "C" const char partsFiringFile1295[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern "C" const char partsFiringCondition1296[] = "p->state.state == PS_FIRING";
extern "C" const char partsFiringFile1296[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern "C" const char partsFiringCondition1242[] = "p";
extern "C" const char partsFiringFile1242[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern "C" const char partsFiringCondition1277[] = "p";
extern "C" const char partsFiringFile1277[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern "C" const char partsFiringCondition1278[] = "p->type";
extern "C" const char partsFiringFile1278[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern "C" const char partsFiringCondition1279[] = "w >= 0 && w < p->type->nrweapons";
extern "C" const char partsFiringFile1279[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";

#define CHECK_SITE(line, expression) do { \
    if (!(expression)) Game_Assert(line, partsFiringFile##line, partsFiringCondition##line); \
} while (0)

static inline unsigned aimDirection(FiringPart *p) {
    CHECK_SITE(1215, p);
    CHECK_SITE(1216, p->current.state == 2);
    CHECK_SITE(1217, p->unit);
    AimPoint from = *reinterpret_cast<AimPoint *>(p->unit->unknown134);
    AimPoint to;
    Target_GetPosition(dr_lp64_firing_state_get_target(&p->current), &to);
    if (to.x == from.x && to.y == from.y)
        return 0;
    AimVector delta;
    delta.x = float(to.x - from.x);
    delta.y = float(to.y - from.y);
    return AimVector_Direction(&delta);
}

static inline void restoreState(FiringPart *p) {
    p->current = p->pending;
    dr_lp64_firing_state_copy_target(&p->current, &p->pending);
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

extern "C" void __fastcall UnitPart_UpdateFiring(FiringPart *p) {
    CHECK_SITE(1358, p);
    int w = p->current.weapon;
    if (p->timers[w].remaining <= 0) {
        restoreState(p);
        return;
    }
    ProjectileTarget *curTarget = dr_lp64_firing_state_get_target(&p->current);
    if (Target_IsValid(curTarget)) {
        CHECK_SITE(1257, p);
        CHECK_SITE(1258, p->current.state == 2);
        unsigned direction = aimDirection(p);
        if (p->direction != direction)
            turnPart(p, direction);
    }
    if (p->current.frame >= 0) {
        if (p->current.frame++ == slotFrame(p->type->weapons[w])) {
            CHECK_SITE(1295, p);
            CHECK_SITE(1296, p->current.state == 2);
            if (Target_IsValid(curTarget)) {
                ProjectileId shot;
                if (!canFire(p->type->weapons[w].weapon, curTarget))
                    Target_Clear(curTarget);
                else if (Projectile_Create(&shot, p->type->weapons[w].weapon, curTarget, reinterpret_cast<UnitPart *>(p))) {
                    if (p->type->weapons[w].weapon->field50 > 0)
                        --p->timers[w].remaining;
                    if (!p->timers[w].remaining &&
                        (p->unit->type->flags & 0x400000)) {
                        p->unit->flags |= 0x20;
                        *reinterpret_cast<int *>(p->unit->unknowne4 + 8) =
                            *reinterpret_cast<int *>(reinterpret_cast<char *>(&p->unit->type->flags) + (0xee8 - 0xce4));
                    }
                    BuildId *parentBldg = reinterpret_cast<BuildId *>(reinterpret_cast<char *>(p->unit) + 488);
                    if (provisional_sub_64100(parentBldg)) {
                        int rate = buildingRate(BuildId_Get(parentBldg));
                        if (rate <= 1) rate = 1;
                        p->timers[w].next = g_gameTick + p->type->weapons[w].weapon->firingInterval * 100 / rate;
                    } else {
                        p->timers[w].next = g_gameTick + p->type->weapons[w].weapon->firingInterval;
                    }
                }
            }
            if (p->current.clearAfterShot)
                Target_Clear(curTarget);
        }
        if (p->current.frame > slotFrame(p->type->weapons[w]) && animationDone(p))
            p->current.frame = -1;
    } else if (!p->pending.state && Target_IsValid(curTarget)) {
        if (p->timers[w].next > g_gameTick) return;
        CHECK_SITE(1242, p);
        unsigned desired = aimDirection(p);
        if (desired != p->direction) return;
        CHECK_SITE(1277, p);
        CHECK_SITE(1278, p->type);
        CHECK_SITE(1279, w >= 0 && w < p->type->weaponCount);
        WeaponDefinition *weapon = p->type->weapons[w].weapon;
        if (checkShot(p->unit, weapon, curTarget, 0)) {
            restoreState(p);
        } else {
            int animation = p->useWeaponAnimation ?
                *reinterpret_cast<int *>(p->type->weapons[w].unknown04) : p->animation;
            Anim_Start(p, animation, 65536, 2);
            p->current.frame = 0;
        }
    } else {
        restoreState(p);
    }
}

#include "explosion.h"

// Appended to the recovered Parts.c TU by replay.py.


extern "C" {
void UnitPart_GetPosition(UnitPart *, ExplosionPosition *);
void SortDisplay_SetPosition(SortDisplayElement *, int, int);
void SortDisplay_SetSprite(SortDisplayElement *, Sprite *);
}

#define PART_ASSERT_SITE(line, condition) \
    extern "C" const char drawCondition##line[] = condition; \
    extern "C" const char drawFile##line[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c"
PART_ASSERT_SITE(439, "p");
PART_ASSERT_SITE(1727, "p");
PART_ASSERT_SITE(1728, "p->type");
PART_ASSERT_SITE(427, "p");

extern "C" void __fastcall UnitPart_SetDrawInfo(UnitPart *part, const PartDrawInfo *info) {
    if (!part)
        Game_Assert(439, drawFile439, drawCondition439);
    PartDrawInfo &draw = partDrawView(part).draw;
    draw.prefix = info->prefix;
    int extra = info->extra;
    partDrawView(part).useWeaponAnimation = 0;
    draw.extra = extra;
    if (!part)
        Game_Assert(1727, drawFile1727, drawCondition1727);
    if (!part->type)
        Game_Assert(1728, drawFile1728, drawCondition1728);
    if (partDrawView(part).draw.animation == -1)
        Anim_Start(reinterpret_cast<FiringPart *>(part), partDrawView(part).draw.frame, 65536, 0);
    else
        Anim_Start(reinterpret_cast<FiringPart *>(part), partDrawView(part).draw.animation, 65536, 1);
    if (!part)
        Game_Assert(427, drawFile427, drawCondition427);
    ExplosionPosition pos;
    UnitPart_GetPosition(part, &pos);
    SortDisplay_SetPosition(part->display, pos.x, pos.y);
    SortDisplay_SetFrame(part->display, UnitPart_GetSpriteFrameInline(part));
    SortDisplay_SetDirection(part->display, UnitPart_GetSpriteDirectionInline(part));
    SortDisplay_SetSprite(part->display, UnitPart_GetSpriteInline(part));
}


struct TurningPart : UnitPart {
    TurningPart *parent;
};

struct TurningPartType {
    unsigned char unknown00[40];
    WeaponSlot weapons[4];
    int weaponCount;
    int turnStep;  // LP64: 108 (PartRecord::field54)
    int turnLimit; // LP64: 112 (PartRecord::field58)
};
#ifdef DR_PORT_LP64
static_assert(offsetof(TurningPartType, turnStep) == 108, "TurningPartType::turnStep LP64 offset");
static_assert(offsetof(TurningPartType, turnLimit) == 112, "TurningPartType::turnLimit LP64 offset");
#endif

extern "C" const char partsDirectionCondition402[] = "p";
extern "C" const char partsDirectionFile402[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";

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

extern "C" void __fastcall applyPartTurn(TurningPart *part, int delta) {
    if (!delta)
        return;
    while (part) {
        int direction = part->direction + delta;
        TurningPart *parent = part->parent;
        if (parent) {
            int low;
            int high = wrapDirection(reinterpret_cast<TurningPartType *>(part->type)->turnLimit);
            low = wrapDirection(-high);
            int relative = clampDirection(wrapDirection(direction - parent->direction), high, low);
            direction = wrapDirection(parent->direction + relative);
            *reinterpret_cast<int *>(part->unknown68 + (0x7c - 0x68)) = relative;
            delta = wrapDirection(direction - part->direction);
        }
        part->direction = wrapDirection(direction);
        *reinterpret_cast<unsigned *>(part->unknown84) = g_gameTick;
        updatePartDisplayDirection(part);
        part = static_cast<TurningPart *>(part->next);
    }
}

// Independent recovery of GOG 2.1.0.46 RVA [0x684c0,0x68588).
// Provisional name. Callers pass PART in ECX and TARGET in EDX, test EAX,
// and do no stack cleanup; all three terminal returns are plain RET.
// FiringPart's timers at +0x88 and PartType's 12-byte WeaponSlot records
// at +0x20 are already evidenced by the neighboring firing routine above.
extern "C" {
extern const char partsScanCondition1010[], partsScanFile1010[];
extern const char partsScanCondition1011[], partsScanFile1011[];
extern const char partsScanCondition1012[], partsScanFile1012[];
}
// The helper owns one weapon-slot lookup and the corresponding timer test.
static inline int scanWeaponReady(FiringPart *p, int w, ProjectileTarget *target) {
    WeaponDefinition *weapon = p->type->weapons[w].weapon;
    return p->timers[w].remaining > 0 && canFire(weapon, target);
}
extern "C" int __fastcall Part_CanFireAtTarget(FiringPart *p, ProjectileTarget *target) {
    if (!p) Game_Assert(1010, partsScanFile1010, partsScanCondition1010);
    if (!p->type) Game_Assert(1011, partsScanFile1011, partsScanCondition1011);
    if (!target) Game_Assert(1012, partsScanFile1012, partsScanCondition1012);
    if (!Target_IsValid(target)) return 0;
    for (int w = 0; w < p->type->weaponCount; ++w) {
        if (scanWeaponReady(p, w, target)) return 1;
    }
    return 0;
}

// Parts.c animation words at +0x6c..+0x7c, reviewed at GOG RVAs 0x69b00 and 0x68e10.
// Keep the shared raw-storage layout used by other owners. Pinned VC4.2 aliasing.
static inline int &animationMode(UnitPart *p) { return *reinterpret_cast<int *>(p->unknown68 + 4); }
static inline int &animationSection(UnitPart *p) { return *reinterpret_cast<int *>(p->unknown68 + 8); }
static inline int &animationFrame(UnitPart *p) { return *reinterpret_cast<int *>(p->unknown68 + 12); }
static inline int &animationStep(UnitPart *p) { return *reinterpret_cast<int *>(p->unknown68 + 16); }
// Same four-word output record as in Sprite.c's section reader.
struct SpriteSectionInfo {
    int field00, field04, field08;
    int variants;
};

extern "C" void __fastcall Sprite_ReadSectionInfo(Sprite *, int, SpriteSectionInfo *);

extern "C" {
extern const char partsAnimCondition1727[] = "p";
extern const char partsAnimFile1727[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern const char partsAnimCondition1728[] = "p->type";
extern const char partsAnimFile1728[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern const char partsAnimCondition1745[] = "p";
extern const char partsAnimFile1745[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern const char partsAnimCondition1746[] = "p->type";
extern const char partsAnimFile1746[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern const char partsAnimCondition1747[] = "p->display";
extern const char partsAnimFile1747[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
}

static inline void restartPartAnimation(UnitPart *p) {
    // These assertions and calls also occur in the standalone helper at 0x68e10.
    if (!p)
        Game_Assert(1727, partsAnimFile1727, partsAnimCondition1727);
    if (!p->type)
        Game_Assert(1728, partsAnimFile1728, partsAnimCondition1728);
    int alternate = *reinterpret_cast<int *>(p->unknown30 + (0x58 - 0x30));
    if (alternate == -1) {
        int normal = partDrawView(p).draw.frame;
        Anim_Start(reinterpret_cast<FiringPart *>(p), normal, 65536, 0);
    } else {
        Anim_Start(reinterpret_cast<FiringPart *>(p), alternate, 65536, 1);
    }
}

extern "C" void __fastcall provisional_sub_69b00(UnitPart *p) {
    if (!p)
        Game_Assert(1745, partsAnimFile1745, partsAnimCondition1745);
    if (!p->type)
        Game_Assert(1746, partsAnimFile1746, partsAnimCondition1746);
    if (!p->display)
        Game_Assert(1747, partsAnimFile1747, partsAnimCondition1747);

    SpriteSectionInfo section;
    Sprite_ReadSectionInfo(partDrawSprite(p), animationSection(p), &section);

    // Retail uses 32-bit wrapping arithmetic followed by signed comparisons.
    // These signed additions and shifts rely on the pinned VC4.2 code generation.
    switch (animationMode(p)) {
    default:
        break;
    case 1: {
        int frame = animationFrame(p) + animationStep(p);
        animationFrame(p) = frame;
        int limit = (section.field04 + 1) << 16;
        if (frame >= limit) {
            animationFrame(p) += (section.field00 - section.field04 - 1) << 16;
            if (animationFrame(p) >= limit)
                animationFrame(p) = section.field00 << 16;
        }
        break;
    }
    case 2:
        animationFrame(p) += animationStep(p);
        if (animationFrame(p) >= (section.field04 + 1) << 16) {
            restartPartAnimation(p);
            return;
        }
        break;
    case 3:
        animationFrame(p) -= animationStep(p);
        if (animationFrame(p) < section.field00 << 16) {
            restartPartAnimation(p);
            return;
        }
        break;
    }
    SortDisplay_SetFrame(p->display, UnitPart_GetSpriteFrameInline(p));
}
