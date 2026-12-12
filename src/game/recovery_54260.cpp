// Retail RVA: 0x54260 (40 B, [0x54260, 0x54288))
// Profile: vc42-squad
// Queue symbol: provisional_sub_54260 -> @UnitIdList_ResolveForTeam@8

struct Unit;

struct UnitIdNode {
    Unit *unit;
    int unitId;
    UnitIdNode *next;
};

struct UnitIdList {
    int count;
    UnitIdNode *head;
};

extern "C" {
Unit * __fastcall Unit_FindByIdAndTeam(int unitId, int teamId);
void __fastcall UnitId_Set(UnitIdNode *node, Unit *unit);

void __fastcall UnitIdList_ResolveForTeam(UnitIdList *list, int teamId) {
    UnitIdNode *node = list->head;
    while (node != 0) {
        Unit *unit = Unit_FindByIdAndTeam(node->unitId, teamId);
        UnitId_Set(node, unit);
        node = node->next;
    }
}
}
