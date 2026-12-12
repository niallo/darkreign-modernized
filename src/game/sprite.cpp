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
extern const char g_spriteOffsetsSpriteCondition[] = "sprite";
extern const char g_spriteOffsetsSpriteFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteOffsetsFrameCondition[] = "f>=0 && f < sprite->fsize";
extern const char g_spriteOffsetsFrameFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteOffsetsRotationCondition[] = "r>=0 && r < sprite->rsize";
extern const char g_spriteOffsetsRotationFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
}

extern "C" {
extern const char g_spriteFrameCountCondition[] = "sprite";
extern const char g_spriteFrameCountFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteRotationCountCondition[] = "sprite";
extern const char g_spriteRotationCountFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteWidthCondition[] = "sprite";
extern const char g_spriteWidthFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteHeightCondition[] = "sprite";
extern const char g_spriteHeightFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
}

extern "C" {
extern const char g_spriteSectionCountCondition[] = "sprite";
extern const char g_spriteSectionCountFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteSectionSpriteCondition[] = "sprite";
extern const char g_spriteSectionSpriteFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteSectionInfoCondition[] = "sectioninfo";
extern const char g_spriteSectionInfoFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
}

extern "C" {
extern const char g_spriteFormatCondition[] = "sprite";
extern const char g_spriteFormatFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteDataSpriteCondition[] = "sprite";
extern const char g_spriteDataSpriteFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteDataFrameCondition[] = "f>=0 && f < sprite->fsize";
extern const char g_spriteDataFrameFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteDataRotationCondition[] = "r>=0 && r < sprite->rsize";
extern const char g_spriteDataRotationFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteFilenameCondition[] = "sprite";
extern const char g_spriteFilenameFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
int g_spriteMaxHeight;
}

struct PackClass;

extern "C" {
PackClass *g_spriteOriginalPackClass;
PackClass *g_spriteExpansionPackClass;
extern const char g_spriteOriginalClassCondition[] = "pclass_origional";
extern const char g_spriteOriginalClassFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteExpansionClassCondition[] = "pclass_expansion";
extern const char g_spriteExpansionClassFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
}

extern "C" int __fastcall Sprite_GetFormat(const Sprite *sprite) {
    if (!sprite)
        Game_Assert(389, g_spriteFormatFile, g_spriteFormatCondition);
    return sprite->format;
}

extern "C" int __fastcall Sprite_GetFrameCount(const Sprite *sprite) {
    if (!sprite)
        Game_Assert(396, g_spriteFrameCountFile, g_spriteFrameCountCondition);
    return sprite->frameCount;
}

extern "C" int __fastcall Sprite_GetRotationCount(const Sprite *sprite) {
    if (!sprite)
        Game_Assert(403, g_spriteRotationCountFile, g_spriteRotationCountCondition);
    return sprite->rotationCount;
}

extern "C" int __fastcall Sprite_GetSectionCount(const Sprite *sprite) {
    if (!sprite)
        Game_Assert(410, g_spriteSectionCountFile, g_spriteSectionCountCondition);
    return sprite->sectionCount;
}

extern "C" int __fastcall Sprite_GetWidth(const Sprite *sprite) {
    if (!sprite)
        Game_Assert(418, g_spriteWidthFile, g_spriteWidthCondition);
    return sprite->frameWidth;
}

extern "C" int __fastcall Sprite_GetHeight(const Sprite *sprite) {
    if (!sprite)
        Game_Assert(425, g_spriteHeightFile, g_spriteHeightCondition);
    return sprite->frameHeight;
}

extern "C" void __fastcall Sprite_ReadSectionInfo(Sprite *sprite, int index, SpriteSectionInfo *info) {
    if (!sprite)
        Game_Assert(432, g_spriteSectionSpriteFile, g_spriteSectionSpriteCondition);
    if (!info)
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

extern "C" void __fastcall Sprite_ReadFrameOffsets(Sprite *sprite, int variant, int frame,
                                                   int rotation, SpriteFrameOffsets *offsets) {
    if (!sprite)
        Game_Assert(454, g_spriteOffsetsSpriteFile, g_spriteOffsetsSpriteCondition);
    if (frame < 0 || frame >= sprite->frameCount)
        Game_Assert(455, g_spriteOffsetsFrameFile, g_spriteOffsetsFrameCondition);
    if (rotation < 0 || rotation >= sprite->rotationCount)
        Game_Assert(456, g_spriteOffsetsRotationFile, g_spriteOffsetsRotationCondition);

    int variants = sprite->sections[sprite->sectionIndex[frame]].variants;
    if (variant >= 0 && variant < variants) {
        int entry = sprite->frameIndex[sprite->rotationCount * frame + rotation];
        *offsets = sprite->offsets[sprite->entries[entry].firstOffsets + variant];
    } else {
        offsets->x = static_cast<unsigned char>(sprite->frameWidth / 2);
        offsets->y = static_cast<unsigned char>(sprite->frameHeight / 2);
        offsets->value = 1;
    }
}

extern "C" unsigned char *__fastcall Sprite_GetFrameData(Sprite *sprite, int frame, int rotation) {
    if (!sprite)
        Game_Assert(487, g_spriteDataSpriteFile, g_spriteDataSpriteCondition);
    if (frame < 0 || frame >= sprite->frameCount)
        Game_Assert(488, g_spriteDataFrameFile, g_spriteDataFrameCondition);
    if (rotation < 0 || rotation >= sprite->rotationCount)
        Game_Assert(489, g_spriteDataRotationFile, g_spriteDataRotationCondition);
    int entry = sprite->frameIndex[sprite->rotationCount * frame + rotation];
    return sprite->frameData + sprite->entries[entry].dataOffset;
}

extern "C" int __fastcall Sprite_GetFrameOffsets(Sprite *sprite, int variant, int frame,
                                                int rotation, int *x, int *y) {
    SpriteFrameOffsets offsets;
    Sprite_ReadFrameOffsets(sprite, variant, frame, rotation, &offsets);
    *x = offsets.x;
    *y = offsets.y;
    return offsets.value;
}

extern "C" const char *__fastcall Sprite_GetFilename(const Sprite *sprite) {
    if (!sprite)
        Game_Assert(519, g_spriteFilenameFile, g_spriteFilenameCondition);
    return sprite->filename;
}

extern "C" int __fastcall Sprite_GetMaxHeight() {
    return g_spriteMaxHeight;
}

extern "C" int __fastcall Sprite_MatchesFrameLayout(const Sprite *first, const Sprite *second) {
    int frameCount = first->frameCount;
    if (second->frameCount != frameCount || second->rotationCount != first->rotationCount ||
        second->entryCount != first->entryCount || second->sectionCount != first->sectionCount)
        return 0;
    for (int frame = 0; frame < frameCount; ++frame) {
        if (second->sectionIndex[frame] != first->sectionIndex[frame])
            return 0;
    }
    return 1;
}

extern "C" void __fastcall Sprite_SetPackClasses(PackClass *original, PackClass *expansion) {
    if (!original)
        Game_Assert(98, g_spriteOriginalClassFile, g_spriteOriginalClassCondition);
    if (!expansion)
        Game_Assert(99, g_spriteExpansionClassFile, g_spriteExpansionClassCondition);
    g_spriteOriginalPackClass = original;
    g_spriteExpansionPackClass = expansion;
}

extern "C" {
void __fastcall Game_FreeSlot(void *slot);
extern Sprite *g_loadedSprites;
unsigned g_spriteAllocatedBytes;
extern const char g_spriteUnlinkCondition[] = "sprite";
extern const char g_spriteUnlinkFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteBuffersCondition[] = "sprite";
extern const char g_spriteBuffersFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteReleaseCondition[] = "sprite";
extern const char g_spriteReleaseFile[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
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

extern "C" void __fastcall Sprite_Release(Sprite *sprite) {
    if (!sprite)
        Game_Assert(376, g_spriteReleaseFile, g_spriteReleaseCondition);
    if (--sprite->referenceCount <= 0) {
        freeSpriteBuffers(sprite);
        unlinkAndFreeSprite(sprite);
    }
}

extern "C" void __fastcall Sprite_UnlinkAndFree(Sprite *sprite) {
    unlinkAndFreeSprite(sprite);
}

extern "C" void __fastcall Sprite_FreeBuffers(Sprite *sprite) {
    freeSpriteBuffers(sprite);
}

#include "save.h"

extern "C" {
Sprite *g_loadedSprites;
}

extern "C" void __fastcall Sprite_RegisterForSave() {
    for (Sprite *sprite = g_loadedSprites; sprite; sprite = sprite->next)
        Save_RegisterBlock(3, sprite, 0x2d, sizeof(Sprite));
}
