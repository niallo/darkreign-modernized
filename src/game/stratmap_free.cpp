// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x25750,0x257a3).
// Provisional free fastcall spelling: ECX input and plain RET do not distinguish
// a free function from a method. Original name, full layout and TU are unknown.
// Nine leading pointer slots are supported by the indexed retail accesses and
// the adjacent allocator/serialization evidence. Their pointee type is unknown.
struct StratmapView25750 { void *slots[9]; };
extern "C" {
extern const char stratmapCondition84[];
extern const char retail_source_path_001cf51c[];
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall Game_FreeSlot(void *);
void __fastcall provisional_Ai_team_c_routine_at_0x77960(void *);
void __fastcall provisional_sub_25750(StratmapView25750 *map)
{
    if (!map)
        Game_Assert(84, retail_source_path_001cf51c, stratmapCondition84);
    for (int i = 0; i < 9; ++i) {
        if (map->slots[i]) {
            provisional_Ai_team_c_routine_at_0x77960(map->slots[i]);
            map->slots[i] = 0;
        }
    }
    Game_FreeSlot(&map);
}
}
