#include "team_data.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char provisional_condition_1c23c8[];
extern const char provisional_file_1c23e8[];

// Provisional identity. Callers supply integer index and value in ECX/EDX.
// Shared TeamData owns the 0x274-byte records. Offset 0x258 has no recovered name.
void __fastcall provisional_Team_c_routine_at_0x1eb0(int team, int value)
{
    if (team < 0 || team >= 9)
        Game_Assert(218, provisional_file_1c23e8, provisional_condition_1c23c8);
    if (value <= 0)
        value = 0;
    if (value >= 2)
        value = 2;
    reinterpret_cast<int *>(g_teamData[team].unknown254)[1] = value;
}
}

#include "team_data.h"

// Provisional identity. The observed store is at record offset 0x25c;
// the existing shared layout leaves this field unnamed.
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern const char retail_source_path_001c242c[];
extern const char provisional_condition_001c240c[];
}
extern "C" void __fastcall provisional_Team_c_routine_at_0x1f00(int team, int value) {
    if (team < 0 || team >= 9)
        Game_Assert(226, retail_source_path_001c242c, provisional_condition_001c240c);
    if (value <= 0)
        value = 0;
    if (value >= 2)
        value = 2;
    *reinterpret_cast<int *>(g_teamData[team].unknown254 + 8) = value;
}

// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x1f50,0x1f98).
// Provisional identity; no original function or field name is asserted.
#include "team_data.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char provisional_condition_1c2450[];
extern const char provisional_file_1c2470[];

void __fastcall provisional_Team_001f50(int team, int value) {
    if (team < 0 || team >= 9)
        Game_Assert(234, provisional_file_1c2470, provisional_condition_1c2450);
    if (value <= 0)
        value = 0;
    if (value >= 2)
        value = 2;
    // The shared record supplies the evidenced 0x274 stride. Only the first
    // four bytes of unknown254 are observed here; its semantic type is open.
    *reinterpret_cast<int *>(g_teamData[team].unknown254) = value;
}
}
