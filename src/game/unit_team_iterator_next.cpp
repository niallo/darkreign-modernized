#include "dr_types.h"
#include "team_data.h"
#include <string.h>

struct SquadMember;
struct UnitTeamIterator {
    unsigned storage[16];
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_unitIteratorKindCondition[] = "i->mode == IT_UNIT";
extern const char g_unitIteratorKindFile[] = "D:\\Dev\\Projects\\DarkReign\\Iterate.c";
}

static inline SquadMember *unitTeamSuccessor(const SquadMember *unit) {
    const unsigned char *record = reinterpret_cast<const unsigned char *>(unit);
    return *reinterpret_cast<SquadMember *const *>(record + 736);
}

static inline SquadMember *activeUnitHead(unsigned team, unsigned movement) {
    return (reinterpret_cast<SquadMember *const *>(g_teamData[team].unknownE0))[movement + 1];
}

static inline int unitTeamRelationship(unsigned team, unsigned other) {
    return g_teamData[team].relationships[other];
}

static inline SquadMember *loadCurrentUnit(const UnitTeamIterator *iterator) {
    SquadMember *unit = 0;
    memcpy(&unit, &iterator->storage[6], sizeof(unit));
    return unit;
}

static inline void storeCurrentUnit(UnitTeamIterator *iterator, SquadMember *unit) {
    memcpy(&iterator->storage[6], &unit, sizeof(unit));
}

extern "C" SquadMember *__fastcall UnitTeamIterator_Next(UnitTeamIterator *iterator) {
    enum {
        kindWord,
        teamWord,
        relationshipMaskWord,
        movementTypeWord,
        currentTeamWord,
        currentMovementTypeWord
    };

    if (iterator->storage[kindWord] != 0)
        Game_Assert(156, g_unitIteratorKindFile, g_unitIteratorKindCondition);

    SquadMember *unit = loadCurrentUnit(iterator);
    if (!unit)
        return 0;
    SquadMember *next = unitTeamSuccessor(unit);
    storeCurrentUnit(iterator, next);
    if (next)
        return unit;

    do {
        if (iterator->storage[movementTypeWord] == 6) {
            while (static_cast<int>(++iterator->storage[currentMovementTypeWord]) < 5) {
                next = activeUnitHead(
                    iterator->storage[currentTeamWord], iterator->storage[currentMovementTypeWord]);
                storeCurrentUnit(iterator, next);
                if (next)
                    return unit;
            }
            iterator->storage[currentMovementTypeWord] = 0;
        }
        do {
            if (static_cast<int>(++iterator->storage[currentTeamWord]) >= 9 || !iterator->storage[relationshipMaskWord]) {
                storeCurrentUnit(iterator, 0);
                return unit;
            }
        } while (!(unitTeamRelationship(iterator->storage[teamWord], iterator->storage[currentTeamWord])
                   & iterator->storage[relationshipMaskWord]));
        next = activeUnitHead(
            iterator->storage[currentTeamWord], iterator->storage[currentMovementTypeWord]);
        storeCurrentUnit(iterator, next);
    } while (!next);
    return unit;
}
