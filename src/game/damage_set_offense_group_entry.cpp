// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x57830, 0x5786f) (63 bytes).
// Source unit: Damage.c.
// Semantic symbol: @Damage_SetOffenseGroupEntry@20.
// Direct caller: RVA 0x5be22.
//
// Sets the damage table entry for all 10 offense classes belonging to
// offenseGroup by forwarding each (offenseGroup * 10 + i) to Damage_SetEntry.

extern "C" {
void __fastcall Damage_SetEntry(int defense, int offense, int percent,
                                int variation, int chance);
}

extern "C" void __fastcall Damage_SetOffenseGroupEntry(int defense, int offenseGroup,
                                                       int percent, int variation,
                                                       int chance) {
    for (int i = 0; i < 10; ++i) {
        Damage_SetEntry(defense, offenseGroup * 10 + i, percent, variation, chance);
    }
}
