#include "team_data.h"
#include <string.h>

struct SquadMember;
struct UnitTeamIterator {
    unsigned storage[16];
};

static inline SquadMember *activeUnitHead(unsigned team, unsigned movement) {
    return (reinterpret_cast<SquadMember *const *>(g_teamData[team].unknownE0))[movement + 1];
}

static inline void storeCurrentUnit(UnitTeamIterator *iterator, SquadMember *unit) {
    memcpy(&iterator->storage[6], &unit, sizeof(unit));
}

extern "C" void __fastcall UnitTeamIterator_Prime(UnitTeamIterator *iterator) {
    enum {
        teamWord = 1,
        relationshipMaskWord,
        movementTypeWord,
        currentTeamWord,
        currentMovementTypeWord
    };
    unsigned *state = iterator->storage;
    int relationshipMask = state[relationshipMaskWord];
    if (relationshipMask) {
        const int *relation = &g_teamData[state[teamWord]].relationships[state[currentTeamWord]];
        while (!(relationshipMask & *relation)) {
            ++relation;
            if (static_cast<int>(++state[currentTeamWord]) >= 9) {
                storeCurrentUnit(iterator, 0);
                return;
            }
        }
    }

    SquadMember *head = activeUnitHead(state[currentTeamWord], state[currentMovementTypeWord]);
    storeCurrentUnit(iterator, head);
    if (head)
        return;
    int movementType = state[movementTypeWord];
    for (;;) {
        if (movementType == 6) {
            while (static_cast<int>(++state[currentMovementTypeWord]) < 5) {
                head = activeUnitHead(state[currentTeamWord], state[currentMovementTypeWord]);
                storeCurrentUnit(iterator, head);
                if (head)
                    return;
            }
            state[currentMovementTypeWord] = 0;
        }
        do {
            if (static_cast<int>(++state[currentTeamWord]) >= 9 || !relationshipMask) {
                storeCurrentUnit(iterator, 0);
                return;
            }
        } while (!(relationshipMask & g_teamData[state[teamWord]].relationships[state[currentTeamWord]]));
        head = activeUnitHead(state[currentTeamWord], state[currentMovementTypeWord]);
        storeCurrentUnit(iterator, head);
        if (head)
            return;
    }
}
