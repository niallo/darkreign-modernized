// Parts.c routine at RVA 0x68000 (span [0x68000, 0x68345), 837 bytes) in
// GOG 2.1.0.46 DKREIGN.EXE (decoded SHA-256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90).
// Semantic name: Part_Create (@Part_Create@20), replacing provisional_sub_68000.
// Split translation unit for vc42-squad.

#include "unit.h"
#include "unit_part.h"
#include "unit_part_draw.h"
#include "part_type.h"
#include "projectile.h"
#include "sortdisp.h"
#include "sprite.h"
#include "team_data.h"
#include "game_error.h"
#include "retail_strings.h"
#include <string.h>

struct PartFiringState {
    int state;
    ProjectileTarget target;
    int frame;
    int weapon;
    int clearAfterShot;
};

struct PartShotTimer {
    int remaining;
    unsigned next;
};

struct SpriteSectionInfo {
    int startFrame;
    int endFrame;
    int frameStep;
    int variants;
};

// Full 0xc0-byte PART record touched by Part_Create (RVA 0x68000).
// Field names beyond the shared UnitPart view remain provisional.
struct CreatedPart {
    PartType *type;
    int id;
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_current[32];
#endif
    PartFiringState current;
    PartFiringState pending;
#ifdef DR_PORT_LP64
    union {
        PartDrawInfo draw;
        struct {
            unsigned char _dr_lp64_draw_bytes[20];
            unsigned char useWeaponAnimation;
        };
    };
#else
    PartDrawInfo draw;
    unsigned char useWeaponAnimation;
#endif
    SortDisplayElement *display;
    int reset;
    int mode;
    int section;
    int frame;
    int step;
    int relative;
    int direction;
    int reserved84;
    PartShotTimer timers[4];
    int rotationMode;       // +0xa8, initialized to 0 (provisional)
    int reservedAC;         // +0xac
    int speedScalePercent;  // +0xb0, initialized to 100 (provisional)
    SquadMember *owner;
    CreatedPart *next;
    CreatedPart *previous;
};

extern "C" {
extern CreatedPart *g_freePart;
extern unsigned g_allocatedPartCount;
extern unsigned g_gameTick;

extern const char g_createTypeCondition[], g_createTypeFile[];
extern const char g_createUnitCondition[], g_createUnitFile[];
extern const char g_allocatePartFile[], g_allocatePartMessage[];
extern const char g_partGetDirectionCondition[], g_partGetDirectionFile[];
extern const char g_partGetDirectionSpriteCondition[], g_partGetDirectionSpriteFile[];
extern const char g_partGetFrameCondition[], g_partGetFrameFile[];
extern const char g_partGetFrameSpriteCondition[], g_partGetFrameSpriteFile[];
extern const char g_limitPartFile[], g_limitPartCondition[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_Allocate(unsigned bytes);
int __fastcall Part_AllocateId();
unsigned __fastcall unitDisplayLayer(SquadMember *unit);
int __fastcall Sprite_GetFrameCount(const Sprite *sprite);
int __fastcall Sprite_GetRotationCount(const Sprite *sprite);
int __fastcall Direction_ToSpriteRotation(unsigned direction, int rotations);
void __fastcall Sprite_ReadSectionInfo(Sprite *sprite, int section, SpriteSectionInfo *info);
SortDisplayElement *__fastcall SortDisplay_Create(Sprite *sprite, SortDisplayElement *anchor,
    int palette, int frame, int rotation, int x, int y, unsigned layer, unsigned flags);
}

static inline int partSpriteFrame(CreatedPart *part) {
    if (!part)
        DR_ASSERT_AT(260, g_partGetFrameFile, g_partGetFrameCondition, "p");
    if (!part->draw.sprite)
        DR_ASSERT_AT(261, g_partGetFrameSpriteFile, g_partGetFrameSpriteCondition, "p->dinfo.sprite");
    // The signed frame at PART +0x74 uses 16.16 fixed point.
    int frame = part->frame >> 16;
    int count = Sprite_GetFrameCount(part->draw.sprite);
    if (frame <= 0)
        frame = 0;
    int lastFrame = static_cast<int>(static_cast<unsigned>(count) - 1);
    return lastFrame < frame ? lastFrame : frame;
}

static inline SortDisplayElement *createPartDisplay(CreatedPart *part, SquadMember *unit,
        CreatedPart *previous, int team) {
    SortDisplayElement *anchor = previous ? previous->display : 0;
    if (!part)
        DR_ASSERT_AT(276, g_partGetDirectionFile, g_partGetDirectionCondition, "p");
    if (!part->draw.sprite)
        DR_ASSERT_AT(277, g_partGetDirectionSpriteFile, g_partGetDirectionSpriteCondition, "p->dinfo.sprite");
    int frame = partSpriteFrame(part);
    Sprite *sprite = part->draw.sprite;
    return SortDisplay_Create(sprite, anchor, g_teamData[team].palette, frame,
        Direction_ToSpriteRotation(part->direction, Sprite_GetRotationCount(sprite)),
        *reinterpret_cast<int *>(unit->unknown134),
        *reinterpret_cast<int *>(unit->unknown134 + 4),
        unitDisplayLayer(unit), 0);
}

// Recover Parts.c constructor at RVA 0x68000 (provisional_sub_68000).
extern "C" CreatedPart *__fastcall Part_Create(PartType *type, SquadMember *unit,
        CreatedPart *previous, int direction, int team) {
    if (!type)
        DR_ASSERT_AT(506, g_createTypeFile, g_createTypeCondition, "type");
    if (!unit)
        DR_ASSERT_AT(507, g_createUnitFile, g_createUnitCondition, "unit");

    int weaponIndex;
    CreatedPart *part;
    if (g_freePart) {
        part = g_freePart;
        g_freePart = g_freePart->next;
    } else {
        part = static_cast<CreatedPart *>(Game_Allocate(sizeof(*part)));
        if (!part) {
            g_errorFile = DR_STR(g_allocatePartFile, "D:\\Dev\\Projects\\DarkReign\\Parts.c");
            g_errorLine = 217;
            Game_Error(3, DR_STR(g_allocatePartMessage, "part"));
        }
        ++g_allocatedPartCount;
    }

    memset(part, 0, sizeof(*part));
    part->type = type;
    part->id = Part_AllocateId();
    part->current.state = 0;
    part->pending.state = 0;
    part->reset = 0;
    part->draw = *reinterpret_cast<PartDrawInfo *>(type->unknown00 + 0x10);
    part->useWeaponAnimation = 1;

    if (part->draw.animation == -1) {
        SpriteSectionInfo defaultInfo;
        Sprite_ReadSectionInfo(part->draw.sprite, part->draw.frame, &defaultInfo);
        part->section = part->draw.frame;
        part->frame = defaultInfo.startFrame << 16;
        part->step = defaultInfo.frameStep;
        part->mode = 0;
    } else {
        SpriteSectionInfo initialInfo;
        Sprite_ReadSectionInfo(part->draw.sprite, part->draw.animation, &initialInfo);
        part->section = part->draw.animation;
        part->frame = initialInfo.startFrame << 16;
        part->step = initialInfo.frameStep;
        part->mode = 1;
    }

    part->direction = (direction & 255) << 16;
    part->relative = previous ? (part->direction - previous->direction) & 0xffffff : 0;
    part->display = createPartDisplay(part, unit, previous, team);

    for (weaponIndex = 0; weaponIndex < type->weaponCount; ++weaponIndex) {
        part->timers[weaponIndex].remaining = type->weapons[weaponIndex].weapon->field50 > 0
            ? type->weapons[weaponIndex].weapon->field50 : 1;
        part->timers[weaponIndex].next = g_gameTick;
    }

    part->owner = unit;
    part->next = 0;
    part->previous = previous;
    if (previous)
        previous->next = part;
    part->speedScalePercent = 100;
    part->rotationMode = 0;

    if (!part)
        DR_ASSERT_AT(465, g_limitPartFile, g_limitPartCondition, "p");
    if (part->previous) {
        int limit = *reinterpret_cast<int *>(reinterpret_cast<char *>(part->type) + 0x58) & 0xffffff;
        int lower = -limit & 0xffffff;
        int relative = part->relative;
        if (relative >= 0x800000 && lower > relative)
            part->relative = lower;
        else if (relative < 0x800000 && limit < relative)
            part->relative = limit;
        part->direction = (part->previous->direction + part->relative) & 0xffffff;
    }
    return part;
}
