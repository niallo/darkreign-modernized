// LP64 override for src/ap_transfer_primary_building.cpp (Ap_TransferPrimaryBuilding, RVA 0x36360).
// Uses canonical LP64 Building offsets (team @ 152, constructionOrdered @ 1160).

#include "building_id.h"
#include "retail_strings.h"

namespace {

struct ApBuildingView {
    unsigned char pad00[152];
    int team;                          // LP64: 152
    unsigned char pad156[1160 - 156];
    unsigned char constructionOrdered; // LP64: 1160
};

} // namespace

extern "C" {
extern int g_viewTeam;
extern const char oldCond[];
extern const char oldFile[];
extern const char newCond[];
extern const char newFile[];

void __fastcall Game_Assert(int line, const char *file, const char *cond);
void __fastcall Ap_AssignPrimaryBuilding(Building *building, int value, int force);
int __fastcall Build_IsAvailable(Building *building);
int __fastcall BuildQueue_PopNextForBuilding(Building *building);
void __fastcall Orders_QueueConstructUnit(int team, int unitType, Building *building);

void __fastcall Ap_TransferPrimaryBuilding(Building *oldPrimary, Building *newPrimary) {
    if (!oldPrimary) {
        DR_ASSERT_FILE_AT(454, oldFile, "D:\\Dev\\Projects\\DarkReign\\ap.c", oldCond, "oldprimary");
    }
    if (!newPrimary) {
        DR_ASSERT_FILE_AT(455, newFile, "D:\\Dev\\Projects\\DarkReign\\ap.c", newCond, "newprimary");
    }

    Ap_AssignPrimaryBuilding(newPrimary, 0, 1);

    ApBuildingView *view = reinterpret_cast<ApBuildingView *>(newPrimary);
    if (view->team == g_viewTeam && !view->constructionOrdered &&
        Build_IsAvailable(newPrimary)) {
        int nextUnitType = BuildQueue_PopNextForBuilding(newPrimary);
        if (nextUnitType != -1) {
            Orders_QueueConstructUnit(g_viewTeam, nextUnitType, newPrimary);
        }
    }
}
}
