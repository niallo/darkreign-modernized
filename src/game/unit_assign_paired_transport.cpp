// Semantic spelling of retained candidate; names inferred, not original symbols.
// Prior diagnosis: retail duplicates b->type into a second stack slot; no encoding trial.
// Uses pinned 32-bit VC4.2 object layout, alias analysis and fastcall ABI.
// Independent reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x6ef90,0x6f206).
// The direct-call extent stops at the RET at 0x6f1a0, but near branches at
// 0x6f0f1, 0x6f102 and 0x6f184 reach three return tails through 0x6f205.
// Names and record views are provisional; only observed fields are read.
#include "unit_type.h"
#include "retail_strings.h"
#include "unit.h"

struct PairBuilding {
    UnitType *type;
    unsigned char unknown04[0x70 - 4];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_112_0[68];
#endif
    int x, y;
};

struct BuildingPair {
    UnitType *first, *second;
    int resource;
    unsigned char unknown0c[0x8c - 0x0c];
};

struct Trail;

// Views of currently opaque shared-header storage only. Promotion to shared
// headers belongs to parent integration, outside this lane's file authority.
struct UnitOrderStorage { unsigned char unknownOrders[0x38]; Trail *trail; };
struct UnitTypePairStorage { unsigned char unknownPrefix[0x80]; BuildingPair pairs[20]; };

struct TrailPoint {
    int x, y;
};

extern "C" {
struct DrLp64SrcDstPair {
    UnitType *srcDef;
    UnitType *dstDef;
    int resource;
};
extern DrLp64SrcDstPair g_drLp64UnitSrcDst[256][20];
}

static inline int buildingPairCount(UnitType *type) {
    return type->buildingSrcDstCount;
}

static inline DrLp64SrcDstPair *buildingPairs(UnitType *type) {
    return g_drLp64UnitSrcDst[type->index];
}

static inline Trail *unitTrail(SquadMember *unit) {
    return unit->trail;
}

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall provisional_sub_56630(Trail *, int *, int *, int *, int *);
void *__fastcall provisional_Trail_GetTail(Trail *, int *, int *, int *, int *);
PairBuilding *__fastcall Building_FindAtTile(int x, int y);
PairBuilding *__fastcall provisional_sub_6dcd0(SquadMember *, PairBuilding *);
// Callee RETs 4; its return value is not consumed here.
void __fastcall Unit_AssignTransport(SquadMember *, PairBuilding *, PairBuilding *);

extern const char g_pairFallbackUnitCondition[], g_pairFallbackUnitPath[];
extern const char g_pairFallbackBuildingCondition[], g_pairFallbackBuildingPath[];
extern const char g_pairAssignUnitCondition[], g_pairAssignUnitPath[];
extern const char g_pairAssignBuildingCondition[], g_pairAssignBuildingPath[];
extern const char g_pairCountNonnegativeCondition[], g_pairCountNonnegativePath[];
extern const char g_pairCountLimitCondition[], g_pairCountLimitPath[];
}

// Inlined helper (assertion lines 1725 and 1726): is the building's type
// either member of one of the unit type's building pairs?
static inline int isPairedBuilding(SquadMember *u, PairBuilding *b) {
    if (!u)
        DR_ASSERT_AT(1725, g_pairFallbackUnitPath, g_pairFallbackUnitCondition, "u");
    if (!b)
        DR_ASSERT_AT(1726, g_pairFallbackBuildingPath, g_pairFallbackBuildingCondition, "b");
    for (int i = 0; i < buildingPairCount(u->type); ++i) {
        DrLp64SrcDstPair *pair = &buildingPairs(u->type)[i];
        if (pair->srcDef == b->type || pair->dstDef == b->type)
            return 1;
    }
    return 0;
}

extern "C" int __fastcall Unit_AssignPairedTransport(SquadMember *u, PairBuilding *b) {
    if (!u)
        DR_ASSERT_AT(1753, g_pairAssignUnitPath, g_pairAssignUnitCondition, "u");
    if (!b)
        DR_ASSERT_AT(1754, g_pairAssignBuildingPath, g_pairAssignBuildingCondition, "b");
    if (buildingPairCount(u->type) < 0)
        DR_ASSERT_AT(1755, g_pairCountNonnegativePath, g_pairCountNonnegativeCondition, "u->type->bldpairs.count >= 0");
    if (buildingPairCount(u->type) > 20)
        DR_ASSERT_AT(1756, g_pairCountLimitPath, g_pairCountLimitCondition, "u->type->bldpairs.count <= UNITTYPE_BLDPAIRS");

    UnitType *other = 0;
    TrailPoint head, tail;
    if (unitTrail(u) && provisional_sub_56630(unitTrail(u), 0, &head.x, &head.y, 0)
        && provisional_Trail_GetTail(unitTrail(u), 0, &tail.x, &tail.y, 0)) {
        UnitType *type = b->type;
        UnitType *endTypes[2];
        PairBuilding *ends[2];
        endTypes[0] = 0;
        endTypes[1] = 0;
        ends[0] = Building_FindAtTile(head.x, head.y);
        if (ends[0])
            endTypes[0] = ends[0]->type;
        ends[1] = Building_FindAtTile(tail.x, tail.y);
        if (ends[1])
            endTypes[1] = ends[1]->type;

        for (int i = 0; i < buildingPairCount(u->type); ++i) {
            DrLp64SrcDstPair *pair = &buildingPairs(u->type)[i];
            if (pair->srcDef == b->type)
                other = pair->dstDef;
            else if (pair->dstDef == b->type)
                other = pair->srcDef;
            if (other) {
                for (int end = 0; end < 2; ++end) {
                    if (type == endTypes[end] && ends[1 - end]) {
                        Unit_AssignTransport(u, b, ends[1 - end]);
                        return 1;
                    }
                    if (other == endTypes[end] && ends[end]) {
                        Unit_AssignTransport(u, b, ends[end]);
                        return 1;
                    }
                }
            }
        }
    }

    if (isPairedBuilding(u, b)) {
        PairBuilding *partner = provisional_sub_6dcd0(u, b);
        if (partner) {
            Unit_AssignTransport(u, b, partner);
            return 1;
        }
    }
    return 0;
}
