struct SpriteFrameOffsets {
    unsigned char x, y, value;
};

struct SpriteSectionInfo {
    int field00, field04, field08;
    int variants;
};

struct SpriteFrameEntry {
    int dataOffset;
    int firstOffsets;
};

struct Sprite {
    char filename[0x105];
    int format;
    int referenceCount;
    int frameCount, rotationCount;
    int frameWidth, frameHeight;
    int entryCount;
    int sectionCount;
    int *frameIndex;
    SpriteSectionInfo *sections;
    int *sectionIndex;
    SpriteFrameEntry *entries;
    unsigned char *frameData;
    SpriteFrameOffsets *offsets;
    Sprite *next, *previous;
    unsigned allocatedBytes;
    unsigned field14c;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_spriteOffsetsSpriteCondition[];
extern const char g_spriteOffsetsSpriteFile[];
extern const char g_spriteOffsetsFrameCondition[];
extern const char g_spriteOffsetsFrameFile[];
extern const char g_spriteOffsetsRotationCondition[];
extern const char g_spriteOffsetsRotationFile[];
}

extern "C" {
extern const char g_spriteFrameCountCondition[];
extern const char g_spriteFrameCountFile[];
extern const char g_spriteRotationCountCondition[];
extern const char g_spriteRotationCountFile[];
extern const char g_spriteWidthCondition[];
extern const char g_spriteWidthFile[];
extern const char g_spriteHeightCondition[];
extern const char g_spriteHeightFile[];
}

extern "C" {
extern const char g_spriteSectionCountCondition[];
extern const char g_spriteSectionCountFile[];
extern const char g_spriteSectionSpriteCondition[];
extern const char g_spriteSectionSpriteFile[];
extern const char g_spriteSectionInfoCondition[];
extern const char g_spriteSectionInfoFile[];
}

extern "C" {
extern const char g_spriteFormatCondition[];
extern const char g_spriteFormatFile[];
extern const char g_spriteDataSpriteCondition[];
extern const char g_spriteDataSpriteFile[];
extern const char g_spriteDataFrameCondition[];
extern const char g_spriteDataFrameFile[];
extern const char g_spriteDataRotationCondition[];
extern const char g_spriteDataRotationFile[];
extern const char g_spriteFilenameCondition[];
extern const char g_spriteFilenameFile[];
extern int g_spriteMaxHeight;
}

struct PackClass;

extern "C" {
extern PackClass *g_spriteOriginalPackClass;
extern PackClass *g_spriteExpansionPackClass;
extern const char g_spriteOriginalClassCondition[];
extern const char g_spriteOriginalClassFile[];
extern const char g_spriteExpansionClassCondition[];
extern const char g_spriteExpansionClassFile[];
}

extern "C" int __fastcall Sprite_GetFormat(const Sprite *sprite);

extern "C" int __fastcall Sprite_GetFrameCount(const Sprite *sprite);

extern "C" int __fastcall Sprite_GetRotationCount(const Sprite *sprite);

extern "C" int __fastcall Sprite_GetSectionCount(const Sprite *sprite);

extern "C" int __fastcall Sprite_GetWidth(const Sprite *sprite);

extern "C" int __fastcall Sprite_GetHeight(const Sprite *sprite);

extern "C" void __fastcall Sprite_ReadSectionInfo(Sprite *sprite, int index, SpriteSectionInfo *info);

extern "C" void __fastcall Sprite_ReadFrameOffsets(Sprite *sprite, int variant, int frame,
                                                   int rotation, SpriteFrameOffsets *offsets);

extern "C" unsigned char *__fastcall Sprite_GetFrameData(Sprite *sprite, int frame, int rotation);

static inline void readSectionInfoForWrapper(Sprite *sprite, int index, SpriteSectionInfo *info) {
    if (!(unsigned long)sprite)
        Game_Assert(432, g_spriteSectionSpriteFile, g_spriteSectionSpriteCondition);
    if (!(unsigned long)info)
        Game_Assert(433, g_spriteSectionInfoFile, g_spriteSectionInfoCondition);
    if (index >= 0 && index < sprite->sectionCount) {
        *info = sprite->sections[index];
    } else {
        info->field00 = 0;
        info->field04 = 0;
        info->field08 = 0x10000;
        info->variants = 0;
    }
}

// Provisional name: original identity is unknown. The retail wrapper inlines
// Sprite_ReadSectionInfo and returns its first two fields through stack arguments.
extern "C" void __fastcall provisional_Sprite_c_routine_at_0x23b30(
    Sprite *sprite, int index, int *first, int *second) {
    SpriteSectionInfo info;
    readSectionInfoForWrapper(sprite, index, &info);
    *first = info.field00;
    *second = info.field04;
}

extern "C" int __fastcall Sprite_GetFrameOffsets(Sprite *sprite, int variant, int frame,
                                                int rotation, int *x, int *y);

extern "C" const char *__fastcall Sprite_GetFilename(const Sprite *sprite);

extern "C" int __fastcall Sprite_GetMaxHeight();

extern "C" int __fastcall Sprite_MatchesFrameLayout(const Sprite *first, const Sprite *second);

extern "C" void __fastcall Sprite_SetPackClasses(PackClass *original, PackClass *expansion);

extern "C" {
void __fastcall Game_FreeSlot(void *slot);
extern Sprite *g_loadedSprites;
extern unsigned g_spriteAllocatedBytes;
extern const char g_spriteUnlinkCondition[];
extern const char g_spriteUnlinkFile[];
extern const char g_spriteBuffersCondition[];
extern const char g_spriteBuffersFile[];
extern const char g_spriteReleaseCondition[];
extern const char g_spriteReleaseFile[];
}

static inline void unlinkAndFreeSprite(Sprite *sprite) {
    if (!sprite)
        Game_Assert(343, g_spriteUnlinkFile, g_spriteUnlinkCondition);
    if (sprite->previous)
        sprite->previous->next = sprite->next;
    if (sprite->next)
        sprite->next->previous = sprite->previous;
    if (sprite == g_loadedSprites)
        g_loadedSprites = sprite->next;
    Game_FreeSlot(&sprite);
}

static inline void freeSpriteBuffers(Sprite *sprite) {
    if (!sprite)
        Game_Assert(359, g_spriteBuffersFile, g_spriteBuffersCondition);
    g_spriteAllocatedBytes -= sprite->allocatedBytes;
    if (sprite->frameIndex)
        Game_FreeSlot(&sprite->frameIndex);
    if (sprite->sections)
        Game_FreeSlot(&sprite->sections);
    if (sprite->sectionIndex)
        Game_FreeSlot(&sprite->sectionIndex);
    if (sprite->entries)
        Game_FreeSlot(&sprite->entries);
    if (sprite->frameData)
        Game_FreeSlot(&sprite->frameData);
    if (sprite->offsets)
        Game_FreeSlot(&sprite->offsets);
}

extern "C" void __fastcall Sprite_Release(Sprite *sprite);

extern "C" void __fastcall Sprite_UnlinkAndFree(Sprite *sprite);

extern "C" void __fastcall Sprite_FreeBuffers(Sprite *sprite);

#include "save.h"

extern "C" {
extern Sprite *g_loadedSprites;
}

extern "C" void __fastcall Sprite_RegisterForSave();
