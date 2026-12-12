// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x28770, 0x28796) (38 bytes)
// Provisional queue symbol: provisional_sub_28770
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller evidence:
// - Called by IgiEvnt_OnFundsZone (RVA 0xb50f0) with target team funds in ECX
//   and &g_igiDisplayedFunds in EDX to smoothly step the displayed value
//   toward the target value by (target - current) >> 4 (clamped to +/-1 when
//   the shifted step is zero).

extern "C" void __fastcall IgiDisp_StepDisplayedValue(int target, int *current)
{
    if (target != *current) {
        int delta = target - *current;
        int step = delta >> 4;
        if (step == 0) {
            step = (delta > 0) ? 1 : -1;
        }
        *current += step;
    }
}
