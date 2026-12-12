// GOG 2.1.0.46 DKREIGN.EXE; vc42-squad. Names describe observed effects.
#include <string.h>
#include "save_type_descriptor.h"
#include "graph.h"
#include "unit_state.h"
extern "C" {
extern unsigned g_saveFlags;
void __fastcall Game_FreeSlot(void *slot);
void __cdecl Raster_Horizontal(unsigned char *, unsigned, unsigned char);
void __cdecl Raster_Vertical(unsigned char *, int, int, unsigned char);

// RVA 0x8e9d0, queue provisional_sub_8e9d0. Counts start at
// descriptor base +8 (0x1ed748); 154 entries end at 0x1ee0e8.
void __fastcall Save_ResetTypeCounts() {
    for (int i = 0; i < 154; ++i) {
        g_saveTypeDescriptors[i].counts[0] = 0;
        g_saveTypeDescriptors[i].counts[1] = 0;
    }
    g_saveFlags |= 2; g_saveFlags &= ~4u; g_saveFlags &= ~8u;
}
// Shifted array allocation release adapters. The unused trailing arguments
// retain the retail fastcall cleanup; no element is read before freeing.
// Queue provenance: provisional_sub_94ed0, _94ef0, _94f30, _94f50,
// _951c0, _95270 respectively. Element names reflect stride only.
void __fastcall Array_FreeWordRows(unsigned *base, int first, int unused) {
    void *allocation = base + first; Game_FreeSlot(&allocation);
}
void __fastcall Array_FreeByteRows(unsigned char *base, int first, int unused) {
    void *allocation = base + first; Game_FreeSlot(&allocation);
}
void __fastcall Array_FreeWordVector(unsigned *base, int first, int unused) {
    void *allocation = base + first; Game_FreeSlot(&allocation);
}
struct ArrayDoubleWord { unsigned words[2]; };
void __fastcall Array_FreeDoubleWordVector(ArrayDoubleWord *base, int first, int unused) {
    void *allocation = base + first; Game_FreeSlot(&allocation);
}
void __fastcall Array_FreeWordVolume(unsigned *base, int first, int unusedA, int unusedB, int unusedC) {
    void *allocation = base + first; Game_FreeSlot(&allocation);
}
void __fastcall Array_FreeWordPlanes(unsigned *base, int first, int unusedA, int unusedB, int unusedC) {
    void *allocation = base + first; Game_FreeSlot(&allocation);
}
// RVA 0x95360, queue provisional_sub_95360. Unsigned byte comparisons.
int __fastcall Key_IsPrintableAscii(unsigned char character) {
    if (character < 32 || character > 126) return 0;
    return 1;
}
// RVA 0x97770, queue provisional_sub_97770. Partial private views only:
// adjacent producer updates completed amounts +0x48/+0x4c. Original
// class and resource names remain unknown; no storage ownership is defined.
struct WorkProgress {
    unsigned char unknownPrefix[0x48];
    int completedFirst, completedSecond;
    unsigned char unknownMiddle[8];
    int requiredFirst, requiredSecond;
};
struct WorkProgressEntry { void *unknownOwner; void *unknownItem; WorkProgress *progress; };
int __fastcall WorkProgress_IsIncomplete(void *unused, WorkProgressEntry *entry) {
    WorkProgress *progress = entry->progress;
    if (progress->requiredFirst > progress->completedFirst ||
        progress->requiredSecond > progress->completedSecond) return 1;
    return 0;
}
// RVAs 0x9d290/0x9d2d0, queue provisional_sub_9d290/_9d2d0.
// ECX bitmap; EDX unused; five stack words; inclusive endpoint range.
void __fastcall Graph_DrawHorizontalRange(GraphBitmap *bitmap, int unused, int unusedStack,
                                        int left, int right, int row, unsigned char color) {
    if (right < left) { int temporary = right; right = left; left = temporary; }
    Raster_Horizontal(bitmap->pixels + bitmap->width * row + left, right-left+1, color);
}
void __fastcall Graph_DrawVerticalRange(GraphBitmap *bitmap, int unused, int unusedStack,
                                      int column, int top, int bottom, unsigned char color) {
    if (bottom < top) { int temporary = bottom; bottom = top; top = temporary; }
    Raster_Vertical(bitmap->pixels + bitmap->width * top + column, bitmap->width, bottom-top+1, color);
}
// RVA 0xa5120, queue provisional_sub_a5120. Pending 56-byte order at
// +0x90 lies inside the shared unknown70 storage. Copy into current +0x58;
// clear pending tag; order 18 overrides active behavior from destinationX.
// memcpy is nonoverlapping (adjacent 56-byte records), pinned VC4.2 intrinsic.
void __fastcall Unit_ActivatePendingOrder(Unit *unit) {
    memcpy(&unit->order, unit->pendingOrder, sizeof(unit->pendingOrder));
    memset(unit->pendingOrder, 0, sizeof(unit->order));
    if (unit->order == 18) {
        unit->activeTenacity = 2;
        unit->activeAutonomy = unit->destinationX;
    }
}
}
