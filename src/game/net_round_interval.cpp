extern "C" {
int g_netRoundIntervalMs;

unsigned __fastcall Timer_GetRate() {
    return g_netRoundIntervalMs;
}
}
