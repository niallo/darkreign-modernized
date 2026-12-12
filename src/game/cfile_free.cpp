// Provisional Cfile.c cleanup view; original names and full layout are unknown.
// GOG 2.1.0.46 DKREIGN.EXE RVA [0x32610,0x32667).
struct ProvisionalCfile {
    void *field_0;
    void *field_4;
    void *allocation;
};
extern "C" {
extern const char retail_source_path_001d16dc[];
extern const char retail_source_path_001d170c[];
extern const char provisional_condition_1d16d8[];
extern const char provisional_condition_1d1700[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall provisional_sub_32610(ProvisionalCfile *file) {
    if (!file)
        Game_Assert(31, retail_source_path_001d16dc, provisional_condition_1d16d8);
    if (!file->allocation)
        Game_Assert(32, retail_source_path_001d170c, provisional_condition_1d1700);
    Game_FreeSlot(&file->allocation);
    Game_FreeSlot(&file);
}
}
