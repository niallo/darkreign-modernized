// Independent reconstruction from GOG 2.1.0.46 decoded DKREIGN.EXE RVA 0xa8d10.
// All names, record extents and field meanings are provisional. No original class identity asserted.
#include "team_data.h"
#include "unit_type.h"
#include "unit.h"

struct Reader;
typedef UnitType Definition;
typedef SquadMember Created;
extern "C" {
int __fastcall Tfparse_ExpectToken(Reader *, const char *, char *);
int __fastcall Tfparse_ExpectOpenParen(Reader *);
int __fastcall Tfparse_ReadIntegerToken(Reader *, char *, int *);
int __fastcall Tfparse_ReadStringToken(Reader *, char *, int);
int __fastcall Tfparse_ExpectCloseParen(Reader *);
void __fastcall Tfparse_ReportExpected(Reader *, const char *, char *);
Definition *__fastcall Units_FindUnitType(char *);
int __fastcall NetSession_IsActive();
int __fastcall Unit_AtTile(int, int, int);
Created *__fastcall provisional_Unitinit_c_routine_at_0x730c0(Definition *, int, int, int, int);
void __cdecl Game_Report(int, const char *, ...);
void __cdecl Tfparse_ReportError(Reader *, const char *, ...);
void __cdecl Game_Error(int, const char *, ...);
extern int g_tfscenCurrentTeam, g_tacticsPostInitFlag, g_reportLine, g_tacticsUsePrimarySession;
extern int g_tacticsTeamPermissionError, accountErrorExpansion, accountErrorBase, g_tfparseErrorLine, g_errorLine;
extern const char *g_reportFile, *g_tfparseErrorFile, *g_errorFile;
extern unsigned char g_mpUseThreeRigs;
extern int data_361410[], data_3611a0[];
extern const char text_1f74e4[];
extern const char text_1f74f0[];
extern const char text_1f74fc[];
extern const char text_1f7510[];
extern const char text_1f7524[];
extern const char text_1f7530[];
extern const char text_1f7534[];
extern const char text_1f7538[];
extern const char text_1f753c[];
extern const char text_1f7540[];
extern const char text_1f7564[];
extern const char text_1f758c[];
extern const char text_1f75b0[];
extern const char text_1f75f4[];
extern const char text_1f7618[];
extern const char text_1f7658[];
extern const char text_1f767c[];
extern const char text_1f769c[];
extern const char text_1f76c0[];
extern const char text_1f76f0[];
extern const char text_1f7714[];
}
extern "C" int __fastcall provisional_sub_a8d10(Reader *reader, int already, int hasAmount) {
    int x, y, id, amount;
    int bad = 0, missingA = 0, missingB = 0;
    char token[64], name[64];
    int player = g_tfscenCurrentTeam;
    if (!already) {
        if (!hasAmount) {
            if (!Tfparse_ExpectToken(reader, text_1f74e4, token)) {
                Tfparse_ReportExpected(reader, text_1f74f0, token); return 0;
            }
        } else {
            if (!Tfparse_ExpectToken(reader, text_1f74fc, token)) {
                Tfparse_ReportExpected(reader, text_1f7510, token); return 0;
            }
        }
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &id)) { Tfparse_ReportExpected(reader, text_1f7524, token); return 0; }
    if (!Tfparse_ReadStringToken(reader, name, 64)) { Tfparse_ReportExpected(reader, text_1f7530, name); return 0; }
    if (!Tfparse_ReadIntegerToken(reader, token, &x)) { Tfparse_ReportExpected(reader, text_1f7534, token); return 0; }
    if (!Tfparse_ReadIntegerToken(reader, token, &y)) { Tfparse_ReportExpected(reader, text_1f7538, token); return 0; }
    if (hasAmount && !Tfparse_ReadIntegerToken(reader, token, &amount)) { Tfparse_ReportExpected(reader, text_1f753c, token); return 0; }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    Definition *def = Units_FindUnitType(name);
    if (!def) {
        if (g_tacticsPostInitFlag) {
            g_reportFile=text_1f7540; g_reportLine=976;
            Game_Report(1,text_1f7564,name); missingA=1;
        } else {
            g_reportFile=text_1f758c; g_reportLine=982;
            Game_Report(1,text_1f75b0,name); missingB=1;
        }
    } else if (!g_teamData[player].expansionPermission && ((def->flags & 1) || def->unknownfa0[0] > 3)) {
        g_reportFile=text_1f75f4; g_reportLine=990;
        Game_Report(1,text_1f7618,player,name); bad=1;
    }
    if ((!g_mpUseThreeRigs && ((!NetSession_IsActive() && !g_tacticsUsePrimarySession) || g_teamData[player].type)) || player >= 8) {
    if (bad) { g_tacticsTeamPermissionError=1; return 1; }
    if (missingA) { accountErrorExpansion=1; return 1; }
    if (missingB) { accountErrorBase=1; return 1; }
    if (def) {
        if (Unit_AtTile(def->moveLevel,x,y)) {
            g_tfparseErrorFile=text_1f7658; g_tfparseErrorLine=1066;
            Tfparse_ReportError(reader,text_1f767c,name,x,y); return 0;
        }
        if (!x || !y) {
            g_tfparseErrorFile=text_1f769c; g_tfparseErrorLine=1071;
            Tfparse_ReportError(reader,text_1f76c0,id,x,y);
        }
        Created *created=provisional_Unitinit_c_routine_at_0x730c0(def,player,id,x,y);
        if (created) {
            if (hasAmount) {
                created->health=created->type->maxHealth*amount/100;
                if (created->health <= 0) created->health=1;
            }
        } else {
            g_errorFile=text_1f76f0; g_errorLine=1087;
            Game_Error(4,text_1f7714);
        }
    }
    }
    return 1;
}
