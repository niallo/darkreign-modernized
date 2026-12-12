// Provisional description only; original name is unestablished.
#include <stddef.h>
#include "team_data.h"
extern "C" {
extern unsigned char g_teamLockRelationships;
extern unsigned char g_suppressDisplayState;
extern const char g_teamSetFirstCondition[], g_teamSetFirstFile[];
extern const char g_teamSetSecondCondition[], g_teamSetSecondFile[];
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall Units_RefreshTeamRelations(int);
void __fastcall Build_RefreshTeamRelations(int);
}
inline void provisional_apply(int first, int second, int relationship) {
    if (first < 0 || first >= 9)
        Game_Assert(75, g_teamSetFirstFile, g_teamSetFirstCondition);
    if (second < 0 || second >= 9)
        Game_Assert(76, g_teamSetSecondFile, g_teamSetSecondCondition);
    if (second == first)
        relationship = 4;
    if (first >= 8 || second >= 8)
        relationship = 2;
    unsigned char *table = reinterpret_cast<unsigned char *>(&g_teamData);
    int index = first * (sizeof(TeamData) / sizeof(int)) + second;
    *reinterpret_cast<int *>(table + offsetof(TeamData, relationships) + index * sizeof(int)) = relationship;
    Units_RefreshTeamRelations(first);
    Units_RefreshTeamRelations(second);
    Build_RefreshTeamRelations(first);
    Build_RefreshTeamRelations(second);
}

extern "C" void __fastcall provisional_team_1bb0(int first, int second, int relationship) {
    if (g_teamLockRelationships && !g_suppressDisplayState)
        return;
    provisional_apply(first, second, relationship);
}
