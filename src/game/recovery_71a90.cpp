/*
 * Clock_ConsumeInterval
 * Retail RVA: 0x71a90 (45 bytes), queue symbol: provisional_sub_71a90
 * Samples AIL_ms_count() in 10 ms ticks; if at least interval ticks have elapsed
 * since *lastTick, updates *lastTick and returns 1, otherwise returns 0.
 */

extern "C" {
__declspec(dllimport) int __stdcall AIL_ms_count(void);
}

extern "C" int __fastcall Clock_ConsumeInterval(int* lastTick, int interval)
{
    int now = AIL_ms_count() / 10;
    if (now - *lastTick >= interval) {
        *lastTick = now;
        return 1;
    }
    return 0;
}
