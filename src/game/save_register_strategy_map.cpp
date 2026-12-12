// GOG 2.1.0.46 DKREIGN.EXE [0x811f0, 0x81210) (32 bytes).
// Existing binding / queue symbol: @Save_RegisterStrategyMap@4.
// Registers all 9 AI team record pointer slots in an AiStrategyMap with save
// tag 0x89 via Save_RegisterPointer (RVA 0x8e250).

struct AiSaveTeamRecord;

struct AiStrategyMap {
    AiSaveTeamRecord *teams[9]; // +0x00..+0x20
};

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
}

extern "C" void __fastcall Save_RegisterStrategyMap(AiStrategyMap *map) {
    for (int i = 0; i < 9; ++i) {
        Save_RegisterPointer(&map->teams[i], map->teams[i], 0x89);
    }
}
