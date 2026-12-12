#include <string.h>
#include "game_error.h"

struct PackClass;
struct PackmanFile;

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
    int allocatedBytes;
    int field14c;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
PackmanFile *__fastcall Packman_OpenFile(const char *path, const PackClass *packClass);
void __fastcall Packman_CloseFile(PackmanFile *file);
unsigned __fastcall Packman_ReadFile(void *destination, unsigned size, PackmanFile *file);
const char *__fastcall Packman_GetArchivePath(PackmanFile *file);
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity);
char *__fastcall String_AppendBounded(char *destination, const char *source, unsigned capacity);

extern int g_tacticsPostInitFlag;
extern PackClass *g_spriteOriginalPackClass;
extern PackClass *g_spriteExpansionPackClass;
extern Sprite *g_loadedSprites;
extern int g_spriteAllocatedBytes;
extern int g_spritePeakAllocatedBytes;
extern int g_spriteMaxHeight;

extern const char g_spriteLoadCacheSeparator[] = "\\";
extern const char g_spriteLoadError161File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError161Text[] = "Invalid sprite (id) [%s]";
extern const char g_spriteLoadRSPR[] = "RSPR";
extern const char g_spriteLoadSSPR[] = "SSPR";
extern const char g_spriteLoadLSPR[] = "LSPR";
extern const char g_spriteLoadError182File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError182Text[] = "Invalid sprite (caps) [%s]";
extern const char g_spriteLoadError198File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError198Text[] = "sprite [%s]";
extern const char g_spriteLoadNameSeparator[] = "\\";
extern const char g_spriteLoadError230File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError230Text[] = "sprite slide table [%s]";
extern const char g_spriteLoadError235File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError235Text[] = "Invalid sprite (indextbl) [%s]";
extern const char g_spriteLoadError242File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError242Text[] = "sprite info table [%s]";
extern const char g_spriteLoadError247File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError247Text[] = "Invalid sprite (infotbl) [%s]";
extern const char g_spriteLoadError254File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError254Text[] = "sprite frame section [%s]";
extern const char g_spriteLoadError259File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError259Text[] = "Invalid sprite (framesection) [%s]";
extern const char g_spriteLoadError266File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError266Text[] = "sprite map info [%s]";
extern const char g_spriteLoadError271File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError271Text[] = "Invalid sprite (mapinfotbl) [%s]";
extern const char g_spriteLoadError278File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError278Text[] = "Invalid sprite (nrrledata) [%s]";
extern const char g_spriteLoadError283File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError283Text[] = "sprite rle data [%s]";
extern const char g_spriteLoadError288File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError288Text[] = "Invalid sprite (rledata) [%s]";
extern const char g_spriteLoadError295File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError295Text[] = "Invalid sprite (nrhotspots) [%s]";
extern const char g_spriteLoadError303File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError303Text[] = "spritehotspot [%s]";
extern const char g_spriteLoadError308File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError308Text[] = "Invalid sprite (hotspots) [%s]";
extern const char g_spriteLoadError329File[] = "D:\\Dev\\Projects\\DarkReign\\Sprite.c";
extern const char g_spriteLoadError329Text[] = "Invalid sprite (unsupported version) [%s]";
}

extern "C" Sprite *__fastcall Sprite_Load(const char *filename, int unused1, int unused2) {
    char fullPath[0x104];
    int version;
    int usedExpansion = 0;
    int nrRleData;
    char magic[4];
    int nrHotspots;
    PackmanFile *file;
    int format = -1;
    Sprite *sprite;

    (void)unused1;
    (void)unused2;

    if (!g_tacticsPostInitFlag ||
        (file = Packman_OpenFile(filename, g_spriteExpansionPackClass)) == 0) {
        file = Packman_OpenFile(filename, g_spriteOriginalPackClass);
        if (!file)
            return 0;
    } else {
        usedExpansion = 1;
    }

    String_CopyBounded(fullPath, Packman_GetArchivePath(file), sizeof(fullPath));
    String_AppendBounded(fullPath, g_spriteLoadCacheSeparator, sizeof(fullPath));
    String_AppendBounded(fullPath, filename, sizeof(fullPath));

    for (sprite = g_loadedSprites; sprite; sprite = sprite->next) {
        if (_stricmp(fullPath, sprite->filename) == 0) {
            Packman_CloseFile(file);
            ++sprite->referenceCount;
            return sprite;
        }
    }

    if (Packman_ReadFile(magic, 4, file) != 4) {
        g_errorFile = g_spriteLoadError161File;
        g_errorLine = 161;
        Game_Error(4, g_spriteLoadError161Text, filename);
    }

    if (strncmp(magic, g_spriteLoadRSPR, 4) == 0) {
        format = 0;
    } else if (strncmp(magic, g_spriteLoadSSPR, 4) == 0) {
        format = 1;
    } else if (strncmp(magic, g_spriteLoadLSPR, 4) == 0) {
        format = 2;
    }

    if (format == -1) {
        g_errorFile = g_spriteLoadError182File;
        g_errorLine = 182;
        Game_Error(4, g_spriteLoadError182Text, filename);
    }

    Packman_ReadFile(&version, 4, file);
    switch (version) {
    case 0x210: {
        int size;

        sprite = static_cast<Sprite *>(Game_Allocate(sizeof(Sprite)));
        if (!sprite) {
            g_errorFile = g_spriteLoadError198File;
            g_errorLine = 198;
            Game_Error(3, g_spriteLoadError198Text, filename);
        }

        sprite->allocatedBytes = sizeof(Sprite);
        sprite->format = format;
        sprite->field14c = usedExpansion;
        String_CopyBounded(sprite->filename, Packman_GetArchivePath(file), sizeof(sprite->filename));
        String_AppendBounded(sprite->filename, g_spriteLoadNameSeparator, sizeof(sprite->filename));
        String_AppendBounded(sprite->filename, filename, sizeof(sprite->filename));
        sprite->referenceCount = 1;

        sprite->next = g_loadedSprites;
        sprite->previous = 0;
        if (g_loadedSprites)
            g_loadedSprites->previous = sprite;
        g_loadedSprites = sprite;

        Packman_ReadFile(&sprite->frameCount, 4, file);
        Packman_ReadFile(&sprite->rotationCount, 4, file);
        Packman_ReadFile(&sprite->frameWidth, 4, file);
        Packman_ReadFile(&sprite->frameHeight, 4, file);
        Packman_ReadFile(&sprite->entryCount, 4, file);
        Packman_ReadFile(&sprite->sectionCount, 4, file);

        size = sprite->rotationCount * sprite->frameCount * sizeof(int);
        sprite->frameIndex = static_cast<int *>(Game_Allocate(size));
        if (!sprite->frameIndex) {
            g_errorFile = g_spriteLoadError230File;
            g_errorLine = 230;
            Game_Error(3, g_spriteLoadError230Text, filename);
        }
        sprite->allocatedBytes += size;
        if (Packman_ReadFile(sprite->frameIndex, size, file) != static_cast<unsigned>(size)) {
            g_errorFile = g_spriteLoadError235File;
            g_errorLine = 235;
            Game_Error(4, g_spriteLoadError235Text, filename);
        }

        size = sprite->sectionCount * sizeof(SpriteSectionInfo);
        sprite->sections = static_cast<SpriteSectionInfo *>(Game_Allocate(size));
        if (!sprite->sections) {
            g_errorFile = g_spriteLoadError242File;
            g_errorLine = 242;
            Game_Error(3, g_spriteLoadError242Text, filename);
        }
        sprite->allocatedBytes += size;
        if (Packman_ReadFile(sprite->sections, size, file) != static_cast<unsigned>(size)) {
            g_errorFile = g_spriteLoadError247File;
            g_errorLine = 247;
            Game_Error(4, g_spriteLoadError247Text, filename);
        }

        size = sprite->frameCount * sizeof(int);
        sprite->sectionIndex = static_cast<int *>(Game_Allocate(size));
        if (!sprite->sectionIndex) {
            g_errorFile = g_spriteLoadError254File;
            g_errorLine = 254;
            Game_Error(3, g_spriteLoadError254Text, filename);
        }
        sprite->allocatedBytes += size;
        if (Packman_ReadFile(sprite->sectionIndex, size, file) != static_cast<unsigned>(size)) {
            g_errorFile = g_spriteLoadError259File;
            g_errorLine = 259;
            Game_Error(4, g_spriteLoadError259Text, filename);
        }

        size = sprite->entryCount * sizeof(SpriteFrameEntry);
        sprite->entries = static_cast<SpriteFrameEntry *>(Game_Allocate(size));
        if (!sprite->entries) {
            g_errorFile = g_spriteLoadError266File;
            g_errorLine = 266;
            Game_Error(3, g_spriteLoadError266Text, filename);
        }
        sprite->allocatedBytes += size;
        if (Packman_ReadFile(sprite->entries, size, file) != static_cast<unsigned>(size)) {
            g_errorFile = g_spriteLoadError271File;
            g_errorLine = 271;
            Game_Error(4, g_spriteLoadError271Text, filename);
        }

        Packman_ReadFile(&nrRleData, 4, file);
        if (nrRleData <= 0) {
            g_errorFile = g_spriteLoadError278File;
            g_errorLine = 278;
            Game_Error(4, g_spriteLoadError278Text, filename);
        }
        size = nrRleData;
        sprite->frameData = static_cast<unsigned char *>(Game_Allocate(size));
        if (!sprite->frameData) {
            g_errorFile = g_spriteLoadError283File;
            g_errorLine = 283;
            Game_Error(3, g_spriteLoadError283Text, filename);
        }
        sprite->allocatedBytes += size;
        if (Packman_ReadFile(sprite->frameData, size, file) != static_cast<unsigned>(size)) {
            g_errorFile = g_spriteLoadError288File;
            g_errorLine = 288;
            Game_Error(4, g_spriteLoadError288Text, filename);
        }

        Packman_ReadFile(&nrHotspots, 4, file);
        if (nrHotspots < 0) {
            g_errorFile = g_spriteLoadError295File;
            g_errorLine = 295;
            Game_Error(4, g_spriteLoadError295Text, filename);
        }
        if (nrHotspots > 0) {
            size = nrHotspots * sizeof(SpriteFrameOffsets);
            sprite->offsets = static_cast<SpriteFrameOffsets *>(Game_Allocate(size));
            if (!sprite->offsets) {
                g_errorFile = g_spriteLoadError303File;
                g_errorLine = 303;
                Game_Error(3, g_spriteLoadError303Text, filename);
            }
            sprite->allocatedBytes += size;
            if (Packman_ReadFile(sprite->offsets, size, file) != static_cast<unsigned>(size)) {
                g_errorFile = g_spriteLoadError308File;
                g_errorLine = 308;
                Game_Error(4, g_spriteLoadError308Text, filename);
            }
        } else {
            sprite->offsets = 0;
        }

        g_spriteAllocatedBytes += sprite->allocatedBytes;
        g_spritePeakAllocatedBytes = (g_spriteAllocatedBytes > g_spritePeakAllocatedBytes)
            ? g_spriteAllocatedBytes
            : g_spritePeakAllocatedBytes;
        g_spriteMaxHeight = (sprite->frameHeight > g_spriteMaxHeight)
            ? sprite->frameHeight
            : g_spriteMaxHeight;
        break;
    }
    default:
        g_errorFile = g_spriteLoadError329File;
        g_errorLine = 329;
        Game_Error(4, g_spriteLoadError329Text, filename);
        break;
    }

    Packman_CloseFile(file);
    return sprite;
}
