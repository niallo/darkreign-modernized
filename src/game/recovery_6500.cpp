// Retail RVA: 0x6500 (size 62 B)
// Queue symbol: provisional_sub_6500

struct UnitMoveContext {
    void* unitType;
};

extern "C" int __fastcall Unit_CanEnterTile(UnitMoveContext* unit, int moveFlags, int layer, int tileX, int tileY);
extern "C" int __fastcall provisional_sub_6dcb0(void* unitType, int tileX, int tileY);

extern "C" int __fastcall Unit_CanMoveToTile(UnitMoveContext* unit, int moveFlags, int layer, int tileX, int tileY) {
    if (!Unit_CanEnterTile(unit, moveFlags, layer, tileX, tileY)) {
        return 0;
    }
    return provisional_sub_6dcb0(unit->unitType, tileX, tileY) == 0;
}
