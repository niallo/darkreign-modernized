// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x16590, 0x165de) (78 bytes).
// Existing binding symbol: @Terrain_SetOffense@16.
// Writes a terrain offense (type, strength) pair into provisional_effect_pairs (RVA 0x347990)
// for either all 8 columns in the specified row (when column == -1) or a single (row, column) cell.

extern "C" {

struct TerrainOffenseEntry {
    short type;
    unsigned short strength;
};

extern TerrainOffenseEntry provisional_effect_pairs[][8];

void __fastcall Terrain_SetOffense(int row, int column, int type, int strength)
{
    if (column == -1) {
        for (int i = 0; i < 8; i++) {
            provisional_effect_pairs[row][i].type = (short)type;
            provisional_effect_pairs[row][i].strength = (unsigned short)strength;
        }
    } else {
        provisional_effect_pairs[row][column].type = (short)type;
        provisional_effect_pairs[row][column].strength = (unsigned short)strength;
    }
}

}
