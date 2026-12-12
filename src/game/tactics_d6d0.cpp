// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0xd6d0, 0xd6de) (14 bytes), profile vc42-squad.
// Queue symbol: sub_d6d0 (already bound in config/bindings.json as @Game_SetSpeedPreset@4).
// Called from Igievnt.c cheat handler (RVA 0xbbcca with 0, RVA 0xbbd79 with 1)
// when no network session is active.
// Updates the per-frame update limit global at RVA 0x1c549c (previously referenced
// as provisional_slot_1c549c / tactics_slot_1c549c in tactics_e6f0.cpp and tactics_efe0.cpp):
// sets it to 2 when preset == 0, or 3 when preset != 0.

extern "C" {

extern int g_tacticsMaxUpdatesPerFrame; // .data RVA 0x1c549c

void __fastcall Game_SetSpeedPreset(int preset) {
    g_tacticsMaxUpdatesPerFrame = preset ? 3 : 2;
}

} // extern "C"
