// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE .text RVA 0xc4170 (139 bytes).
// Queue provenance: provisional_sub_c4170 (Build.c line 964).
// Proposed semantic name: Build_UpdateResources (@Build_UpdateResources@4).
// Iterates over a building's 5 resource slots: for each slot with a positive
// generation rate whose current amount is below its maximum capacity, ensures
// the per-slot efficiency factor is initialized (defaulting -1 to 100) and
// adds (buildingRate(b) * slotFactor * resourceRate) / 10000 via
// Build_AdjustResource (RVA 0xc4340).

#include "building_full.h"
#include "retail_strings.h"

extern "C" {

extern const char g_buildAssertCondB[];      // RVA 0x1fac40: "b"
extern const char g_buildAssertSourcePath[]; // RVA 0x1fac44: "D:\\Dev\\Projects\\DarkReign\\Build.c"

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
int __fastcall buildingRate(Building *b);                                       // RVA 0xcae20
void __fastcall Build_AdjustResource(Building *b, int slot, int delta, int account); // RVA 0xc4340

void __fastcall Build_UpdateResources(Building *b) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            964,
            g_buildAssertSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildAssertCondB,
            "b");
    }

    int i;
    BuildingType *type = b->type;
    for (i = 0; i < 5; i++) {
        if (type->resources[i].rateFlag > 0 &&
            b->resources[i].amount < type->resources[i].unknown08[0]) {
            if (b->resources[i].timerState == -1) {
                b->resources[i].timerState = 100;
            }
            int delta = (buildingRate(b) * b->resources[i].timerState * type->resources[i].rateFlag) / 10000;
            Build_AdjustResource(b, i, delta, 0);
        }
    }
}

} // extern "C"
