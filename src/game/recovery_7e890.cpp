// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE
// Target: RVA 0x7e890 (25 bytes), queue symbol provisional_sub_7e890

struct EndcondTypeCountParam {
    int reserved;
    int requiredCount;
    int typeId;
};

extern "C" {
int __fastcall Build_GetTeamTypeCount(int teamIndex, int typeId);
}

extern "C" int __fastcall Endcond_HasBuildingTypeCount(int teamIndex, const EndcondTypeCountParam *param) {
    return Build_GetTeamTypeCount(teamIndex, param->typeId) >= param->requiredCount;
}
