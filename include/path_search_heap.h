#ifndef DARKREIGN_PATH_SEARCH_HEAP_H
#define DARKREIGN_PATH_SEARCH_HEAP_H

#include "dr_types.h"
/*
 * Shared Pathsrch.c open-set binary heap and packed six-byte search-cell
 * definitions for GOG 2.1.0.46 DKREIGN.EXE.
 *
 * Evidence:
 *   - 0x7750 (@PathSearch_Push@8, Pathsrch.c): 1-based min-heap insert with
 *     clobber-and-invalidate overflow handling via 0x7890.
 *   - 0x7890 (@PathSearch_InvalidateDescendants@8, src/pathsrch_invalidate_rect.cpp):
 *     clears cell generation and removes/invalidates dependent open-heap entries.
 *   - 0x7aa0 (@PathSearch_HeapSiftDown@8, src/pathsrch_7aa0.cpp):
 *     sift-down on the 1-based open-set binary min-heap keyed by cell priority.
 *   - 0x7d90 (src/pathsrch_7d90.cpp): pathfinder main loop using the same heap
 *     and 6-byte cell stride (y row pointer + x * 6).
 *   - 0xa380 (@PathSearch_CheckOpenHeap@8, src/pathsrch_check_open_heap.cpp):
 *     min-heap invariant verifier.
 */

struct SearchHeap {
    unsigned count;
    unsigned capacity;
    unsigned *positions;
};

#pragma pack(push, 1)
struct SearchCell {
    unsigned char generation;
    unsigned short pathCost;
    unsigned short priority;
    unsigned char flags;
};
#pragma pack(pop)

DR_I386_SIZE_CHECK(darkreign_assert_search_cell_size, (sizeof(struct SearchCell) == 6));
DR_I386_SIZE_CHECK(darkreign_assert_search_heap_size, (sizeof(struct SearchHeap) == 12));

struct SquadMember;

#ifdef __cplusplus
extern "C" {
#endif

extern struct SearchCell **g_pathSearchRows;          /* RVA 0x0034f4e8 */
extern struct SquadMember *g_activeSearchUnit;        /* RVA 0x0034f4f0 */
extern const char g_pathSearchClobberMessage[];       /* RVA 0x001c38d4: "PQ_Put Clobbering for unit %d (team %d)" */

int __fastcall Debug_IsFlagEnabled(unsigned mask);                          /* RVA 0x00062350 */
int __fastcall PathSearch_Push(struct SearchHeap *heap, unsigned packed);   /* RVA 0x00007750 */
void __fastcall PathSearch_InvalidateDescendants(struct SearchHeap *heap,
                                                 unsigned coordinate);      /* RVA 0x00007890 */
void __fastcall PathSearch_HeapSiftDown(struct SearchHeap *heap,
                                        unsigned pos);                      /* RVA 0x00007aa0 */
int __fastcall PathSearch_CheckOpenHeap(struct SearchHeap *heap,
                                        unsigned index);                    /* RVA 0x0000a380 */

#ifdef __cplusplus
}
#endif

#endif /* DARKREIGN_PATH_SEARCH_HEAP_H */
