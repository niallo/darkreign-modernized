#include <string.h>
#include "building_full.h"
#include "team_data.h"

struct BuildTeamIterator;

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_buildTeamIteratorKindCondition[] = "i->mode == IT_BUILDING";
extern const char g_buildTeamIteratorKindFile[] = "D:\\Dev\\Projects\\DarkReign\\Iterate.c";
extern const char g_buildTeamIteratorTeamCondition[] = "(i->bi.c_team < TEAM_MAXTEAMS) && (i->bi.c_team >= 0)";
extern const char g_buildTeamIteratorTeamFile[] = "D:\\Dev\\Projects\\DarkReign\\Iterate.c";
}

static inline Building *loadPtr(const unsigned *state) {
    Building *ptr = 0;
    memcpy(&ptr, &state[4], sizeof(Building *));
    return ptr;
}

static inline void storePtr(unsigned *state, Building *ptr) {
    memcpy(&state[4], &ptr, sizeof(Building *));
}

static inline Building *teamBuildingHead(unsigned team) {
    Building *head = 0;
    memcpy(&head, g_teamData[team].unknownE0 + 48, sizeof(Building *));
    return head;
}

extern "C" Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator) {
    enum { modeWord, teamWord, relationshipMaskWord, currentTeamWord };
    unsigned *state = reinterpret_cast<unsigned *>(iterator);
    if (state[modeWord] != 2)
        Game_Assert(733, g_buildTeamIteratorKindFile, g_buildTeamIteratorKindCondition);

    Building *current = loadPtr(state);
    if (!current)
        return 0;
    if (static_cast<int>(state[currentTeamWord]) >= 9 || static_cast<int>(state[currentTeamWord]) < 0)
        Game_Assert(741, g_buildTeamIteratorTeamFile, g_buildTeamIteratorTeamCondition);

    Building *next = current->nextTeam;
    storePtr(state, next);
    for (;;) {
        if (next)
            return current;
        do {
            if (static_cast<int>(++state[currentTeamWord]) >= 9 || !state[relationshipMaskWord]) {
                storePtr(state, 0);
                return current;
            }
        } while (!(g_teamData[state[teamWord]].relationships[state[currentTeamWord]]
                   & state[relationshipMaskWord]));
        next = teamBuildingHead(state[currentTeamWord]);
        storePtr(state, next);
    }
}
