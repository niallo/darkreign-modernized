// GOG RVA 0x71be0. Provisional name, return type and original TU remain unknown.
extern "C" __declspec(dllimport) unsigned long __stdcall AIL_ms_count(void);

void __fastcall miles_clock_spin_delay(unsigned long delay)
{
    unsigned long start = AIL_ms_count();
    while (AIL_ms_count() - start <= delay) {
    }
}
