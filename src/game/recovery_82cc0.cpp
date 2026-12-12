// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x82cc0, 0x82cde) (30 bytes).
// Queue symbol: @provisional_82cc0@4.
// Semantic name: Save_RegisterUnitId (@Save_RegisterUnitId@4).
// Registers a UNITID (tag 0x21) record: when g_saveFlags bit 1 (0x2) is set,
// validates the UnitId via UnitId_IsValid, then registers its UNIT pointer (tag 0x20).

struct SaveUnitId {
    void *unit;   // +0x00: UNIT (0x20)
    int id;       // +0x04
};

extern "C" {
extern unsigned int g_saveFlags;                                       // RVA 0x318a3c
int __fastcall UnitId_IsValid(SaveUnitId *unitId);                     // RVA 0x260a0
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
}

extern "C" void __fastcall Save_RegisterUnitId(SaveUnitId *unitId)
{
    if ((g_saveFlags & 2) != 0) {
        UnitId_IsValid(unitId);
    }
    Save_RegisterPointer(&unitId->unit, unitId->unit, 0x20);
}
