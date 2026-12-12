#include "building_full.h"
struct FogCoverage;

extern "C" void __fastcall Fog_ClearCoverage(FogCoverage *coverage);

extern "C" void __fastcall Fog_RemoveBuildingCoverage(Building *building) {
    Fog_ClearCoverage(reinterpret_cast<FogCoverage *>(&building->visibilityState));
}
