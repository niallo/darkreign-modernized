// Retail queries the container before asserting the unit pointer. Preserve
// that access order under the pinned VC4.2 profile.
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA a0f70..a0ff3.
// Provisional ABI: callers cfdc8/cfdda/cfe7e supply ECX=first,
// EDX=second, with no stack arguments; terminal RET has no cleanup.
// Free __fastcall models that evidence without inventing a class identity.
// All names and source-level types are provisional. Field operations observed
// here are 32-bit; no claim is made about full owner size or original types.
namespace {
struct Pair { unsigned long first, second; };
struct State {
    unsigned long unknown_00[7];
    unsigned long container_1c;
    unsigned long unknown_20[14];
    unsigned long action_58, unknown_5c;
    unsigned long reference_60[2];
    Pair pair_68;
    unsigned long clear_70;
    unsigned long unknown_74[46];
    Pair pair_12c;
};
} // Private observed record views.
extern "C" {
extern const char condition_1f6048[], path_1f6050[];
extern const char condition_1f6074[], path_1f6080[];
void __fastcall Game_Assert(int, const char *, const char *);
int __fastcall BuildId_Get(void *);
void __fastcall provisional_sub_64070(void *, void *);
void __fastcall Build_AddUnitToQueue(void *, State *);
void __fastcall provisional_a0f70(State *first, void *second) {
    if (!BuildId_Get(&first->container_1c)) {
        if (!first) Game_Assert(163, path_1f6050, condition_1f6048);
        if (!second) Game_Assert(164, path_1f6080, condition_1f6074);
        first->pair_68 = first->pair_12c;
        first->action_58 = 14;
        first->clear_70 = 0;
        provisional_sub_64070(first->reference_60, second);
        Build_AddUnitToQueue(second, first);
    }
}
}
