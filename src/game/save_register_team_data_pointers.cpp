#include "save.h"

// Retail RVA 0x83910 (148 bytes), formerly @provisional_83910@4.
// Registers all pointer fields of a TEAM_DATA record (save-type 0x28, 0x274 bytes).

struct SaveUnit;
struct SaveBuilding;
struct SaveUnitListElem;
struct SaveWaypoint;

struct SaveTrail {
    SaveWaypoint *head;
    SaveWaypoint *tail;
};

struct SaveTeamData {
    unsigned char pad00[0xe0];
    SaveUnit *dyingUnits;            // +0xe0 (0x20 UNIT)
    SaveUnit *unitLists[5];          // +0xe4..+0xf7 (0x20 UNIT)
    SaveBuilding *buildings;         // +0xf8 (0x08 BUILDING)
    unsigned char padFC[0x04];
    SaveUnitListElem *teamUnits;     // +0x100 (0x23 UNITLISTELEM)
    SaveUnitListElem *teamUnitsTail; // +0x104 (0x23 UNITLISTELEM)
    unsigned char pad108[0x18];
    SaveTrail trails[30];            // +0x120..+0x20f (0x26 WAYPOINT)
    unsigned char pad210[0x64];
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterTeamDataPointers(SaveTeamData *team) {
    int i;
    for (i = 0; i < 5; i++) {
        Save_RegisterPointer(&team->unitLists[i], team->unitLists[i], 0x20);
    }
    Save_RegisterPointer(&team->dyingUnits, team->dyingUnits, 0x20);
    Save_RegisterPointer(&team->buildings, team->buildings, 0x08);
    Save_RegisterPointer(&team->teamUnits, team->teamUnits, 0x23);
    Save_RegisterPointer(&team->teamUnitsTail, team->teamUnitsTail, 0x23);
    for (i = 0; i < 30; i++) {
        Save_RegisterPointer(&team->trails[i].head, team->trails[i].head, 0x26);
        Save_RegisterPointer(&team->trails[i].tail, team->trails[i].tail, 0x26);
    }
}
