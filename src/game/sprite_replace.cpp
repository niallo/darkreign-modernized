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
void __fastcall Game_FreeSlot(void *slot);
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity);
extern Sprite *g_loadedSprites;
extern unsigned g_spriteAllocatedBytes;
extern const char g_spriteUnlinkCondition[], g_spriteUnlinkFile[];
extern const char g_spriteBuffersCondition[], g_spriteBuffersFile[];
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

static inline int matchesFrameLayout(const Sprite *first, const Sprite *second) {
    if (second->frameCount != first->frameCount || second->rotationCount != first->rotationCount ||
        second->entryCount != first->entryCount || second->sectionCount != first->sectionCount)
        return 0;
    for (int frame = 0; frame < first->frameCount; ++frame) {
        if (second->sectionIndex[frame] != first->sectionIndex[frame])
            return 0;
    }
    return 1;
}

extern "C" int __fastcall Sprite_Replace(Sprite *sprite, Sprite *replacement) {
    if (!matchesFrameLayout(sprite, replacement) || sprite->frameWidth != replacement->frameWidth ||
        sprite->frameHeight != replacement->frameHeight)
        return 0;

    freeSpriteBuffers(sprite);
    String_CopyBounded(sprite->filename, replacement->filename, sizeof(sprite->filename));
    sprite->frameCount = replacement->frameCount;
    sprite->rotationCount = replacement->rotationCount;
    sprite->frameWidth = replacement->frameWidth;
    sprite->frameHeight = replacement->frameHeight;
    sprite->entryCount = replacement->entryCount;
    sprite->sectionCount = replacement->sectionCount;
    sprite->frameIndex = replacement->frameIndex;
    sprite->sections = replacement->sections;
    sprite->sectionIndex = replacement->sectionIndex;
    sprite->entries = replacement->entries;
    sprite->frameData = replacement->frameData;
    sprite->offsets = replacement->offsets;
    sprite->allocatedBytes = replacement->allocatedBytes;
    unlinkAndFreeSprite(replacement);
    return 1;
}
