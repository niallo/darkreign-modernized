/*
 * Recovery for GOG 2.1.0.46 DKREIGN.EXE RVA 0x4910 (25 bytes).
 * Queue symbol: provisional_sub_4910.
 * Checks whether no unit occupies the given tile coordinates.
 */

extern "C" void* __fastcall Unit_AtTile(int tileX, int tileY, int tileZ);

extern "C" int __fastcall Tile_HasNoUnit(int tileY, int tileZ, int tileX) {
    return Unit_AtTile(tileX, tileY, tileZ) == 0;
}
