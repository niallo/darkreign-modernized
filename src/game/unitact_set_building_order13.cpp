// LP64 override for src/unitact_set_building_order13.cpp (provisional_Unitact_c_routine_at_0xa0ee0).
// Matches LP64 ServiceUnit / SquadMember layout in port/overrides/unitact_installation_service.cpp.

#include "building_id.h"
#include "unit.h"

namespace {
struct ActPair { int x, y; };
struct ServiceSelfOrder {
    BuildId orderBuilding; // LP64: 120..135
    ActPair orderPosition; // LP64: 136..143
    int field70;           // LP64: 144..147
};
} // namespace

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_sub_64070(BuildId *, Building *);
void __fastcall Build_AddUnitToQueue(Building *, SquadMember *);
extern const char condition_1f6048[];
extern const char condition_1f6074[];
extern const char path_1f6050[];
extern const char path_1f6080[];
}

extern "C" void __fastcall provisional_Unitact_c_routine_at_0xa0ee0(SquadMember *unit, Building *building)
{
    unsigned char *raw = reinterpret_cast<unsigned char *>(unit);
    BuildId *container = reinterpret_cast<BuildId *>(raw + 40);
    if (BuildId_Get(container))
        return;
    if (!unit)
        Game_Assert(163, path_1f6050, condition_1f6048);
    if (!building)
        Game_Assert(164, path_1f6080, condition_1f6074);
    unit->order = 13;
    ServiceSelfOrder *svc = reinterpret_cast<ServiceSelfOrder *>(raw + 120);
    svc->orderPosition.x = unit->x;
    svc->orderPosition.y = unit->y;
    svc->field70 = 0;
    provisional_sub_64070(&svc->orderBuilding, building);
    Build_AddUnitToQueue(building, unit);
}
