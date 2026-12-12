// GOG 2.1.0.46 DKREIGN.EXE [0x81e10, 0x81ee7) (215 bytes), Save.c
// Save_RegisterPathSearchPointers (@Save_RegisterPathSearchPointers@4)
//
// Registers all pointer slots inside the PathSearchStateRecord (tag 0x33) for
// save/load pointer fixup:
//   - openHeap (+0x04, tag 0x19)
//   - rowGeneration (+0x0c, tag 0x01)
//   - cellRows (+0x08, tag 0x01)
//   - activeUnit (+0x10, tag 0x20)
//   - traceState (+0x11a28, tag 0x2c)
//   - all 9 x 1000 UnitId entries in queues[0..8] (+0x54, stride 0x1f50),
//     calling UnitId_IsValid first when (g_saveFlags & 2) is set, then
//     registering entry->unit with tag 0x20
//   - revPath.head (+0x11a80, tag 0x2b) and revPath.tail (+0x11a84, tag 0x2b)

#include "path.h"
#include "unit_id.h"

struct SearchCell;
struct PathSearchHeap;

struct PathSearchQueue {
    UnitId entries[1000];
    int tail;
    int head;
    int count;
    int searchSteps;
};

struct PathSearchStateRecord {
    int searchType;                   // +0x00
    PathSearchHeap *openHeap;         // +0x04
    SearchCell **cellRows;            // +0x08
    unsigned char *rowGeneration;     // +0x0c
    SquadMember *activeUnit;          // +0x10
    unsigned char activeSearchRest[0x40]; // +0x14..+0x53
    PathSearchQueue queues[9];        // +0x54..+0x11a23
    int activeQueueIndex;             // +0x11a24
    void *traceState;                 // +0x11a28
    unsigned char traceStateRest[0x54]; // +0x11a2c..+0x11a7f
    Path revPath;                     // +0x11a80..+0x11a8b
    unsigned char traceSuffix[0x10];  // +0x11a8c..+0x11a9b
};

extern "C" {
extern unsigned g_saveFlags;
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250

void __fastcall Save_RegisterPathSearchPointers(PathSearchStateRecord *state) {
    Save_RegisterPointer(&state->openHeap, state->openHeap, 0x19);
    Save_RegisterPointer(&state->rowGeneration, state->rowGeneration, 0x01);
    Save_RegisterPointer(&state->cellRows, state->cellRows, 0x01);
    Save_RegisterPointer(&state->activeUnit, state->activeUnit, 0x20);
    Save_RegisterPointer(&state->traceState, state->traceState, 0x2c);

    for (int queueIndex = 0; queueIndex < 9; ++queueIndex) {
        for (int entryIndex = 0; entryIndex < 1000; ++entryIndex) {
            UnitId *entry = &state->queues[queueIndex].entries[entryIndex];
            if (g_saveFlags & 2) {
                UnitId_IsValid(entry);
            }
            Save_RegisterPointer(&entry->unit, entry->unit, 0x20);
        }
    }

    Save_RegisterPointer(&state->revPath.head, state->revPath.head, 0x2b);
    Save_RegisterPointer(&state->revPath.tail, state->revPath.tail, 0x2b);
}
}
