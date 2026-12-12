/*
 * Recovery unit for GOG 2.1.0.46 DKREIGN.EXE RVA 0x829c0 (94 bytes).
 * Queue symbol: @provisional_829c0@4
 * Semantic name: Save_RegisterUnitGroup
 */

extern "C" {

extern int g_saveFlags;

void __fastcall Save_RegisterPointer(void *slot, void *target, int typeId);
int __fastcall UnitId_IsValid(void *entry);

struct SaveUnitSlot {
    void *unitPtr;
    int reserved04;
    int reserved08;
};

struct SaveUnitGroup {
    int reserved00;
    void *link04;
    int reserved08;
    void *link0c;
    void *link10;
    SaveUnitSlot slots[5];
};

void __fastcall Save_RegisterUnitGroup(SaveUnitGroup *group)
{
    SaveUnitSlot *slot;
    int count;

    Save_RegisterPointer(&group->link04, group->link04, 0x39);
    Save_RegisterPointer(&group->link0c, group->link0c, 0x39);
    Save_RegisterPointer(&group->link10, group->link10, 0x39);

    slot = group->slots;
    count = 5;
    do {
        if ((g_saveFlags & 2) != 0) {
            UnitId_IsValid(slot);
        }
        Save_RegisterPointer(slot, slot->unitPtr, 0x20);
        slot++;
        count--;
    } while (count != 0);
}

}
