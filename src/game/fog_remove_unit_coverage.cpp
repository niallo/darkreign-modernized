#include "unit.h"

struct FogCoverage;
extern "C" void __fastcall Fog_ClearCoverage(FogCoverage *coverage);

extern "C" void __fastcall Fog_RemoveUnitCoverage(SquadMember *unit) {
    // The unit's embedded coverage descriptor starts at offset 0x13c.
    Fog_ClearCoverage(reinterpret_cast<FogCoverage *>(unit->fogCoverageStorage));
}
