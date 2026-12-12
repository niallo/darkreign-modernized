// LP64 override for src/recovered_8a010.cpp (provisional_sub_8a010).
// Replaces raw i386 byte offsets on AiSpecialForces, AiTeam, and SquadMember
// with proper typed structs matching ai_create_special_forces.cpp and unit.h.

#include "dr_types.h"
#include "linklist.h"
#include "unit.h"

struct AiSpecialForces {
    int id;
    LinkList units;
    int teamId;
    int areaWidth;
    int areaHeight;
    int areaX;
    int areaY;
};

struct AiTeamSfView {
    int reserved[2];
    LinkList units;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
SquadMember *__fastcall Unit_FindByIdAndTeam(int id, int flag);
void __fastcall AiParts_SubtractUnit(SquadMember *unit);
int __fastcall Random_NextLevelSeeded(int max);
void __fastcall Unit_MoveTo(SquadMember *unit, int x, int y);

extern AiTeamSfView **creditTeams;
extern void *g_aiSpecialForcesActive;
AiSpecialForces *g_aiCurrentSpecialForce = {};
extern int g_aiSpecialForceIterIndex;
extern int g_mapWidth;
extern int g_mapHeight;

extern const char provisional_str_1eca18[];
extern const char provisional_str_1eca1c[];
extern const char provisional_str_1eca3c[];
extern const char provisional_str_1eca44[];
extern const char provisional_str_1eca64[];
extern const char provisional_str_1eca70[];
extern const char provisional_str_1ecbc8[];
extern const char provisional_str_1ecbcc[];
extern const char provisional_str_1ecbec[];
extern const char provisional_str_1ecc04[];
extern const char g_aiSpecialForcesInitExpr[];
extern const char g_aiSpecialForcesInitAssertFile[];
extern const char g_aiSpecialForcesPtrExpr[];
extern const char g_aiSpecialForcesPtrAssertFile[];
}

static inline void begin_unit_iteration(AiSpecialForces *sf) {
    if (!sf)
        Game_Assert(0x798, provisional_str_1ecbcc, provisional_str_1ecbc8);
    g_aiCurrentSpecialForce = sf;
    g_aiSpecialForceIterIndex = 0;
}

static inline SquadMember *next_unit_in_group() {
    if (!g_aiCurrentSpecialForce)
        Game_Assert(0x7a3, provisional_str_1ecc04, provisional_str_1ecbec);
    if (static_cast<int>(g_aiCurrentSpecialForce->units.count) > g_aiSpecialForceIterIndex) {
        int id = static_cast<int>(reinterpret_cast<dr_iptr>(
            List_At(&g_aiCurrentSpecialForce->units, g_aiSpecialForceIterIndex++)));
        return Unit_FindByIdAndTeam(id, -1);
    }
    return 0;
}

static inline void attach_unit_to_sf(AiSpecialForces *sf, SquadMember *unit) {
    void *id = reinterpret_cast<void *>(static_cast<dr_iptr>(unit->id));
    if (!g_aiSpecialForcesActive)
        Game_Assert(0x6bb, g_aiSpecialForcesInitAssertFile, g_aiSpecialForcesInitExpr);
    if (!sf)
        Game_Assert(0x6bc, g_aiSpecialForcesPtrAssertFile, g_aiSpecialForcesPtrExpr);
    List_Prepend(&sf->units, id);
    if (sf->areaWidth != -1) {
        int x = Random_NextLevelSeeded(sf->areaWidth) + sf->areaX;
        int y = Random_NextLevelSeeded(sf->areaHeight) + sf->areaY;
        if (x < 1) x = 1;
        if (y < 1) y = 1;
        if (x >= g_mapWidth) x = g_mapWidth - 1;
        if (y >= g_mapHeight) y = g_mapHeight - 1;
        Unit_MoveTo(unit, x, y);
    }
}

extern "C" void __fastcall provisional_sub_8a010(AiSpecialForces *sf, UnitType *type, int number) {
    if (!sf)
        Game_Assert(0x61e, provisional_str_1eca1c, provisional_str_1eca18);
    if (!type)
        Game_Assert(0x61f, provisional_str_1eca44, provisional_str_1eca3c);
    if (number <= 0)
        Game_Assert(0x620, provisional_str_1eca70, provisional_str_1eca64);

    AiTeamSfView *team = creditTeams[sf->teamId];
    if (!team) return;

    begin_unit_iteration(sf);
    SquadMember *unit = next_unit_in_group();
    int count = 0;
    while (unit) {
        if (unit->type == type)
            ++count;
        unit = next_unit_in_group();
    }

    int remaining = (count < number) ? (number - count) : 0;

    int index = 0;
    while (remaining && index < static_cast<int>(team->units.count)) {
        SquadMember *item = static_cast<SquadMember *>(List_At(&team->units, index));
        if (item && !item->squad) {
            --remaining;
            AiParts_SubtractUnit(item);
            attach_unit_to_sf(sf, item);
        } else {
            ++index;
        }
    }

    index = 0;
    while (remaining && index < static_cast<int>(team->units.count)) {
        SquadMember *item = static_cast<SquadMember *>(List_At(&team->units, index));
        if (item) {
            --remaining;
            AiParts_SubtractUnit(item);
            attach_unit_to_sf(sf, item);
        } else {
            ++index;
        }
    }
}
