// Clean-room recovery of 6 functions from GOG 2.1.0.46 DKREIGN.EXE under vc42-squad:
// - 0x4af70 (128 B): @AIBuild_ReserveArea@20
// - 0x66280 ( 89 B): @SaveBlock_FreeAllocatedBlocks@0
// - 0x6dfb0 (110 B): @Unitmisc_RemoveBuildingRefs@4
// - 0x81d70 ( 94 B): @Save_RegisterAipStruct@4
// - 0xa7400 (105 B): @OrdersSync_FormatInt@4 (queue provenance: provisional_sub_a7400)
// - 0xbdb20 (101 B): @IgiEvnt_InitButton@28

#include "igizone.h"
#include "retail_strings.h"

extern "C" {

// ---------------------------------------------------------------------------
// 0x4af70 (128 B): @AIBuild_ReserveArea@20
// ---------------------------------------------------------------------------
struct AIBuildReservationRect {
    short x1;
    short y1;
    short x2;
    short y2;
};

extern unsigned char g_buildReservationUsed[8][32];        // RVA 0x21ab88
extern AIBuildReservationRect g_buildReservations[8][32];  // RVA 0x21acd0

int __fastcall AIBuild_ReserveArea(int team, int x1, int y1, int x2, int y2) {
    int slot = 0;
    while (g_buildReservationUsed[team][slot] != 0 && slot < 32) {
        slot++;
    }
    if (slot < 32) {
        g_buildReservations[team][slot].x1 = (short)x1;
        g_buildReservations[team][slot].y1 = (short)y1;
        g_buildReservationUsed[team][slot] = 1;
        g_buildReservations[team][slot].x2 = (short)x2;
        g_buildReservations[team][slot].y2 = (short)y2;
        return slot;
    }
    return -1;
}

// ---------------------------------------------------------------------------
// 0x66280 (89 B): @SaveBlock_FreeAllocatedBlocks@0
// ---------------------------------------------------------------------------
struct SaveBlockAllocNode {
    void *data;
    int field04;
    int field08;
    SaveBlockAllocNode *next;
};

extern int g_trackedAllocationCount;                       // RVA 0x2356f4
extern SaveBlockAllocNode *g_dynamicAllocationHead;        // RVA 0x235700
extern SaveBlockAllocNode *g_dynamicAllocationTail;        // RVA 0x235704
void __fastcall Game_FreeSlot(void *slotPtr);              // RVA 0x262e0

void __fastcall SaveBlock_FreeAllocatedBlocks(void) {
    SaveBlockAllocNode *node;
    for (;;) {
        SaveBlockAllocNode *head = g_dynamicAllocationHead;
        SaveBlockAllocNode *popped;
        if (head != 0) {
            popped = head;
            g_dynamicAllocationHead = head->next;
            if (g_dynamicAllocationTail == popped) {
                g_dynamicAllocationTail = 0;
            }
            g_trackedAllocationCount--;
        } else {
            popped = 0;
        }
        node = popped;
        if (node == 0) {
            break;
        }
        Game_FreeSlot(&node->data);
        Game_FreeSlot(&node);
    }
}

// ---------------------------------------------------------------------------
// 0x6dfb0 (110 B): @Unitmisc_RemoveBuildingRefs@4
// ---------------------------------------------------------------------------
struct BuildQueueEntry {
    int bucket;
    int buildingId;
};

struct UnitBuildingRefView {
    unsigned char pad00[0x4c];
    int id;
};

extern int g_provisional_lineCount;                        // RVA 0x2441c0
extern int g_provisional_lineBuckets[];                    // RVA 0x2441c4
extern BuildQueueEntry g_buildQueueEntries[];              // RVA 0x2444e4

void __fastcall Unitmisc_RemoveBuildingRefs(UnitBuildingRefView *unit) {
    int i = 0;
    while (i < g_provisional_lineCount) {
        if (g_buildQueueEntries[i].buildingId == unit->id) {
            g_provisional_lineBuckets[g_buildQueueEntries[i].bucket]--;
            for (int j = i; j < g_provisional_lineCount - 1; j++) {
                g_buildQueueEntries[j].bucket = g_buildQueueEntries[j + 1].bucket;
                g_buildQueueEntries[j].buildingId = g_buildQueueEntries[j + 1].buildingId;
            }
            g_provisional_lineCount--;
        } else {
            i++;
        }
    }
}

// ---------------------------------------------------------------------------
// 0x81d70 (94 B): @Save_RegisterAipStruct@4
// ---------------------------------------------------------------------------
struct AipStructSaveView {
    unsigned char pad00[0x8c];
    void *headerPtr;
    void *listHead;
    void *listTail;
    unsigned char pad98[0xa00 - 0x98];
    void *entries[200];
};

void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250

void __fastcall Save_RegisterAipStruct(AipStructSaveView *aip) {
    Save_RegisterPointer(&aip->headerPtr, aip->headerPtr, 0x7f);
    for (int i = 0; i < 200; i++) {
        Save_RegisterPointer(&aip->entries[i], aip->entries[i], 0x24);
    }
    Save_RegisterPointer(&aip->listHead, aip->listHead, 3);
    Save_RegisterPointer(&aip->listTail, aip->listTail, 3);
}

// ---------------------------------------------------------------------------
// 0xa7400 (105 B): @OrdersSync_FormatInt@4 (provisional_sub_a7400)
// ---------------------------------------------------------------------------
extern char *g_ordersSyncFormatCursor;                     // RVA 0x3182c8

char *__fastcall OrdersSync_FormatInt(int value) {
    unsigned n;
    *g_ordersSyncFormatCursor = '\0';
    g_ordersSyncFormatCursor--;
    if (value < 0) {
        n = 0u - static_cast<unsigned>(value);
    } else {
        n = value;
    }
    do {
        *g_ordersSyncFormatCursor = (char)((n % 10) + '0');
        g_ordersSyncFormatCursor--;
        n /= 10;
    } while (n != 0);
    if (value < 0) {
        *g_ordersSyncFormatCursor = '-';
        g_ordersSyncFormatCursor--;
    }
    return g_ordersSyncFormatCursor + 1;
}

// ---------------------------------------------------------------------------
// 0xbdb20 (101 B): @IgiEvnt_InitButton@28
// ---------------------------------------------------------------------------
void __fastcall IgiEvnt_InitButton(
    int zd,
    unsigned long argument,
    unsigned short x,
    unsigned short y,
    unsigned short w,
    unsigned short h,
    unsigned short value) {
    IgiZone_Init(
        zd,
        0,
        x,
        y,
        (unsigned short)(x + w - 1),
        (unsigned short)(y + h - 1),
        value,
        argument);
    zones[zd].button.state = 0;
    zones[zd].button.selector = 3;
    zones[zd].button.active = 1;
}

} // extern "C"
