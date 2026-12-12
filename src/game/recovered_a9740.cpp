// LP64 override for src/recovered_a9740.cpp (provisional_Tfscen_c_routine_at_0xa9740).
// Uses SquadMember::trail from unit.h (LP64 offset 96 vs i386 0x54) and
// Reader::context_110 (LP64 offset 280 vs i386 0x110).

extern "C" int (__cdecl *_imp___strcmpi)(const char *, const char *);
#include <string.h>
#include "unit.h"

struct Reader {
    char unknown_000[0x110];
    int context_110;
};

extern "C" {
int __fastcall Tfparse_ExpectToken(Reader *, const char *, char *);
void __fastcall Tfparse_ReportExpected(Reader *, const char *, char *);
int __fastcall Tfparse_ExpectOpenParen(Reader *);
int __fastcall Tfparse_ReadIntegerToken(Reader *, char *, int *);
int __fastcall Tfparse_ReadStringToken(Reader *, char *, int);
int __fastcall Tfparse_ExpectCloseParen(Reader *);
SquadMember *__fastcall Unit_FindByIdAndTeam(int, int);
int __fastcall provisional_Trail_AppendWaypoint(void *, int, int, int, int);
void __cdecl Game_Report(int, const char *, ...);
extern int g_tfscenCurrentTeam, g_reportLine, g_mapWidth, g_mapHeight;
extern const char *g_reportFile;
extern const char *g_tfscenWaypointKinds[2];
extern const char text_1f7b00[];
extern const char text_1f7b0c[];
extern const char text_1f7b18[];
extern const char text_1f7b1c[];
extern const char text_1f7b20[];
extern const char text_1f7b24[];
extern const char text_1f7b28[];
extern const char text_1f7b4c[];
extern const char text_1f7b7c[];
extern const char text_1f7ba0[];
extern const char text_1f7bd4[];
extern const char text_1f7bf8[];
}

static inline int lookup(const char *text) {
    int i;
    for (i = 0; i < 2; ++i) if (!_imp___strcmpi(g_tfscenWaypointKinds[i], text)) break;
    return i == 2 ? -1 : i;
}

extern "C" int __fastcall provisional_Tfscen_c_routine_at_0xa9740(Reader *reader, int present) {
    int id, x, y, value;
    SquadMember *resolved;
    char temporary[64];
    char token[64];
    if (!present && !Tfparse_ExpectToken(reader, text_1f7b00, temporary)) {
        Tfparse_ReportExpected(reader, text_1f7b0c, temporary); return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, temporary, &id)) { Tfparse_ReportExpected(reader, text_1f7b18, temporary); return 0; }
    if (!Tfparse_ReadStringToken(reader, token, 64)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, temporary, &x)) { Tfparse_ReportExpected(reader, text_1f7b1c, temporary); return 0; }
    if (!Tfparse_ReadIntegerToken(reader, temporary, &y)) { Tfparse_ReportExpected(reader, text_1f7b20, temporary); return 0; }
    if (!Tfparse_ReadIntegerToken(reader, temporary, &value)) { Tfparse_ReportExpected(reader, text_1f7b24, temporary); return 0; }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    resolved = Unit_FindByIdAndTeam(id, g_tfscenCurrentTeam);
    if (!resolved) {
        g_reportFile = text_1f7b28; g_reportLine = 1362;
        Game_Report(1, text_1f7b4c, reader->context_110, id); return 0;
    }
    int index = lookup(token);
    if (index == -1) {
        g_reportFile = text_1f7b7c; g_reportLine = 1369;
        Game_Report(1, text_1f7ba0, reader->context_110, token); return 0;
    }
    if (x >= 1 && x <= g_mapWidth - 1 && y >= 1 && y <= g_mapHeight - 1)
        return provisional_Trail_AppendWaypoint(resolved->trail, index, x, y, value);
    g_reportFile = text_1f7bd4; g_reportLine = 1375;
    Game_Report(1, text_1f7bf8, reader->context_110, x, y); return 0;
}
