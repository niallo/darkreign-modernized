// GOG 2.1.0.46 decoded RVA [0x57570, 0x575be).
// Provisional function name; original name, TU extent and parameter typedef unknown.
// Caller RVA 0x5bc72 forwards an integer result in ECX; no receiver layout assumed.
extern "C" {
extern int g_offensiveClasses;
extern int g_damageOffenseIndex[];
extern const char provisional_damage_offense_range[];
extern const char retail_source_path_001dbc1c[];
void __fastcall Game_Assert(int, const char *, const char *);

int __fastcall provisional_sub_57570(int offense)
{
    if (offense < 0 || offense >= 260)
        Game_Assert(74, retail_source_path_001dbc1c, provisional_damage_offense_range);
    if (g_damageOffenseIndex[offense] != -1)
        return -1;
    g_damageOffenseIndex[offense] = g_offensiveClasses;
    return g_offensiveClasses++;
}
}
