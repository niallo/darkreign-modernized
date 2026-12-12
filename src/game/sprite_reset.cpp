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

struct PackClass;

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Game_FreeSlot(void *slot);
int __cdecl Game_Report(int level, const char *format, ...);

extern const char *g_reportFile;
extern int g_reportLine;

extern Sprite *g_loadedSprites;
extern unsigned g_spritePeakAllocatedBytes;
extern unsigned g_spriteAllocatedBytes;
extern unsigned g_spriteField1ceb94;
extern int g_spriteMaxHeight;
extern PackClass *g_spriteOriginalPackClass;
extern PackClass *g_spriteExpansionPackClass;

extern const char g_spriteCleanupFile[];
extern const char g_spriteCleanupLast[];
extern const char g_spriteCleanupFormat[];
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

static inline void releaseSprite(Sprite *sprite) {
    if (!sprite)
        Game_Assert(376, g_spriteReleaseFile, g_spriteReleaseCondition);
    if (--sprite->referenceCount <= 0) {
        freeSpriteBuffers(sprite);
        unlinkAndFreeSprite(sprite);
    }
}

extern "C" void __fastcall provisional_sub_229f0() {
    while (g_loadedSprites) {
        Sprite *next = g_loadedSprites->next;
        g_reportFile = g_spriteCleanupFile;
        g_reportLine = 75;
        Game_Report(2, g_spriteCleanupFormat, g_loadedSprites, g_loadedSprites->filename,
                    g_loadedSprites->referenceCount,
                    next ? next->filename : g_spriteCleanupLast);
        g_loadedSprites->referenceCount = 1;
        releaseSprite(g_loadedSprites);
        g_loadedSprites = next;
    }
    g_spritePeakAllocatedBytes = 0;
    g_spriteAllocatedBytes = 0;
    g_spriteField1ceb94 = 0;
    g_spriteMaxHeight = 0;
    g_spriteOriginalPackClass = 0;
    g_spriteExpansionPackClass = 0;
}
