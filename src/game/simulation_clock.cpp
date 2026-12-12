extern "C" {

__declspec(dllimport) unsigned int __stdcall AIL_ms_count();

unsigned char __fastcall provisional_Clock_deadline_test_with_sampled_output_071b50(
    unsigned int previousSample,
    unsigned int deadline,
    unsigned int *sampledTime)
{
    unsigned int now = AIL_ms_count();
    if (sampledTime)
        *sampledTime = now;
    return (unsigned int)(now - previousSample) >= deadline;
}

}

extern "C" {
extern unsigned g_gameTick;
}

extern "C" unsigned __fastcall provisional_Shared_simulation_tick_getter_071b80(void) {
    return g_gameTick;
}
