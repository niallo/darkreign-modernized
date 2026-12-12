// Retail RVA 0xc65d0 (17 bytes), queue symbol: provisional_sub_c65d0

extern "C" {
void __fastcall Fog_RemoveBuildingCoverage(void *building);
void __fastcall Fog_AddBuildingCoverage(void *building);
}

extern "C" void __fastcall Fog_RefreshBuildingCoverage(void *building) {
    Fog_RemoveBuildingCoverage(building);
    Fog_AddBuildingCoverage(building);
}
