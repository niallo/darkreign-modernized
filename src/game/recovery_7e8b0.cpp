// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE
// Target: RVA 0x7e8b0 (24 bytes), queue symbol provisional_sub_7e8b0

struct EndcondCountParam {
    int reserved;
    int requiredCount;
};

extern "C" {
int __fastcall Build_GetTeamTypeCount(int teamIndex, int typeId);
}

extern "C" int __fastcall Endcond_HasBuildingType0Count(int teamIndex, const EndcondCountParam *param) {
    return Build_GetTeamTypeCount(teamIndex, 0) >= param->requiredCount;
}
