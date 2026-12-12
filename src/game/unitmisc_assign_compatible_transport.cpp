// LP64 override for src/unitmisc_assign_compatible_transport.cpp (Unit_AttachToSourceBuilding / 0x6eef0).
// Uses canonical UnitType, SquadMember, and g_drLp64UnitSrcDst.
#include "unit_full.h"
#include "unit_type.h"

extern "C" {
struct DrLp64SrcDstPair {
    void *srcDef;
    void *dstDef;
    int resource;
};
extern DrLp64SrcDstPair g_drLp64UnitSrcDst[256][20];
extern const char condition_1e66d0[], condition_1e66fc[];
extern const char g_pairFallbackUnitPath[], g_pairFallbackBuildingPath[];
void __fastcall Game_Assert(int, const char *, const char *);
void *__fastcall provisional_sub_6dcd0(SquadMember *, void *);
void __fastcall Unit_AssignTransport(SquadMember *, void *, void *);

int __fastcall provisional_Unitmisc_c_routine_at_0x6eef0(SquadMember *unit, void *other)
{
    if (!unit) Game_Assert(1725, g_pairFallbackUnitPath, condition_1e66d0);
    if (!other) Game_Assert(1726, g_pairFallbackBuildingPath, condition_1e66fc);
    UnitType *type = unit->type;
    if (!type) return 0;
    void *otherType = *reinterpret_cast<void *const *>(other);
    int tid = type->index;
    if (tid < 0 || tid >= 256) return 0;
    int count = type->buildingSrcDstCount;
    if (count > 20) count = 20;
    for (int i = 0; i < count; ++i) {
        if (g_drLp64UnitSrcDst[tid][i].srcDef == otherType ||
            g_drLp64UnitSrcDst[tid][i].dstDef == otherType) {
            void *result = provisional_sub_6dcd0(unit, other);
            if (result) {
                Unit_AssignTransport(unit, other, result);
                return 1;
            }
            break;
        }
    }
    return 0;
}
}
