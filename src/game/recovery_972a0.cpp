// Provenance: retail GOG 2.1.0.46 RVA 0x972a0 (114 bytes), queue symbol provisional_sub_972a0.
// One-time initialization of all squads in a manager's squad list: updates each squad's
// center and resets its cached member-count / tracking fields.

#include "linklist.h"
#include "squad.h"

struct SquadInitView {
    unsigned char unknown00[0x10];
    int memberCount;
    unsigned char unknown14[0x08];
    int assignedCountA;
    int assignedCountB;
    int initialCountA;
    int initialCountB;
    unsigned char unknown2c[0x14];
    int stateFlagA;
    int stateFlagB;
};

struct SquadManagerState {
    unsigned char unknown00[0x1c];
    LinkList squads;
    unsigned char unknown30[0xb4 - 0x30];
    int initialized;
};

extern "C" {
void *__fastcall List_At(LinkList *list, int index);

int __fastcall SquadManager_InitializeSquads(SquadManagerState *manager) {
    if (manager->initialized) {
        return 0;
    }

    for (int i = 0; i < manager->squads.count; ++i) {
        SquadInitView *squad = (SquadInitView *)List_At(&manager->squads, i);
        Squad_UpdateCenter((Squad *)squad);
        squad->assignedCountA = 0;
        squad->initialCountA = squad->memberCount;
        squad->assignedCountB = 0;
        squad->initialCountB = squad->memberCount;
        squad->stateFlagA = 0;
        squad->stateFlagB = 0;
    }

    manager->initialized = 1;
    return 1;
}
}
