// LP64 override for src/ai_89690.cpp (Ai_ClearUnitBuilding, RVA 0x89690).
// Aligns isBuilding (+672) with LP64 SquadMember::isBuilding (i386 +0x200).
#include <stddef.h>

struct AiUnitBuildingState {
#ifdef DR_PORT_LP64
    unsigned char padding[672];
#else
    unsigned char padding[0x200];
#endif
    int isBuilding;
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiUnitBuildingState, isBuilding) == 672, "LP64 SquadMember::isBuilding");
#endif

extern "C" {

void __fastcall Ai_ClearUnitBuilding(AiUnitBuildingState *unit) {
    unit->isBuilding = 0;
}

} // extern "C"
