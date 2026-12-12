/*
 * Clock_HasIntervalElapsed
 * Retail RVA: 0x71ac0 (34 bytes), queue symbol: provisional_sub_71ac0
 * Samples AIL_ms_count() in 10 ms ticks and returns 1 if at least interval ticks
 * have elapsed since startTick, otherwise 0.
 */

extern "C" {
__declspec(dllimport) int __stdcall AIL_ms_count(void);
}

extern "C" int __fastcall Clock_HasIntervalElapsed(int startTick, int interval)
{
    int now = AIL_ms_count() / 10;
    return (now - startTick) >= interval;
}
