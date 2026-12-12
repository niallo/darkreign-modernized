// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0xa8340..0xa892a (1514 bytes).
// Candidate reconstruction of Tfscen.c routine at 0xa8340 (SetTeam block parser).
// Unclaimed callees and unbound globals/strings use provisional text_/data_/provisional_sub_
// names matching the neighbor src/tfscen_parse_sections.cpp convention, pending parent binding review.

#include <string.h>
#include "game_error.h"
#include "game_report.h"
#include "team_data.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int capacity);
unsigned __fastcall Tfparse_ReadInteger(TextReader *reader, int *outValue);
unsigned __fastcall Tfparse_ReadIntegerPair(TextReader *reader, int *outFirst, int *outSecond);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *token, int capacity);
unsigned __fastcall Tfparse_ExpectOpenBrace(TextReader *reader);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...);

void __fastcall Team_SetFunds(int team, int funds);
void __fastcall provisional_sub_2370(int team, int group);
char *__fastcall Game_DuplicateString(const char *source);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall MapView_JumpToPosition(int x, int y);

// Unbound callees (recorded in missing_bindings):
// 0x08b780: sets FSM name slot (0..2) for team in table at 0x30cae0 (VA 0x70cae0)
void __fastcall Ai_SetTeamFsmSlotName(int team, int slot, const char *name);
// 0x0a7590: parses SetAlliance(...) block for team
int __fastcall Tfscen_ParseTeamAlliances(TextReader *reader, int team);

// Bound globals:
extern char *endcond_paths[9];
extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;
extern int g_viewTeam;
extern unsigned char slot_34f179;
extern int g_tacticsUsePrimarySession;

// Unbound global (recorded in missing_bindings):
// 0x1da170 (VA 0x5da170): 4-byte flag in .data set to 1 if SetTeamSide is seen when side != -1
extern int data_1da170;

// Unbound retail .data strings (recorded in missing_bindings):
extern const char text_1f69f0[];    // ""
extern const char text_1f6b80[];    // "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char text_1f6ba4[];    // "Cannot have two end condition files per team in scenario file."
extern const char text_1f6be4[];    // ""
extern const char text_1f6be8[];    // "endcond_name[team]"
extern const char text_1f6bfc[];    // "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char text_1f70f8[8];   // "SetTeam"
extern const char text_1f7100[];    // "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char text_1f7124[];    // "Team number of of range"
extern const char text_1f713c[2];   // "}"
extern const char text_1f7140[12];  // "SetTeamSide"
extern const char text_1f714c[];    // "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char text_1f7170[];    // "Player %d forbidden to be Shadowhand without expansion cd!"
extern const char text_1f71ac[];    // "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char text_1f71d0[];    // "  Starting as Imperium"
extern const char text_1f71e8[];    // "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char text_1f720c[];    // "Player %d forbidden to be Xenite without expansion cd!"
extern const char text_1f7244[];    // "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char text_1f7268[];    // "  Starting as Freedom Guard"
extern const char text_1f7284[10];  // "SetCredit"
extern const char text_1f7290[9];   // "SetGroup"
extern const char text_1f729c[7];   // "SetFSM"
extern const char text_1f72a4[7];   // "SetEnd"
extern const char text_1f72ac[12];  // "SetAlliance"
extern const char text_1f72b8[11];  // "SetCPULoad"
extern const char text_1f72c4[17];  // "SetStartLocation"
extern const char text_1f72d8[];    // "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char text_1f72fc[];    // "Unknown string [%s]"
extern const char text_1f7310[];    // "SetTeam"
}

static inline int parseSetFsm(TextReader *reader, int team) {
    char name[64];
    int i;
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    for (i = 0; i < 3; ++i) {
        if (!Tfparse_ReadStringToken(reader, name, 64)) {
            Tfparse_ReportExpected(reader, text_1f69f0, name);
            return 0;
        }
        Ai_SetTeamFsmSlotName(team, i, name);
    }
    return Tfparse_ExpectCloseParen(reader) != 0;
}

static inline int parseSetEnd(TextReader *reader, int team) {
    char name[64];
    if (endcond_paths[team] != 0) {
        g_errorFile = text_1f6b80;
        g_errorLine = 315;
        Game_Error(4, text_1f6ba4);
    }
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ReadStringToken(reader, name, 64)) {
        Tfparse_ReportExpected(reader, text_1f6be4, name);
        return 0;
    }
    endcond_paths[team] = Game_DuplicateString(name);
    if (endcond_paths[team] == 0) {
        Game_Assert(334, text_1f6bfc, text_1f6be8);
    }
    return Tfparse_ExpectCloseParen(reader) != 0;
}

extern "C" int __fastcall provisional_Tfscen_c_routine_at_0xa8340(TextReader *reader) {
    char token[64];
    int side;
    int credit;
    int group;
    int team;

    if (!Tfparse_ReadToken(reader, token, 64) || memcmp(token, text_1f70f8, sizeof(text_1f70f8)) != 0) {
        Tfparse_ReportExpected(reader, text_1f7310, token);
        return 1;
    }
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &team)) {
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }
    if (team < 0 || team >= 9) {
        g_tfparseErrorFile = text_1f7100;
        g_tfparseErrorLine = 617;
        Tfparse_ReportError(reader, text_1f7124);
    }
    if (!Tfparse_ExpectOpenBrace(reader)) {
        return 0;
    }

    while (Tfparse_ReadToken(reader, token, 64) && memcmp(token, text_1f713c, sizeof(text_1f713c)) != 0) {
        if (memcmp(token, text_1f7140, sizeof(text_1f7140)) == 0) {
            if (!Tfparse_ReadInteger(reader, &side)) {
                return 0;
            }
            if (g_teamData[team].side == -1) {
                int clamped = side;
                if (clamped <= 0) {
                    clamped = 0;
                }
                if (clamped >= 6) {
                    clamped = 6;
                }
                g_teamData[team].side = clamped;
                if (g_teamData[team].expansionPermission == 0) {
                    if (clamped == 5) {
                        g_reportFile = text_1f714c;
                        g_reportLine = 638;
                        Game_Report(2, text_1f7170, team);
                        g_reportFile = text_1f71ac;
                        g_reportLine = 639;
                        Game_Report(2, text_1f71d0);
                        g_teamData[team].side = 1;
                    } else if (clamped == 4) {
                        g_reportFile = text_1f71e8;
                        g_reportLine = 645;
                        Game_Report(2, text_1f720c, team);
                        g_reportFile = text_1f7244;
                        g_reportLine = 646;
                        Game_Report(2, text_1f7268);
                        g_teamData[team].side = 0;
                    }
                }
            } else {
                data_1da170 = 1;
            }
        } else if (memcmp(token, text_1f7284, sizeof(text_1f7284)) == 0) {
            if (!Tfparse_ReadInteger(reader, &credit)) {
                return 0;
            }
            if (!slot_34f179) {
                Team_SetFunds(team, credit);
            } else if (g_tacticsUsePrimarySession) {
                Team_SetFunds(team, *reinterpret_cast<int *>(reinterpret_cast<char *>(&g_teamData[team]) + 0x90));
            }
        } else if (memcmp(token, text_1f7290, sizeof(text_1f7290)) == 0) {
            if (!Tfparse_ReadInteger(reader, &group)) {
                return 0;
            }
            provisional_sub_2370(team, group);
        } else if (memcmp(token, text_1f729c, sizeof(text_1f729c)) == 0) {
            if (!parseSetFsm(reader, team)) {
                return 0;
            }
        } else if (memcmp(token, text_1f72a4, sizeof(text_1f72a4)) == 0) {
            if (!parseSetEnd(reader, team)) {
                return 0;
            }
        } else if (memcmp(token, text_1f72ac, sizeof(text_1f72ac)) == 0) {
            if (!Tfscen_ParseTeamAlliances(reader, team)) {
                return 0;
            }
        } else if (memcmp(token, text_1f72b8, sizeof(text_1f72b8)) == 0) {
            if (!Tfparse_ReadInteger(reader, &g_teamData[team].valueD4)) {
                return 0;
            }
            g_teamData[team].valueD4 = g_teamData[team].valueD4 > 0 ? g_teamData[team].valueD4 : 0;
        } else if (memcmp(token, text_1f72c4, sizeof(text_1f72c4)) == 0) {
            if (!Tfparse_ReadIntegerPair(reader, &g_teamData[team].value24C, &g_teamData[team].value250)) {
                return 0;
            }
            if (team == g_viewTeam) {
                int y = ((g_teamData[team].value250 - 223) / 24) * 24;
                int x = ((g_teamData[team].value24C - 223) / 24) * 24;
                MapView_JumpToPosition(x, y);
            }
        } else {
            g_tfparseErrorFile = text_1f72d8;
            g_tfparseErrorLine = 725;
            Tfparse_ReportError(reader, text_1f72fc, token);
        }
    }

    return 1;
}
