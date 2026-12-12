#include <string.h>
#include "team_data.h"

struct BuildTeamIterator {
    unsigned storage[16];
};

static inline void storePtr(unsigned *state, void *ptr) {
    memcpy(&state[4], &ptr, sizeof(void *));
}

static inline void *teamBuildingHead(unsigned team) {
    void *head = 0;
    memcpy(&head, g_teamData[team].unknownE0 + 48, sizeof(void *));
    return head;
}

extern "C" void __fastcall BuildTeamIterator_Start(
    BuildTeamIterator *iterator, int team, int relationshipMask) {
    enum { kindWord, teamWord, relationshipMaskWord, currentTeamWord };
    unsigned *state = iterator->storage;
    state[kindWord] = 2;
    state[teamWord] = team;
    state[relationshipMaskWord] = relationshipMask;

    if (!relationshipMask) {
        state[currentTeamWord] = team;
    } else {
        state[currentTeamWord] = 0;
        const int *relation = g_teamData[team].relationships;
        while (!(relationshipMask & *relation)) {
            ++relation;
            if (static_cast<int>(++state[currentTeamWord]) >= 9)
                break;
        }
        if (state[currentTeamWord] == 9) {
            storePtr(state, 0);
            return;
        }
    }

    void *head = teamBuildingHead(state[currentTeamWord]);
    storePtr(state, head);
    if (head)
        return;

    for (;;) {
        const int *relation = &g_teamData[team].relationships[state[currentTeamWord]];
        do {
            ++relation;
            if (static_cast<int>(++state[currentTeamWord]) >= 9 || !relationshipMask) {
                storePtr(state, 0);
                return;
            }
        } while (!(relationshipMask & *relation));

        head = teamBuildingHead(state[currentTeamWord]);
        storePtr(state, head);
        if (head)
            return;
    }
}
