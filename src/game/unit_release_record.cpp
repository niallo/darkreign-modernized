// LP64 override for src/unit_release_record.cpp (provisional_Unitinit_c_routine_at_0x733b0).
// Uses canonical SquadMember (unit_full.h), TeamData (team_data.h), and LP64
// teamNext (736) / teamPrev (744) offsets.

#include "unit_full.h"
#include "unit_part.h"
#include "team_data.h"
#include <string.h>

struct ProvisionalNode { void *unknown00; SquadMember *unit; };

static inline SquadMember *&teamNext(SquadMember *u) {
    return *reinterpret_cast<SquadMember **>(reinterpret_cast<unsigned char *>(u) + 736);
}
static inline SquadMember *&teamPrev(SquadMember *u) {
    return *reinterpret_cast<SquadMember **>(reinterpret_cast<unsigned char *>(u) + 744);
}
static inline SquadMember **teamOffMapHead(unsigned team) {
    return reinterpret_cast<SquadMember **>(g_teamData[team].unknownE0);
}
static inline int &teamUnitCount(unsigned team) {
    return *reinterpret_cast<int *>(g_teamData[team].unknownE0 + 68);
}

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern const char p_1e757c[], p_1e7580[], g_unitTeamRemoveCondition[], g_unitTeamRemoveFile[];
extern const char g_unitTeamRemoveHeadCondition[], g_unitTeamRemoveHeadFile[], p_1e71ec[], p_1e71f0[];
extern SquadMember *free_units;
void __fastcall PhaseEffect_RemoveUnit(int);
void __fastcall Unit_RemoveFromTile(SquadMember *);
void *__fastcall p_64160(void *);
void __fastcall p_25fe0(void *);
void __fastcall p_1de0(int, int);
void __fastcall p_6fc20(int);
void __fastcall p_cd380(int);
void __fastcall provisional_Unitmisc_c_routine_at_0x6e560(SquadMember *);
void __fastcall provisional_sub_56590(void *);
void __fastcall Game_FreeSlot(void *);
void __fastcall Path_Clear(void *);
void __fastcall provisional_PathSearchCancel7120(SquadMember *);
void __fastcall Seemap_ReleaseVisibility(void *);
void __fastcall AI_UnitRemove(SquadMember *);
void __fastcall provisional_sub_68350(UnitPart *);

void __fastcall provisional_Unitinit_c_routine_at_0x733b0(SquadMember *u, int recycle) {
    if (!u) Game_Assert(955, p_1e7580, p_1e757c);
    if (u->flags & 8) PhaseEffect_RemoveUnit(u->id);
    if (u->flags & 2) {
        Unit_RemoveFromTile(u);
    }
    SquadMember **first = teamOffMapHead(u->teamIndex);
    if (!u) Game_Assert(63, g_unitTeamRemoveFile, g_unitTeamRemoveCondition);
    if (!*first) Game_Assert(64, g_unitTeamRemoveHeadFile, g_unitTeamRemoveHeadCondition);
    if (teamPrev(u))
        teamNext(teamPrev(u)) = teamNext(u);
    if (teamNext(u))
        teamPrev(teamNext(u)) = teamPrev(u);
    if (*first == u) *first = teamNext(u);
    teamNext(u) = 0;
    teamPrev(u) = 0;
    provisional_Unitmisc_c_routine_at_0x6e560(u);
    if (u->trail) {
        provisional_sub_56590(u->trail);
        Game_FreeSlot(&u->trail);
    }
    Path_Clear(reinterpret_cast<unsigned char *>(u) + 1024);
    provisional_PathSearchCancel7120(u);
    ProvisionalNode *child = 0;
    memcpy(&child, u->unknowne4 + (0xf8 - 0xe4), sizeof(child));
    if (child) {
        if (child->unit) provisional_Unitinit_c_routine_at_0x733b0(child->unit, 1);
        Game_FreeSlot(&child);
        memcpy(u->unknowne4 + (0xf8 - 0xe4), &child, sizeof(child));
    }
    Seemap_ReleaseVisibility(reinterpret_cast<unsigned char *>(u) + 416);
    AI_UnitRemove(u);
    --teamUnitCount(u->teamIndex);
    UnitPart *part = u->parts;
    while (part) {
        UnitPart *next = part->next;
        provisional_sub_68350(part);
        part = next;
    }
    if (recycle) {
        if (!u) Game_Assert(320, p_1e71f0, p_1e71ec);
        u->id = -1;
        teamNext(u) = free_units;
        free_units = u;
    }
}
}
