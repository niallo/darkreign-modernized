// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x576f0, 0x5771c).
// Original name is unknown. Adjacent writers establish signed integer IDs.
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char damage_condition_576f0[];
extern const char damage_file_576f0[];
extern int g_damageOffenseIndex[];

int __fastcall provisional_Damage_0576f0(int offense)
{
    if (offense < 0 || offense >= 260)
        Game_Assert(136, damage_file_576f0, damage_condition_576f0);
    return g_damageOffenseIndex[offense];
}
}
