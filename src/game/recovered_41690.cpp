#include "unit.h"
#include "map_element.h"
#include "team.h"

// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x41690,0x417f4).
// Names and aggregate ownership remain provisional. Only observed fields are used.
extern "C" {
extern const char condition_1d5788[], path_1d578c[], path_1d57b4[];
void __fastcall Game_Assert(int, const char *, const char *);
MapElement *__fastcall Line_MapElementAt(int, int, const char *, int);
SquadMember *__fastcall Building_FindAtTile(int, int);
}

static inline int provisional_category_check(SquadMember *u)
{
    // Integer address test preserves the retail assertion under pinned VC4.2.
    if (!(unsigned long)u) Game_Assert(426, path_1d578c, condition_1d5788);
    if ((u->flags & 2) && u->moveLevel == 1) {
        unsigned short category = Line_MapElementAt(u->x, u->y, path_1d57b4, 429)->words[6];
        category &= 0x3e0;
        category >>= 5;
        int promoted = category;
        if (promoted == 5 || promoted == 2) return 1;
    }
    return 0;
}

extern "C" int __fastcall provisional_Unitmove_c_routine_at_0x41690(SquadMember *first, SquadMember *second)
{
    #ifdef DR_PORT_LP64
    if (!*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(first->type) + 0x1c4)) return 0;
#else
    if (!*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(first->type) + 0x1b4)) return 0;
#endif
    if (!Team_HasMutualRelationship(second->teamIndex, first->teamIndex, 4)) return 0;
    if (provisional_category_check(first) && !second->motionState && !second->order) return 1;
    if (provisional_category_check(second) && !second->motionState && !second->order) return 1;
    SquadMember *found = Building_FindAtTile(first->x, first->y);
    if (found && first->order == 9) {
        int i = 0;
        #ifdef DR_PORT_LP64
        unsigned char *entry = reinterpret_cast<unsigned char *>(found->type) + 452;
#else
        unsigned char *entry = reinterpret_cast<unsigned char *>(found->type) + 0x184;
#endif
        for (; i < 5; ++i) {
            if (*reinterpret_cast<int *>(entry) > 0) break;
            entry += 0x20;
        }
        if (i != 5) return 1;
    }
    return 0;
}
