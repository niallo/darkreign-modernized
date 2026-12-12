/*
 * Recovery unit for retail RVA 0x1d9f0 (size 88 bytes).
 * Queue symbol: provisional_sub_1d9f0
 * Semantic name: Mapgrid_FindAnyObjectInRange
 */

extern "C" {
int __fastcall Mapgrid_FindUnitInRange(int x, int y, int range, void *filter);
int __fastcall Mapgrid_FindPrimaryBuildingInRange(int x, int y, int range, void *filter);
int __fastcall Mapgrid_FindSecondaryBuilding(int x, int y, int range, void *filter);
}

extern "C" int __fastcall Mapgrid_FindAnyObjectInRange(
    int x,
    int y,
    int range,
    void *filter) {
    if (Mapgrid_FindUnitInRange(x, y, range, filter) ||
        Mapgrid_FindPrimaryBuildingInRange(x, y, range, filter) ||
        Mapgrid_FindSecondaryBuilding(x, y, range, filter)) {
        return 1;
    }
    return 0;
}
