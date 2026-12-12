// GOG 2.1.0.46 DKREIGN.EXE; VC4.2 pinned profile.
#include "overlay.h"
#include "ai_resource.h"
#include <string.h>

struct DListNode { DListNode *prev; DListNode *next; };
struct DListHeader { DListNode *head; DListNode *tail; };
struct TrackedAllocation { unsigned unknown[3]; TrackedAllocation *next; };
// Preserve existing linker identities while giving legacy declarations semantic source names.
#define g_fixedAllocationHead provisional_head_235708
#define AiTeam_AccumulateBuildingRequirements provisional_sub_78210
extern "C" {
void __fastcall PooledList_InsertRelative(void *, int, void *, DListHeader *);
void __fastcall Game_FreeSlot(void **);
extern TrackedAllocation *g_dynamicAllocationHead, *g_dynamicAllocationTail;
extern TrackedAllocation *g_fixedAllocationHead, *g_fixedAllocationTail;
extern int g_trackedAllocationCount;
void __fastcall NR_FreeMatrix(void *, int, int, int, int);
void __fastcall AiSquadPlan_Cleanup(AiResourceTeam *);
}

// RVA 0x64b60..0x64bc2; queue provisional_sub_64b60.
extern "C" void __fastcall PooledList_MoveRelative(void *item, int mode, void *anchor, DListHeader *list) {
    if (!item || !anchor || !list || anchor == item) return;
    if (item) {
        DListNode *node = (DListNode *)item - 1;
        if (node->next) node->next->prev = node->prev;
        if (node->prev) node->prev->next = node->next;
        if (list->head == node) list->head = node->next;
        if (list->tail == node) list->tail = node->prev;
    }
    PooledList_InsertRelative(item, mode, anchor, list);
}
// RVA 0x652c0..0x65302; queue provisional_sub_652c0.
extern "C" void AllocationTracker_FreeDynamicHead() {
    TrackedAllocation *allocation = g_dynamicAllocationHead;
    int wasTail = allocation == g_dynamicAllocationTail;
    g_dynamicAllocationHead = allocation->next;
    if (wasTail) g_dynamicAllocationTail = 0;
    --g_trackedAllocationCount;
    Game_FreeSlot((void **)&allocation);
}
// RVA 0x65350..0x65392; queue provisional_sub_65350.
extern "C" void AllocationTracker_FreeFixedHead() {
    TrackedAllocation *allocation = g_fixedAllocationHead;
    int wasTail = g_fixedAllocationTail == allocation;
    g_fixedAllocationHead = allocation->next;
    if (wasTail) g_fixedAllocationTail = 0;
    --g_trackedAllocationCount;
    Game_FreeSlot((void **)&allocation);
}

// EditBuffer layout independently corroborated by src/unit_71100.cpp.
struct EditBuffer {
    const char *text;
    unsigned short flags;
    unsigned short unknown06;
    unsigned maxLen, cursorPos, minPos;
    unsigned length;
};
// RVA 0x70bc0..0x70c10; queue provisional_sub_70bc0.
extern "C" void __fastcall EditBuffer_Initialize(EditBuffer *descriptor, const char *text,
    unsigned short flags, unsigned maxLen, unsigned cursorPos, unsigned minPos) {
    descriptor->text = text;
    if ((flags & 0x1000) && (flags & 0x2000)) flags &= 0xcfff;
    descriptor->flags = flags;
    descriptor->maxLen = maxLen;
    descriptor->cursorPos = cursorPos;
    descriptor->minPos = minPos;
    unsigned length = 0;
    const char *cursor = text + 1;
    if (*text) {
        do { ++length; } while (*cursor++);
    }
    descriptor->length = length;
}
// RVA 0x74ed0..0x74f2c; queue provisional_sub_74ed0.
extern "C" void OverlayType_ClearAll() {
    for (int index = 0; index < g_overlayTypeCount; ++index) {
        OverlayType *type = &g_overlayTypes[index];
        if (type->bitmap.pixels) Graph_FreeBitmap(&type->bitmap);
        HealthExplosions_Clear(&type->explosions);
    }
    g_overlayTypeCount = 0;
    memset(g_overlayCraterBySize, 0, 150 * sizeof(OverlayType *));
}
// RVA 0x77600..0x77699; queue provisional_sub_77600.
extern "C" void __fastcall AiTeam_FreeStrategicCells(AiResourceTeam *team) {
    for (int row = 0; row < team->rows; ++row) {
        for (int column = 0; column < team->cols; ++column) {
            AiResourceCell *cell = team->grid[row][column];
            Game_FreeSlot((void **)&cell);
        }
    }
    NR_FreeMatrix(team->grid, 0, team->rows - 1, 0, team->cols - 1);
    AiSquadPlan_Cleanup(team);
}
struct BuildTeamIterator { unsigned storage[16]; };
extern "C" {
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *, int, int);
void *__fastcall BuildTeamIterator_Next(BuildTeamIterator *);
void __fastcall AiTeam_AccumulateBuildingRequirements(void *, void *, AiResourceTeam *, int *, int *);
}
// RVA 0x784d0..0x78519; queue provisional_sub_784d0.
extern "C" int __fastcall AiTeam_SurveyBuildingRequirements(AiResourceTeam *team, void *context) {
    BuildTeamIterator iterator;
    int maximum = 0;
    int count = 0;
    BuildTeamIterator_Start(&iterator, 0, 7);
    void *building;
    while ((building = BuildTeamIterator_Next(&iterator)) != 0)
        AiTeam_AccumulateBuildingRequirements(context, building, team, &count, &maximum);
    return count;
}
