// Retail RVA 0xa4d80 (17 bytes), queue symbol: provisional_sub_a4d80

extern "C" {
void __fastcall Unit_StopMotion(void *unit);
void __fastcall provisional_sub_a0d50(void *unit);
}

extern "C" void __fastcall Unit_StopAndResetAction(void *unit) {
    Unit_StopMotion(unit);
    provisional_sub_a0d50(unit);
}
