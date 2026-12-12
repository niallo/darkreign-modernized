// LP64 override for src/unit_find_offmap_by_id_and_team.cpp (Unit_FindOffMapByIdAndTeam).
// Uses canonical TeamData (team_data.h) and SquadMember (unit.h, teamNext @ 736).
#include "team_data.h"
#include "unit.h"

static inline SquadMember *offMapNext(SquadMember *unit) {
    return *reinterpret_cast<SquadMember **>(reinterpret_cast<unsigned char *>(unit) + 736);
}

extern "C" SquadMember *__fastcall Unit_FindOffMapByIdAndTeam(int unitId, int team) {
    int endTeam;
    if (team < 0 || team >= 9) {
        team = 0;
        endTeam = 8;
    } else {
        endTeam = team;
    }

    for (; team <= endTeam; ++team) {
        SquadMember *unit = *reinterpret_cast<SquadMember **>(g_teamData[team].unknownE0);
        while (unit) {
            if (unit->id == unitId) {
                return unit;
            }
            unit = offMapNext(unit);
        }
    }

    return 0;
}
