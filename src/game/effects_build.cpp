#include "dr_types.h"
#include "game_error.h"
#include "genllist.h"
#include <string.h>

// Layout views from the overlay registration at 0x163b0 and this consumer at 0x16750.
// Original struct/field names remain provisional.
struct OverlayEffectView {
    const char *spriteName;
    short width;
    short height;
    const unsigned char *cells;
};

struct BuildEffectView {
    unsigned char *bits;
    int firstX;
    int firstY;
    int minX;
    int minY;
    int maxX;
    int maxY;
    int width;
    int height;
};

extern "C" {
GenList *g_buildEffectList = {};
GenList *__fastcall GLL_Create();
void __fastcall provisional_sub_6ad60(GenList *);
int __fastcall GLL_Insert(GenList *, dr_iptr);
void *__fastcall Game_Allocate(unsigned);

extern const char effectsBuildFile408[];
extern const char effectsBuildFile421[];
extern const char effectsBuildAllocation[];
extern const char effectsBuildBitsAllocation[];
}

extern "C" BuildEffectView *__fastcall provisional_MakeBuildEffects(const OverlayEffectView *overlay)
{
    if (!g_buildEffectList)
        g_buildEffectList = GLL_Create();

    BuildEffectView *effect = static_cast<BuildEffectView *>(Game_Allocate(sizeof(BuildEffectView)));
    if (!effect) {
        g_errorFile = effectsBuildFile408;
        g_errorLine = 408;
        Game_Error(3, effectsBuildAllocation);
    }

    effect->width = overlay->width + 2;
    effect->height = overlay->height + 2;
    int pitch = (effect->width + 7) / 8;
    int byteCount = pitch * effect->height;
    effect->bits = static_cast<unsigned char *>(Game_Allocate(byteCount));
    if (!effect->bits) {
        g_errorFile = effectsBuildFile421;
        g_errorLine = 421;
        Game_Error(3, effectsBuildBitsAllocation);
    }
    memset(effect->bits, 0, byteCount);

    effect->firstX = -1;
    effect->firstY = -1;
    effect->minX = effect->width;
    int y = 0;
    effect->minY = effect->height;
    effect->maxX = -1;
    effect->maxY = -1;

    const unsigned char *cell = overlay->cells;
    for (; y < overlay->height; ++y) {
        for (int x = 0; x < overlay->width; ++x, cell += 2) {
            if (*cell != 31) {
                int maskY = y + 1;
                int maskX = x + 1;
                if (effect->firstX == -1) {
                    effect->firstX = maskX;
                    effect->firstY = maskY;
                }
                if (effect->minX > maskX)
                    effect->minX = maskX;
                if (effect->maxX < maskX)
                    effect->maxX = maskX;
                if (effect->minY > maskY)
                    effect->minY = maskY;
                if (effect->maxY < maskY)
                    effect->maxY = maskY;

                int rowsRemaining = 3;
                int rowOffset = (maskY - 1) * pitch;
                do {
                    for (int dx = -1; dx <= 1; ++dx) {
                        int bitX = maskX + dx;
                        unsigned char *column = effect->bits + bitX / 8;
                        unsigned char bit = static_cast<unsigned char>(1 << (bitX & 7));
                        column[rowOffset] |= bit;
                    }
                    rowOffset += pitch;
                } while (--rowsRemaining != 0);
            }
        }
    }

    if (effect->firstX != -1) {
        --effect->minX;
        ++effect->maxX;
        --effect->minY;
        ++effect->maxY;
        ++effect->maxX;
        ++effect->maxY;
    }

    provisional_sub_6ad60(g_buildEffectList);
    GLL_Insert(g_buildEffectList, reinterpret_cast<dr_iptr>(effect));
    return effect;
}
