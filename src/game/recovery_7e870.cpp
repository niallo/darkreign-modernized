// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE
// Target: RVA 0x7e870 (27 bytes), queue symbol provisional_sub_7e870

struct EndcondCountParam {
    int reserved;
    int requiredCount;
};

extern "C" {
int __fastcall Build_GetTeamTypeCount(int teamIndex, int typeId);
}

extern "C" int __fastcall Endcond_HasBuildingType1Count(int teamIndex, const EndcondCountParam *param) {
    return Build_GetTeamTypeCount(teamIndex, 1) >= param->requiredCount;
}
