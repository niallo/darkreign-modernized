// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE
// Target: RVA 0x71af0 (28 bytes), queue symbol provisional_sub_71af0

extern "C" {
__declspec(dllimport) int __stdcall AIL_ms_count(void);
}

extern "C" int __fastcall Timer_ComputeRemainingTicks(int baseTicks, int targetTicks) {
    int elapsedTicks = AIL_ms_count() / 10;
    return baseTicks + (targetTicks - elapsedTicks);
}
