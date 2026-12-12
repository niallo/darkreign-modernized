// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x82480, 0x824b5) (53 bytes).
// Former queue symbol: @provisional_82480@4.
// Dispatched from Save_RegisterRecord (RVA 0x8d250) for type tag 0x07
// (BUILDID) and called directly at RVAs 0x83b9f and 0x84839.
// Validates the building reference against its live id when save-flag bit 1
// (0x2) is set, clearing stale references before registering the pointer
// with save tag 0x08.

#include "building_id.h"

extern "C" {
extern unsigned g_saveFlags;
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
}

extern "C" void __fastcall SaveGet_BuildId(BuildId *ref) {
    if (g_saveFlags & 2) {
        if (ref->building != reinterpret_cast<Building *>(-1)) {
            if (!ref->building || ref->id != ref->building->id) {
                ref->id = -1;
                ref->building = 0;
            }
        }
    }
    Save_RegisterPointer(&ref->building, ref->building, 0x08);
}
