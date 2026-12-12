/*
 * Recovery unit for retail RVA 0xcaf30 (size 21 bytes).
 * Queue symbol: provisional_sub_caf30
 * Semantic name: Building_ScaleRatePercent
 * Profile: vc42-squad
 *
 * Calls buildingRate(building), multiplies by percent, and divides by 100.
 */

extern "C" int __fastcall buildingRate(void *building); // RVA 0xcae20 (@buildingRate@4)

extern "C" int __fastcall Building_ScaleRatePercent(void *building, int percent) {
    return (buildingRate(building) * percent) / 100;
}
