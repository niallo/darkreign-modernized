// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xaec30, 0xaec3b).
// Semantic callback name from the canonical options/slider owner. Historical
// aliases f_aec30 and cb_aec30 identify this same entry, not original spelling.
// IgiZone_SetSliderValue loads CX before its indirect call at RVA 0xb28c1.
// Widen the unsigned slider value before the canonical signed-int setter;
// VC4.2 /O2 /Gr emits the observed zero extension and tail jump.
extern "C" {
void __fastcall Sound_SetCdVolume(int volume);

void __fastcall IgiEvnt_ApplyCdVol(unsigned short volume) {
    Sound_SetCdVolume(volume);
}
}
