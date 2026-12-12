// GOG 2.1.0.46 DKREIGN.EXE RVA 0x57270. All names inferred.
// Seemap.c is a TU clue; original function/type names remain unknown.
// Entry formerly bound as @provisional_sub_57270@4; semantic name is inferred.
// Semantic external aliases name each distinct retail diagnostic occurrence.
// DR_STR / DR_ASSERT_FILE_AT document independently checked retail text.
// BitmapBlock/Slot/State are local layout proposals, not original type names.
// Payload is 39*39 bytes; i386 default alignment makes sizeof(BitmapBlock)=0x604.
// Three slot padding bytes and the block's three tail padding bytes are retained.
// trailingStateWords have known zero-initialization but unknown later meaning.
#include <string.h>
#include "retail_strings.h"
struct BitmapBlock {
    BitmapBlock *next, *previous;
    unsigned int id, occupied;
    unsigned char cells[39][39];
};
struct BitmapSlot { BitmapBlock *block; unsigned char bit; };
struct BitmapState { BitmapSlot slots[2]; unsigned int trailingStateWords[4]; };
extern "C" {
extern BitmapBlock *seemap_head;
extern unsigned int seemap_serial, seemap_count;
extern const char g_bytemapAllocationCondition[], g_bytemapAllocationFile[];
extern const char g_bytemapBitAllocationFile[], g_bytemapBitAllocationError[];
extern const char *g_errorFile;
extern int g_errorLine;
extern void *__fastcall Game_Allocate(unsigned int);
extern void __fastcall Game_Assert(int, const char *, const char *);
extern void __cdecl Game_Error(int, const char *, ...);
void __fastcall provisional_sub_57270(BitmapState *state)
{
    BitmapSlot *slot = state->slots;
    for (int slotIndex = 0; slotIndex < 2; ++slotIndex, ++slot) {
        if (!seemap_head || seemap_head->occupied == 255) {
            BitmapBlock *block = (BitmapBlock *)Game_Allocate(sizeof(BitmapBlock));
            if (!block) DR_ASSERT_FILE_AT(38, g_bytemapAllocationFile, "D:\\Dev\\Projects\\DarkReign\\Seemap.c", g_bytemapAllocationCondition, "bytemap");
            memset(block, 0, sizeof(BitmapBlock));
            if (seemap_head) seemap_head->next = block;
            block->previous = seemap_head;
            block->next = 0;
            block->occupied = 0;
            block->id = seemap_serial;
            ++seemap_serial;
            seemap_head = block;
            ++seemap_count;
        }
        unsigned int occupied = seemap_head->occupied;
        unsigned int bit;
        for (bit = 1; bit <= 128; bit += bit) {
            if (!(bit & occupied)) {
                slot->block = seemap_head;
                slot->bit = (unsigned char)bit;
                for (int y = 0; y < 39; ++y)
                    for (int x = 0; x < 39; ++x)
                        seemap_head->cells[y][x] &= (unsigned char)~bit;
                seemap_head->occupied |= bit;
                goto next_slot;
            }
        }
        {
            g_errorFile = DR_STR(g_bytemapBitAllocationFile, "D:\\Dev\\Projects\\DarkReign\\Seemap.c");
            g_errorLine = 129;
            Game_Error(4, DR_STR(g_bytemapBitAllocationError, "Bytemap_Get: error allocating bit for *%08x = %08x, bits=%02x\n"), slot, slot->block, occupied);
        }
next_slot:;
    }
    state->trailingStateWords[0] = state->trailingStateWords[1] = state->trailingStateWords[2] = state->trailingStateWords[3] = 0;
}
}
void __fastcall Seemap_InitializeVisibility(BitmapState *state) {
    provisional_sub_57270(state);
}
