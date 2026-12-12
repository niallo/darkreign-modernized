// This caller discards the report return. A caller-specific void-return alias
// preserves the pinned VC4.2 context; it does not assert the global return type.
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA 0x701b0..0x7025a.
// Provisional ABI: callers c4d15/c8463/c8eae supply object in ECX,
// signed coordinate arithmetic in EDX and one stack dword; RET 4.
// This supports a three-argument fastcall free-function model; original
// name, class membership, coordinate typedefs and object layout are unknown.
// Offsets +4 and +0x18 are observed dword accesses, not a complete type.
// Helpers' return types are provisional where the caller discards EAX.
#include "unit.h"
extern "C" {
extern const char condition_1e6970[], file_1e6974[], file_1e699c[], message_1e69c4[];
extern const char *g_reportFile;
extern int g_reportLine;
void __fastcall Game_Assert(int, const char *, const char *);
void __cdecl Game_Report(int, const char *, ...);
int __fastcall provisional_sub_6d5f0(void *, int, int, int *, int *, int);
void __fastcall Unit_SetTilePosition(void *, int, int);
void __fastcall Unit_AddToTile(void *);
void __fastcall Unit_Destroy(void *);
int __fastcall provisional_701b0(SquadMember *unit, int x, int y) {
    int out_x, out_y;
    if (!unit) Game_Assert(2618, file_1e6974, condition_1e6970);
    if (!(unit->flags & 2)) {
        if (provisional_sub_6d5f0(unit, x, y, &out_x, &out_y, 5)) {
            Unit_SetTilePosition(unit, out_x, out_y);
            Unit_AddToTile(unit);
            return 1;
        }
        Unit_Destroy(unit);
        return 0;
    }
    g_reportFile = file_1e699c;
    g_reportLine = 2635;
    Game_Report(2, message_1e69c4, *(unsigned long *)((char *)unit + 4));
    return 0;
}
}
