// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x705e0, 0x706c0) (224 bytes).
// Queue symbol: provisional_sub_705e0; retail source file: D:\Dev\Projects\DarkReign\Unitmisc.c.
// Clears positive cargo slots on a unit and, if idle on a paired building,
// locates the paired destination building and assigns transport.
// Uses pinned 32-bit VC4.2 object layout and fastcall ABI.
// Note: `lastCleared` is intentionally left uninitialized before the cargo loop
// to match retail's `[ebp-0x4]` load before `cmp eax, 5` under VC4.2.

#include "unit_type.h"
#include "retail_strings.h"
#include "unit.h"

struct PairBuilding {
    UnitType *type;
};

struct BuildingPair {
    UnitType *first;
    UnitType *second;
    int resource;
    unsigned char unknown0c[0x8c - 0x0c];
};

struct UnitCargoView {
    unsigned char unknownPrefix[0x40 - 0x1c];
    int cargo[5];
};

struct UnitTypePairStorage {
    unsigned char unknownPrefix[0x80];
    BuildingPair pairs[20];
};

static inline int *unitCargo(SquadMember *unit) {
    return reinterpret_cast<UnitCargoView *>(unit->unknown1c)->cargo;
}

static inline int buildingPairCount(UnitType *type) {
    return type->buildingSrcDstCount;
}

static inline BuildingPair *buildingPairs(UnitType *type) {
    return reinterpret_cast<UnitTypePairStorage *>(type->unknown1b8)->pairs;
}

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
PairBuilding *__fastcall Building_FindAtTile(int x, int y);
PairBuilding *__fastcall provisional_sub_6dcd0(SquadMember *unit, PairBuilding *building);
void __fastcall Unit_AssignTransport(SquadMember *unit, PairBuilding *building, PairBuilding *other);

extern const char g_pairFallbackUnitCondition[], g_pairFallbackUnitPath[];
extern const char g_pairFallbackBuildingCondition[], g_pairFallbackBuildingPath[];
}

static inline int isPairedBuilding(SquadMember *u, PairBuilding *b) {
    if (!u)
        DR_ASSERT_AT(1725, g_pairFallbackUnitPath, g_pairFallbackUnitCondition, "u");
    if (!b)
        DR_ASSERT_AT(1726, g_pairFallbackBuildingPath, g_pairFallbackBuildingCondition, "b");
    int count = buildingPairCount(u->type);
    if (count > 0) {
        int i = 0;
        BuildingPair *pair = buildingPairs(u->type);
        do {
            if (pair->first == b->type || pair->second == b->type)
                return 1;
            ++pair;
            ++i;
        } while (i < count);
    }
    return 0;
}

extern "C" void __fastcall Unit_ClearCargoAndResumeTransport(SquadMember *unit) {
    int lastCleared;
    int i = 0;
    do {
        if (unitCargo(unit)[i] > 0) {
            unitCargo(unit)[i] = 0;
            lastCleared = i;
        }
        ++i;
    } while (i < 5);
    if (lastCleared != 5) {
        PairBuilding *building = Building_FindAtTile(unit->x, unit->y);
        if (unit->order == 0 && building && isPairedBuilding(unit, building)) {
            PairBuilding *other = provisional_sub_6dcd0(unit, building);
            if (other) {
                Unit_AssignTransport(unit, building, other);
            }
        }
    }
}
