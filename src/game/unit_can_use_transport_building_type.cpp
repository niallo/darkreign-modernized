// LP64 override for src/unit_can_use_transport_building_type.cpp.
// Uses canonical LP64 UnitType::buildingSrcDstCount and g_drLp64UnitSrcDst.

#include "unit.h"
#include "unit_type.h"

struct BuildingType;

extern "C" {
struct DrLp64SrcDstPair {
    void *srcDef;
    void *dstDef;
    int resource;
};
extern DrLp64SrcDstPair g_drLp64UnitSrcDst[256][20];

int __fastcall Unit_CanUseTransportBuildingType(
    SquadMember *unit, BuildingType *buildingType)
{
    if (!unit || !unit->type || unit->type->index < 0 || unit->type->index >= 256) {
        return 0;
    }
    int count = unit->type->buildingSrcDstCount;
    if (count > 20) count = 20;
    for (int i = 0; i < count; i++) {
        const DrLp64SrcDstPair &pair = g_drLp64UnitSrcDst[unit->type->index][i];
        if (pair.srcDef == buildingType || pair.dstDef == buildingType) {
            return 1;
        }
    }
    return 0;
}
}
