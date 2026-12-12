// LP64 override for src/recovery_583c0.cpp (AiParts_AddUnit).
// SquadMember::teamIndex is at LP64 offset 24 (i386: 0x10).

struct ListHead {
    void *head;
    void *tail;
};

struct AiTeamParts {
    int reserved[2];
    ListHead unitList;
};

struct UnitStub {
#ifdef DR_PORT_LP64
    unsigned char pad00[24];
#else
    unsigned char pad00[0x10];
#endif
    unsigned char teamIndex;
};

extern "C" {
extern AiTeamParts **creditTeams;
void __fastcall List_Prepend(ListHead *list, void *item);

void __fastcall AiParts_AddUnit(UnitStub *unit) {
    List_Prepend(&creditTeams[unit->teamIndex]->unitList, unit);
}
}
