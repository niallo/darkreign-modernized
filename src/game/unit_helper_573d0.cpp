// GOG 2.1.0.46 DKREIGN.EXE RVA 0x573d0 (size 212 bytes). All names inferred.
// Seemap.c is a TU clue (lines 136-137); original function/type names remain unknown.
// Entry formerly queued as @p_573d0@4; semantic name Seemap_ReleaseVisibility is inferred
// as the companion to Seemap_InitializeVisibility (RVA 0x57270).
// BitmapBlock/BitmapSlot/BitmapState match src/seemap_initialize_visibility.cpp.
// DR_ASSERT_FILE_AT documents independently checked retail assertion strings.
#include "retail_strings.h"

struct BitmapBlock {
    BitmapBlock *next;
    BitmapBlock *previous;
    unsigned int id;
    unsigned int bits;
    unsigned char cells[39][39];
};

struct BitmapSlot {
    BitmapBlock *block;
    unsigned char bit;
};

struct BitmapState {
    BitmapSlot slots[2];
    unsigned int trailingStateWords[4];
};

extern BitmapBlock *seemap_head;
extern unsigned int seemap_count;

extern "C" const char g_seemapReleaseBytemapCondition[];
extern "C" const char g_seemapReleaseBytemapFile[];
extern "C" const char g_seemapReleaseBitmaskCondition[];
extern "C" const char g_seemapReleaseBitmaskFile[];

extern "C" void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern "C" void __fastcall Game_FreeSlot(void **slot);

extern "C" void __fastcall Seemap_ReleaseVisibility(BitmapState *state)
{
    for (int slotIndex = 0; slotIndex < 2; ++slotIndex) {
        unsigned int bitmask = state->slots[slotIndex].bit;
        BitmapBlock *bytemap = state->slots[slotIndex].block;
        if (!bytemap) {
            DR_ASSERT_FILE_AT(
                136,
                g_seemapReleaseBytemapFile,
                "D:\\Dev\\Projects\\DarkReign\\Seemap.c",
                g_seemapReleaseBytemapCondition,
                "bytemap"
            );
        }
        if (!(bytemap->bits & bitmask)) {
            DR_ASSERT_FILE_AT(
                137,
                g_seemapReleaseBitmaskFile,
                "D:\\Dev\\Projects\\DarkReign\\Seemap.c",
                g_seemapReleaseBitmaskCondition,
                "bytemap->bits & bitmask"
            );
        }
        bytemap->bits &= ~bitmask;
        if (bytemap->bits == 0) {
            BitmapBlock *toFree = bytemap;
            if (toFree->next) {
                toFree->next->previous = toFree->previous;
            } else {
                seemap_head = toFree->previous;
            }
            if (toFree->previous) {
                toFree->previous->next = toFree->next;
            }
            Game_FreeSlot((void **)&toFree);
            --seemap_count;
        } else if (bytemap->next) {
            bytemap->next->previous = bytemap->previous;
            if (bytemap->previous) {
                bytemap->previous->next = bytemap->next;
            }
            bytemap->previous = seemap_head;
            bytemap->next = 0;
            seemap_head->next = bytemap;
            seemap_head = bytemap;
        }
    }
}
