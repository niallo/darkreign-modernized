// Provisional Trail.c reconstruction for GOG 2.1.0.46 RVA 0x56550.
// Names and field types are descriptive aliases, not original identities.
extern void *__fastcall Game_Allocate(unsigned size);
extern void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char provisional_condition_1db5dc[];
extern const char provisional_path_1db5e0[];
struct ProvisionalTrailPair {
    void *first;
    void *second;
};
static inline void provisional_initialize(ProvisionalTrailPair *tp)
{
    if (!tp)
        Game_Assert(124, provisional_path_1db5e0, provisional_condition_1db5dc);
    tp->second = 0;
    tp->first = 0;
}
void __fastcall provisional_Trail_056550(ProvisionalTrailPair **slot)
{
    *slot = (ProvisionalTrailPair *)Game_Allocate(sizeof(ProvisionalTrailPair));
    provisional_initialize(*slot);
}

// GOG RVA 0x56520: out-of-line entry for the canonical Trail initializer.
extern "C" void __fastcall provisional_Trail_056520(ProvisionalTrailPair *record) {
    provisional_initialize(record);
}
