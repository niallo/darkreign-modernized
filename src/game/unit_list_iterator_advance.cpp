#include "unit_id.h"

// Provisional prefix layouts, supported only by the accesses in this span.
struct provisional_Iterate_node {
    UnitId handle;
    provisional_Iterate_node *next;
};
struct provisional_Iterate_state {
    int mode;
    provisional_Iterate_node *current;
};

extern "C" {
extern const char provisional_condition_1e5924[];
extern const char provisional_path_1e593c[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);

SquadMember *__fastcall provisional_Iterate_06b7e0(provisional_Iterate_state *i)
{
    if (i->mode != 1)
        Game_Assert(229, provisional_path_1e593c, provisional_condition_1e5924);
    while (i->current) {
        SquadMember *unit = UnitId_GetUnit(&i->current->handle);
        // Reload current after the external call; do not cache its next link.
        i->current = i->current->next;
        if (unit)
            return unit;
    }
    return 0;
}
}
