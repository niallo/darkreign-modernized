// GOG 2.1.0.46 DKREIGN.EXE, RVAs [0x165e0,0x1663a) and [0x16640,0x166ac).
// Provisional identities:
// - 0x165e0: caller 0x1815a passes scalar ECX (row), scalar EDX (col), and output pointer on stack [ebp+8].
// - 0x16640: caller 0x18136 passes scalar ECX and output EDX.
// Only the two observed 16-bit fields and eight-column stride are modeled.
extern "C" {
extern const char *g_errorFile;
extern int g_errorLine;
extern char effects_source_1c9198[];
extern char effects_bounds_1c91bc[];
void __cdecl Game_Error(int category, const char *format, ...);
struct EffectEntry { short result; unsigned short output; };
extern EffectEntry provisional_effect_pairs[][8];
extern EffectEntry effects_entries_347b90[][8];
int __fastcall provisional_sub_165e0(int row, int col, int *output)
{
    if (row >= 18) {
        g_errorFile = effects_source_1c9198;
        g_errorLine = 342;
        Game_Error(4, effects_bounds_1c91bc, row, 17);
    }
    *output = provisional_effect_pairs[row][col].output;
    return provisional_effect_pairs[row][col].result;
}
int __fastcall provisional_sub_16640(int index, int *output)
{
    int row = index / 8;
    if (row + 16 >= 18) {
        g_errorFile = effects_source_1c9198;
        g_errorLine = 342;
        Game_Error(4, effects_bounds_1c91bc, row + 16, 17);
    }
    *output = effects_entries_347b90[row][index % 8].output;
    return effects_entries_347b90[row][index % 8].result;
}
}
