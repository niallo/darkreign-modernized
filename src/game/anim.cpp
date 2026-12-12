#include <string.h>
#include "anim.h"
#include "sprite.h"

struct AnimSpan {
    int firstFrame;
    int lastFrame;
    int duration;
    AnimSpan *next;
};

struct AnimType {
    char name[64];
    int index;
    Sprite *sprite;
    AnimSpan *firstSpan;
    AnimSpan *lastSpan;
    AnimType *nextType;
    unsigned char looping;
    AnimType *next;
};

extern "C" {
AnimType *g_animTypes = 0;
int g_animTypeNextIndex = 0;
int g_animTypeCount = 0;
void *__fastcall Game_Allocate(unsigned size);
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned __cdecl Game_Error(int category, const char *format, ...);
extern const char *g_errorFile;
extern int g_errorLine;
extern const char g_animSetSpriteCondition[] = "animtype";
extern const char g_animSetSpriteFile[] = "D:\\Dev\\Projects\\DarkReign\\Anim.c";
extern const char g_animSpriteDuplicateFile[] = "D:\\Dev\\Projects\\DarkReign\\Anim.c";
extern const char g_animSpriteDuplicateFormat[] = "Cannot set an animation type's Sprite twice, in [%s]";
}

extern "C" AnimType *__fastcall AnimType_Find(const char *name) {
    AnimType *type = g_animTypes;
    while (type) {
        if (_stricmp(type->name, name) == 0)
            break;
        type = type->next;
    }
    return type;
}

extern "C" AnimType *__fastcall AnimType_Create(const char *name) {
    AnimType *type = static_cast<AnimType *>(Game_Allocate(sizeof(AnimType)));
    if (type) {
        String_CopyBounded(type->name, name, sizeof(type->name));
        type->index = g_animTypeNextIndex++;
        type->sprite = 0;
        type->firstSpan = 0;
        type->lastSpan = 0;
        type->nextType = 0;
        type->looping = 0;
        type->next = g_animTypes;
        g_animTypes = type;
        ++g_animTypeCount;
    }
    return type;
}

extern "C" int __fastcall AnimType_SetSprite(AnimType *type, Sprite *sprite) {
    if (!type)
        Game_Assert(106, g_animSetSpriteFile, g_animSetSpriteCondition);
    if (type->sprite) {
        g_errorFile = g_animSpriteDuplicateFile;
        g_errorLine = 110;
        Game_Error(4, g_animSpriteDuplicateFormat, type->name);
    }
    type->sprite = sprite;
    return 1;
}

extern "C" const char g_animAppendCondition[] = "animtype";
extern "C" const char g_animAppendFile[] = "D:\\Dev\\Projects\\DarkReign\\Anim.c";
extern "C" const char g_animAppendAfterLinkFile[] = "D:\\Dev\\Projects\\DarkReign\\Anim.c";
extern "C" const char g_animAppendAfterLinkFormat[] = "Cannot add frame to animationtype after Link, in %s";

extern "C" int __fastcall AnimType_AppendFrames(AnimType *type, int firstFrame, int lastFrame, int duration) {
    if (!type)
        Game_Assert(123, g_animAppendFile, g_animAppendCondition);

    AnimSpan *last;
    int step = firstFrame <= lastFrame ? 1 : -1;
    last = type->lastSpan;
    if (last && last->duration == duration &&
        (last->firstFrame > last->lastFrame ? -1 : 1) == step &&
        step + last->lastFrame == firstFrame) {
        last->lastFrame = lastFrame;
        return 1;
    }

    if (type->nextType) {
        g_errorFile = g_animAppendAfterLinkFile;
        g_errorLine = 148;
        Game_Error(4, g_animAppendAfterLinkFormat, type->name);
    }
    AnimSpan *span = static_cast<AnimSpan *>(Game_Allocate(sizeof(AnimSpan)));
    if (!span)
        return 0;

    span->firstFrame = firstFrame;
    span->lastFrame = lastFrame;
    span->duration = duration;
    span->next = 0;
    if (type->lastSpan)
        type->lastSpan->next = span;
    if (!type->firstSpan)
        type->firstSpan = span;
    type->lastSpan = span;
    return 1;
}

extern "C" void __fastcall Game_FreeSlot(void *slot);

static inline void resetAnimType(AnimType *type) {
    if (type->firstSpan) do {
        AnimSpan *next = type->firstSpan->next;
        Game_FreeSlot(&type->firstSpan);
        type->firstSpan = next;
    } while (type->firstSpan);
    type->lastSpan = 0;
    Sprite_Release(type->sprite);
    type->sprite = 0;
    type->firstSpan = 0;
    type->lastSpan = 0;
    type->nextType = 0;
    type->looping = 0;
}

extern "C" void __fastcall AnimType_Reset(AnimType *type) {
    resetAnimType(type);
}

extern "C" void __fastcall AnimTypes_Clear() {
    while (g_animTypes) {
        AnimType *next = g_animTypes->next;
        resetAnimType(g_animTypes);
        --g_animTypeCount;
        Game_FreeSlot(&g_animTypes);
        g_animTypes = next;
    }
    g_animTypes = 0;
    g_animTypeNextIndex = 0;
}

extern "C" int __fastcall AnimIterator_Advance(AnimIterator *iterator);

extern "C" int __fastcall AnimIterator_Initialize(AnimIterator *iterator, AnimType *type) {
    iterator->type = type;
    iterator->span = 0;
    iterator->ticksLeft = 0;
    iterator->sprite = type->sprite;
    iterator->step = 0;
    iterator->finished = 0;
    iterator->spriteFrame = -1;
    iterator->frame = -1;
    iterator->frameChanged = 0;
    iterator->typeChanged = 0;
    iterator->looping = type->looping;
    return AnimIterator_Advance(iterator);
}

extern "C" void __fastcall AnimIterator_Clear(AnimIterator *iterator) {
    iterator->finished = 1;
    iterator->type = 0;
    iterator->span = 0;
    iterator->sprite = 0;
    iterator->frame = 0;
    iterator->step = 0;
    iterator->ticksLeft = 0;
    iterator->spriteFrame = 0;
    iterator->frameChanged = 0;
    iterator->typeChanged = 0;
    iterator->looping = 0;
}

extern "C" int __fastcall AnimTypes_GetCount() {
    return g_animTypeCount;
}

extern "C" int __fastcall Sprite_GetFrameCount(const Sprite *sprite);

#define ANIM_MIN(a, b) ((a) < (b) ? (a) : (b))

extern "C" int __fastcall AnimIterator_Advance(AnimIterator *iterator) {
    if (iterator->finished)
        return 0;
    iterator->frameChanged = 0;
    iterator->typeChanged = 0;
    if (--iterator->ticksLeft <= 0) {
        AnimType *previous = iterator->type;
        int newSpan = 0;
        AnimSpan *span = iterator->span;
        if (!span) {
            span = previous->firstSpan;
            iterator->span = span;
            newSpan = 1;
        } else {
            iterator->frame += iterator->step;
            if (iterator->frame == span->lastFrame + iterator->step) {
                iterator->span = span->next;
                newSpan = 1;
            }
        }
        iterator->frameChanged = 1;
        while (!iterator->span) {
            AnimType *next = iterator->type->nextType;
            iterator->type = next;
            if (!next) {
                iterator->finished = 1;
                return 0;
            }
            iterator->sprite = next->sprite;
            iterator->span = next->firstSpan;
            iterator->typeChanged = 1;
            if (!iterator->span && previous == next) {
                iterator->finished = 1;
                return 0;
            }
        }
        if (newSpan && iterator->span) {
            iterator->frame = iterator->span->firstFrame;
            iterator->step = iterator->span->firstFrame > iterator->span->lastFrame ? -1 : 1;
        }
        if (ANIM_MIN(iterator->frame, Sprite_GetFrameCount(iterator->sprite) - 1) < 0)
            iterator->spriteFrame = 0;
        else
            iterator->spriteFrame = ANIM_MIN(iterator->frame, Sprite_GetFrameCount(iterator->sprite) - 1);
        iterator->ticksLeft = iterator->span->duration;
    }
    return 1;
}

#undef ANIM_MIN

#include "save.h"

extern "C" void __fastcall Textfile_ReloadSprite(Sprite *sprite);
extern "C" const char g_animReloadProgress[] = "";

typedef void (__fastcall *AnimLoadProgress)(const char *message);

extern "C" void __fastcall AnimTypes_ReloadSprites(AnimLoadProgress progress) {
    AnimType *type = g_animTypes;
    while (type) {
        Textfile_ReloadSprite(type->sprite);
        type = type->next;
        if (progress)
            progress(g_animReloadProgress);
    }
}

extern "C" void __fastcall AnimSpans_RegisterForSave(AnimSpan *span) {
    for (; span; span = span->next)
        Save_RegisterBlock(3, span, 0x30, sizeof(*span));
}

extern "C" void __fastcall AnimTypes_RegisterForSave() {
    for (AnimType *type = g_animTypes; type; type = type->next) {
        Save_RegisterBlock(3, type, 5, sizeof(*type));
        AnimSpan *span = type->firstSpan;
        for (; span; span = span->next)
            Save_RegisterBlock(3, span, 0x30, sizeof(*span));
    }
}
