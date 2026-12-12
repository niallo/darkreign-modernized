#include <string.h>

struct AnimType;

struct ExplosionAnimationType {
    int startTick;
    int lower;
    int upper;
    int displayState;
    AnimType *animation;
    ExplosionAnimationType *next;
};

struct ExplosionType {
    char name[64];
    int index;
    ExplosionAnimationType *animations;
    ExplosionType *next;
};

extern "C" {
ExplosionType *g_explosionTypes = 0;
int g_explosionTypeNextIndex = 0;
void *__fastcall Game_Allocate(unsigned size);
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity);
}

extern "C" ExplosionType *__fastcall ExplosionType_Find(const char *name) {
    ExplosionType *type = g_explosionTypes;
    while (type) {
        if (_stricmp(name, type->name) == 0)
            break;
        type = type->next;
    }
    return type;
}

extern "C" ExplosionType *__fastcall ExplosionType_Create(const char *name) {
    ExplosionType *type = static_cast<ExplosionType *>(Game_Allocate(sizeof(ExplosionType)));
    if (type) {
        String_CopyBounded(type->name, name, sizeof(type->name));
        type->index = g_explosionTypeNextIndex++;
        type->animations = 0;
        type->next = g_explosionTypes;
        g_explosionTypes = type;
    }
    return type;
}

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned __cdecl Game_Error(int category, const char *format, ...);
extern const char *g_errorFile;
extern int g_errorLine;
extern const char g_explosionAddTypeCondition[] = "expltype";
extern const char g_explosionAddTypeFile[] = "D:\\Dev\\Projects\\DarkReign\\Expl.c";
extern const char g_explosionAddAnimationCondition[] = "animtype";
extern const char g_explosionAddAnimationFile[] = "D:\\Dev\\Projects\\DarkReign\\Expl.c";
extern const char g_explosionAddAllocationFile[] = "D:\\Dev\\Projects\\DarkReign\\Expl.c";
extern const char g_explosionAddAllocationFormat[] = "explanimtype";
}

extern "C" int __fastcall ExplosionType_AddAnimation(ExplosionType *type, int startTick, int bound1,
                                                    int bound2, AnimType *animation, int displayState) {
    if (!type)
        Game_Assert(190, g_explosionAddTypeFile, g_explosionAddTypeCondition);
    if (!animation)
        Game_Assert(191, g_explosionAddAnimationFile, g_explosionAddAnimationCondition);
    ExplosionAnimationType *entry = static_cast<ExplosionAnimationType *>(Game_Allocate(sizeof(ExplosionAnimationType)));
    if (entry) {
        entry->startTick = startTick;
        entry->lower = bound2 < bound1 ? bound2 : bound1;
        entry->upper = bound2 > bound1 ? bound2 : bound1;
        entry->displayState = displayState;
        entry->animation = animation;
        ExplosionAnimationType **slot = &type->animations;
        ExplosionAnimationType *current = *slot;
        while (current) {
            int currentStart = current->startTick;
            if (currentStart >= startTick)
                break;
            slot = &current->next;
            current = current->next;
        }
        *slot = entry;
        entry->next = current;
    } else {
        g_errorFile = g_explosionAddAllocationFile;
        g_errorLine = 226;
        Game_Error(3, g_explosionAddAllocationFormat);
    }
    return 1;
}

#include "explosion.h"

extern "C" {
void __fastcall SortDisplay_RemoveAndFree(SortDisplayElement *element);
void __fastcall Game_FreeSlot(void *slot);
}

static inline void removeExplosionAnimation(Explosion *owner, ExplosionAnimation *&entry) {
    if (entry->previous)
        entry->previous->next = entry->next;
    else
        owner->animations = entry->next;
    if (entry->next)
        entry->next->previous = entry->previous;
    SortDisplay_RemoveAndFree(entry->display);
    Game_FreeSlot(&entry);
}

extern "C" void __fastcall Explosion_RemoveAnimation(Explosion *owner, ExplosionAnimation *entry) {
    removeExplosionAnimation(owner, entry);
}

extern "C" {
Explosion *g_activeExplosions = 0;
Explosion *g_freeExplosions = 0;
int g_explosionNextId = 0;
}

static inline void unlinkExplosion(Explosion *explosion) {
    if (explosion->previous)
        explosion->previous->next = explosion->next;
    else
        g_activeExplosions = explosion->next;
    if (explosion->next)
        explosion->next->previous = explosion->previous;
}

static inline void clearExplosionAnimations(Explosion *explosion) {
    while (explosion->animations) {
        ExplosionAnimation *animation = explosion->animations;
        removeExplosionAnimation(explosion, animation);
    }
}

extern "C" void __fastcall Explosions_Clear() {
    while (g_explosionTypes) {
        ExplosionType *next = g_explosionTypes->next;
        ExplosionAnimationType **head = &g_explosionTypes->animations;
        while (*head) {
            ExplosionAnimationType *next = (*head)->next;
            Game_FreeSlot(head);
            *head = next;
        }
        *head = 0;
        Game_FreeSlot(&g_explosionTypes);
        g_explosionTypes = next;
    }
    while (g_activeExplosions) {
        Explosion *explosion = g_activeExplosions;
        unlinkExplosion(explosion);

        clearExplosionAnimations(explosion);
        explosion->id = -1;
        explosion->previous = 0;
        explosion->next = g_freeExplosions;
        if (g_freeExplosions)
            g_freeExplosions->previous = explosion;
        g_freeExplosions = explosion;
    }
    while (g_freeExplosions) {
        Explosion *next = g_freeExplosions->next;
        Game_FreeSlot(&g_freeExplosions);
        g_freeExplosions = next;
    }
    g_explosionTypeNextIndex = 0;
    g_explosionNextId = 0;
}

extern "C" {
void __fastcall PartId_Clear(UnitPartId *ref);
void __fastcall PartId_Set(UnitPartId *ref, UnitPart *part);
UnitPart *__fastcall PartId_Get(UnitPartId *ref);
void __fastcall UnitPart_GetPosition(UnitPart *part, ExplosionPosition *position);
int __fastcall UnitPart_GetSpriteFrame(UnitPart *part);
int __fastcall UnitPart_GetSpriteDirection(UnitPart *part);
Sprite *__fastcall UnitPart_GetSprite(UnitPart *part);
void __fastcall Explosion_Update(Explosion *explosion);
extern const char g_explosionCreateCondition[] = "expltype";
extern const char g_explosionCreateFile[] = "D:\\Dev\\Projects\\DarkReign\\Expl.c";
}

static inline void invalidateStaleExplosion(ExplosionId *ref) {
    if (ref && ref->explosion && ref->id != ref->explosion->id) {
        ref->id = -1;
        ref->explosion = 0;
    }
}

extern "C" int __fastcall Explosion_Create(ExplosionId *ref, ExplosionType *type, UnitPart *part,
                                           int palette, int frame, int direction, int x, int y, Sprite *sprite) {
    if (!type)
        Game_Assert(595, g_explosionCreateFile, g_explosionCreateCondition);
    ref->id = -1;
    ref->explosion = 0;

    Explosion *explosion;
    if (g_freeExplosions) {
        explosion = g_freeExplosions;
        g_freeExplosions = g_freeExplosions->next;
        if (g_freeExplosions)
            g_freeExplosions->previous = 0;
    } else {
        explosion = static_cast<Explosion *>(Game_Allocate(sizeof(Explosion)));
    }

    if (explosion) {
        ref->explosion = explosion;
        ref->id = g_explosionNextId;
        explosion->id = g_explosionNextId++;
        explosion->type = type;
        explosion->stopped = 0;
        explosion->schedule = type->animations;
        explosion->elapsedTicks = -1;
        explosion->animations = 0;
        if (part) {
            PartId_Set(&explosion->attached, part);
            explosion->tracksPart = 1;
            UnitPart *attached = PartId_Get(&explosion->attached);
            if (attached) {
                ExplosionPosition position;
                UnitPart_GetPosition(attached, &position);
                explosion->frame = UnitPart_GetSpriteFrame(attached);
                explosion->direction = UnitPart_GetSpriteDirection(attached);
                explosion->position.x = position.x;
                explosion->position.y = position.y;
                explosion->sprite = UnitPart_GetSprite(attached);
            }
        } else {
            PartId_Clear(&explosion->attached);
            explosion->tracksPart = 0;
        }
        explosion->palette = palette;
        explosion->frame = frame;
        explosion->direction = direction;
        explosion->position.x = x;
        explosion->position.y = y;
        explosion->sprite = sprite;

        explosion->previous = 0;
        explosion->next = g_activeExplosions;
        if (g_activeExplosions)
            g_activeExplosions->previous = explosion;
        g_activeExplosions = explosion;
        Explosion_Update(explosion);
        invalidateStaleExplosion(ref);
        return 1;
    }
    return 0;
}

extern "C" void __fastcall Explosions_UpdateAll() {
    Explosion *explosion = g_activeExplosions;
    while (explosion) {
        Explosion *next = explosion->next;
        Explosion_Update(explosion);
        explosion = next;
    }
}

extern "C" int __fastcall ExplosionId_Validate(ExplosionId *ref) {
    invalidateStaleExplosion(ref);
    if (ref && ref->explosion && ref->id == ref->explosion->id)
        return 1;
    return 0;
}

extern "C" void __fastcall Explosion_RequestStop(ExplosionId *ref) {
    invalidateStaleExplosion(ref);
    if (ref && ref->explosion && ref->id == ref->explosion->id)
        ref->explosion->stopped = 1;
}

#include "save.h"

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall Save_RegisterExplosionPointers(Explosion *explosion);
void __fastcall Save_RegisterExplosionAnimationPointers(ExplosionAnimation *entry);
}

extern "C" void __fastcall ExplosionSchedules_RegisterForSave(ExplosionAnimationType *schedule) {
    for (; schedule; schedule = schedule->next)
        Save_RegisterBlock(3, schedule, 0x31, sizeof(*schedule));
}

extern "C" void __fastcall ExplosionAnimations_RegisterForSave(ExplosionAnimation *entry) {
    for (; entry; entry = entry->next) {
        Save_RegisterExplosionAnimationPointers(entry);
        Save_RegisterBlock(0, entry, 0x32, sizeof(*entry));
    }
}

extern "C" void __fastcall Explosions_RegisterForSave() {
    Save_RegisterBlock(1, &g_explosionTypeNextIndex, 3, sizeof(g_explosionTypeNextIndex));
    Save_RegisterBlock(1, &g_explosionNextId, 3, sizeof(g_explosionNextId));
    for (ExplosionType *type = g_explosionTypes; type; type = type->next) {
        Save_RegisterBlock(3, type, 0x0e, sizeof(*type));
        for (ExplosionAnimationType *schedule = type->animations; schedule; schedule = schedule->next)
            Save_RegisterBlock(3, schedule, 0x31, sizeof(*schedule));
    }
    Explosion *explosion = g_activeExplosions;
    Save_RegisterPointer(&g_activeExplosions, explosion, 0x0c);
    Save_RegisterBlock(1, &g_activeExplosions, 1, sizeof(g_activeExplosions));
    for (; explosion; explosion = explosion->next) {
        Save_RegisterExplosionPointers(explosion);
        Save_RegisterBlock(0, explosion, 0x0c, sizeof(*explosion));
        for (ExplosionAnimation *entry = explosion->animations; entry; entry = entry->next) {
            Save_RegisterExplosionAnimationPointers(entry);
            Save_RegisterBlock(0, entry, 0x32, sizeof(*entry));
        }
    }
}

extern "C" {
extern int g_viewTeam;
int __fastcall MapTile_IsVisible(int x, int y, int team);
void __fastcall SortDisplay_GetPosition(SortDisplayElement *element, int *x, int *y);
void __fastcall SortDisplay_Show(SortDisplayElement *element);
void __fastcall SortDisplay_Hide(SortDisplayElement *element);
}

extern "C" void __fastcall ExplosionAnimation_UpdateVisibility(ExplosionAnimation *animation, Explosion *) {
    int team = g_viewTeam;
    int x, y;
    SortDisplay_GetPosition(animation->display, &x, &y);
    x /= 24;
    y /= 24;
    if (MapTile_IsVisible(x, y, team) || MapTile_IsVisible(x + 1, y, team) ||
        MapTile_IsVisible(x, y + 1, team) || MapTile_IsVisible(x + 1, y + 1, team))
        SortDisplay_Show(animation->display);
    else
        SortDisplay_Hide(animation->display);
}

extern "C" {
int __fastcall PartId_Validate(UnitPartId *ref);
int __fastcall AnimIterator_Advance(AnimIterator *iterator);
int __fastcall Sprite_GetFrameCount(const Sprite *sprite);
int __fastcall Sprite_GetRotationCount(const Sprite *sprite);
int __fastcall Sprite_GetFrameOffsets(Sprite *sprite, int variant, int frame, int rotation, int *x, int *y);
int __fastcall Direction_ToSpriteRotation(unsigned direction, int rotations);
void __fastcall SortDisplay_SetPosition(SortDisplayElement *element, int x, int y);
void __fastcall SortDisplay_SetDirection(SortDisplayElement *element, unsigned direction);
void __fastcall SortDisplay_InsertBefore(SortDisplayElement *element, SortDisplayElement *other);
void __fastcall SortDisplay_InsertAfter(SortDisplayElement *element, SortDisplayElement *other);
void __fastcall SortDisplay_SetFrame(SortDisplayElement *element, unsigned frame);
void __fastcall SortDisplay_SetSprite(SortDisplayElement *element, Sprite *sprite);
void __fastcall Explosion_StartAnimation(Explosion *explosion);
}

#define EXPL_MIN(a, b) ((a) < (b) ? (a) : (b))

extern "C" void __fastcall Explosion_Update(Explosion *explosion) {
    ++explosion->elapsedTicks;
    if (!explosion->stopped) {
        if (explosion->tracksPart) {
            if (!PartId_Validate(&explosion->attached)) {
                explosion->stopped = 1;
            } else {
                UnitPart *part = PartId_Get(&explosion->attached);
                if (part) {
                    ExplosionPosition position;
                    UnitPart_GetPosition(part, &position);
                    explosion->frame = UnitPart_GetSpriteFrame(part);
                    explosion->direction = UnitPart_GetSpriteDirection(part);
                    explosion->position.x = position.x;
                    explosion->position.y = position.y;
                    explosion->sprite = UnitPart_GetSprite(part);
                }
            }
        }
        if (!explosion->stopped) {
            while (explosion->schedule && explosion->schedule->startTick <= explosion->elapsedTicks) {
                Explosion_StartAnimation(explosion);
                explosion->schedule = explosion->schedule->next;
            }
        }
    }

    ExplosionAnimation *animation = explosion->animations;
    while (animation) {
        ExplosionAnimation *next = animation->next;
        if (!AnimIterator_Advance(&animation->iterator)) {
            Explosion_RemoveAnimation(explosion, animation);
        } else if (explosion->stopped == 1 && animation->iterator.looping && animation->iterator.typeChanged) {
            Explosion_RemoveAnimation(explosion, animation);
        } else {
            if (explosion->tracksPart && PartId_Validate(&explosion->attached)) {
                UnitPart *part = explosion->attached.part;
                ExplosionPosition position;
                UnitPart_GetPosition(part, &position);
                int frame = UnitPart_GetSpriteFrame(part);
                int direction = UnitPart_GetSpriteDirection(part);
                int x = position.x;
                int y = position.y;
                Sprite *partSprite = UnitPart_GetSprite(part);
                Sprite *animationSprite = animation->iterator.sprite;
                int animationDirection = Direction_ToSpriteRotation(part->direction, Sprite_GetFrameCount(animationSprite));

                if (EXPL_MIN(frame, Sprite_GetFrameCount(partSprite) - 1) < 0)
                    frame = 0;
                else
                    frame = EXPL_MIN(frame, Sprite_GetFrameCount(partSprite) - 1);
                if (EXPL_MIN(direction, Sprite_GetRotationCount(partSprite) - 1) < 0)
                    direction = 0;
                else
                    direction = EXPL_MIN(direction, Sprite_GetRotationCount(partSprite) - 1);

                int offsetX, offsetY;
                int drawAfter = Sprite_GetFrameOffsets(partSprite, animation->variant, frame, direction, &offsetX, &offsetY);
                int originX, originY;
                Sprite_GetFrameOffsets(partSprite, 0, frame, direction, &originX, &originY);
                x -= originX;
                x += offsetX;
                y -= originY;
                y += offsetY;

                if (EXPL_MIN(animationDirection, Sprite_GetRotationCount(animationSprite) - 1) < 0)
                    animationDirection = 0;
                else
                    animationDirection = EXPL_MIN(animationDirection, Sprite_GetRotationCount(animationSprite) - 1);
                SortDisplay_SetPosition(animation->display, x, y);
                SortDisplay_SetDirection(animation->display, animationDirection);
                if (drawAfter)
                    SortDisplay_InsertAfter(animation->display, part->display);
                else
                    SortDisplay_InsertBefore(animation->display, part->display);
            }
            if (animation->iterator.frameChanged) {
                int frame;
                if (EXPL_MIN(animation->iterator.spriteFrame, Sprite_GetFrameCount(animation->iterator.sprite) - 1) < 0)
                    frame = 0;
                else
                    frame = EXPL_MIN(animation->iterator.spriteFrame, Sprite_GetFrameCount(animation->iterator.sprite) - 1);
                SortDisplay_SetFrame(animation->display, frame);
            }
            if (animation->iterator.typeChanged)
                SortDisplay_SetSprite(animation->display, animation->iterator.sprite);
            ExplosionAnimation_UpdateVisibility(animation, explosion);
        }
        animation = next;
    }

    if ((explosion->stopped == 1 || !explosion->schedule) && !explosion->animations) {
        unlinkExplosion(explosion);
        clearExplosionAnimations(explosion);
        explosion->previous = 0;
        explosion->id = -1;
        explosion->next = g_freeExplosions;
        if (g_freeExplosions)
            g_freeExplosions->previous = explosion;
        g_freeExplosions = explosion;
    }
}

#undef EXPL_MIN

extern "C" {
int __fastcall AnimIterator_Initialize(AnimIterator *iterator, AnimType *type);
unsigned __fastcall Random_NextLevelSeeded(unsigned limit);
unsigned __fastcall SortDisplay_GetLayer(const SortDisplayElement *element);
unsigned __fastcall SortDisplay_GetSublayer(const SortDisplayElement *element);
void __fastcall SortDisplay_SetState(SortDisplayElement *element, unsigned state);
void __fastcall SortDisplay_SetPalette(SortDisplayElement *element, unsigned palette);
SortDisplayElement *__fastcall SortDisplay_CreateAfter(Sprite *sprite, SortDisplayElement *anchor,
    int palette, int frame, int direction, int x, int y, unsigned layer, unsigned sublayer, int flags);
SortDisplayElement *__fastcall SortDisplay_CreateBefore(Sprite *sprite, SortDisplayElement *anchor,
    int palette, int frame, int direction, int x, int y, unsigned layer, unsigned sublayer, int flags);
}

#define EXPL_MIN(a, b) ((a) < (b) ? (a) : (b))

static inline void updateDisplayVisibility(ExplosionAnimation *animation) {
    int team = g_viewTeam;
    int x, y;
    SortDisplay_GetPosition(animation->display, &x, &y);
    x /= 24;
    y /= 24;
    if (MapTile_IsVisible(x, y, team) || MapTile_IsVisible(x + 1, y, team) ||
        MapTile_IsVisible(x, y + 1, team) || MapTile_IsVisible(x + 1, y + 1, team))
        SortDisplay_Show(animation->display);
    else
        SortDisplay_Hide(animation->display);
}

extern "C" void __fastcall Explosion_StartAnimation(Explosion *explosion) {
    ExplosionAnimation *animation = static_cast<ExplosionAnimation *>(Game_Allocate(sizeof(ExplosionAnimation)));
    if (animation) {
        if (!AnimIterator_Initialize(&animation->iterator, explosion->schedule->animation)) {
            Game_FreeSlot(&animation);
            return;
        }
        animation->variant = explosion->schedule->lower +
            Random_NextLevelSeeded(explosion->schedule->upper - explosion->schedule->lower + 1);

        Sprite *sprite;
        Sprite *partSprite;
        int frame, direction, partFrame, partDirection;
        int x, y;
        SortDisplayElement *anchor;
        unsigned layer, sublayer;

        if (explosion->tracksPart && PartId_Validate(&explosion->attached)) {
            UnitPart *part = PartId_Get(&explosion->attached);
            ExplosionPosition position;
            UnitPart_GetPosition(part, &position);
            partSprite = UnitPart_GetSprite(part);
            sprite = animation->iterator.sprite;
            anchor = part->display;
            x = position.x;
            y = position.y;
            partFrame = UnitPart_GetSpriteFrame(part);
            partDirection = UnitPart_GetSpriteDirection(part);
            frame = animation->iterator.spriteFrame;
            direction = Direction_ToSpriteRotation(part->direction, Sprite_GetFrameCount(sprite));
            layer = SortDisplay_GetLayer(part->display);
            sublayer = SortDisplay_GetSublayer(part->display);
        } else {
            partSprite = explosion->sprite;
            sprite = animation->iterator.sprite;
            anchor = 0;
            sublayer = 0;
            x = explosion->position.x;
            y = explosion->position.y;
            partFrame = explosion->frame;
            partDirection = explosion->direction;
            direction = explosion->direction;
            layer = 6;
            frame = animation->iterator.spriteFrame;
        }

        int originX, originY, offsetX, offsetY;
        int drawAfter;
        if (partSprite) {
            if (EXPL_MIN(partFrame, Sprite_GetFrameCount(partSprite) - 1) < 0)
                partFrame = 0;
            else
                partFrame = EXPL_MIN(partFrame, Sprite_GetFrameCount(partSprite) - 1);
            if (EXPL_MIN(partDirection, Sprite_GetRotationCount(partSprite) - 1) < 0)
                partDirection = 0;
            else
                partDirection = EXPL_MIN(partDirection, Sprite_GetRotationCount(partSprite) - 1);
            drawAfter = Sprite_GetFrameOffsets(partSprite, animation->variant, partFrame, partDirection, &offsetX, &offsetY);
            Sprite_GetFrameOffsets(partSprite, 0, partFrame, partDirection, &originX, &originY);
        } else {
            offsetY = offsetX = originY = originX = 0;
            drawAfter = 1;
        }
        x -= originX;
        x += offsetX;
        y -= originY;
        y += offsetY;
        if (EXPL_MIN(frame, Sprite_GetFrameCount(sprite) - 1) < 0)
            frame = 0;
        else
            frame = EXPL_MIN(frame, Sprite_GetFrameCount(sprite) - 1);
        if (EXPL_MIN(direction, Sprite_GetRotationCount(sprite) - 1) < 0)
            direction = 0;
        else
            direction = EXPL_MIN(direction, Sprite_GetRotationCount(sprite) - 1);
        if (drawAfter)
            animation->display = SortDisplay_CreateAfter(sprite, anchor, explosion->palette, frame, direction, x, y, layer, sublayer, 0);
        else
            animation->display = SortDisplay_CreateBefore(sprite, anchor, explosion->palette, frame, direction, x, y, layer, sublayer, 0);
        SortDisplay_SetState(animation->display, explosion->schedule->displayState);
        if (explosion->schedule->displayState == 9 || explosion->schedule->displayState == 2)
            SortDisplay_SetPalette(animation->display, 32);
        updateDisplayVisibility(animation);
        animation->previous = 0;
        animation->next = explosion->animations;
        if (explosion->animations)
            explosion->animations->previous = animation;
        explosion->animations = animation;
    }
}

#undef EXPL_MIN
