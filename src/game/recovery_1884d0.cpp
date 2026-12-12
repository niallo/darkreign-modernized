// Retail RVA: 0x1884d0 (21 B), profile: vc42-squad
// Legacy binding: @provisional_sub_1884d0@0 -> @Tactics_ResetLaunchSelection@0

extern "C" {
extern int g_tacticsLaunchSelectionActive;
extern int g_tacticsLaunchDefaultsConfigured;

void __fastcall Tactics_ResetLaunchSelection() {
    g_tacticsLaunchSelectionActive = 1;
    g_tacticsLaunchDefaultsConfigured = 0;
}
}
