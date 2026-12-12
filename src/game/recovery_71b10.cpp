/*
 * Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x71b10 (21 bytes).
 * Queue symbol: provisional_sub_71b10.
 * Reads AIL_ms_count() from Miles Sound System (mss32.dll), divides by 10
 * (centiseconds), and stores the result in *timestampOut.
 */

extern "C" __declspec(dllimport) int __stdcall AIL_ms_count(void);

extern "C" void __fastcall Timer_ResetCentiseconds(int* timestampOut) {
    *timestampOut = AIL_ms_count() / 10;
}
