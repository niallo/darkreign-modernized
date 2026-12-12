// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0xa8930..0xa8ba0.
// All names are local diagnostic aliases. Original identity and data owners remain unknown.
// ECX reader argument is supported by caller RVA 0xa814e and the token reader's field uses.
#include <string.h>
struct Reader;
extern "C" {
int __fastcall Tfparse_ReadToken(Reader *, char *, int);
void __fastcall Tfscen_ParseAddBuildingAt(Reader *, int, int);
void __fastcall provisional_Tfscen_c_routine_at_0xa9dc0(Reader *, int);
int __fastcall Tfparse_ExpectOpenParen(Reader *);
int __fastcall Tfparse_ReadIntegerToken(Reader *, char *, int *);
void __fastcall Tfparse_ReportExpected(Reader *, const char *, char *);
void __fastcall Tfparse_ExpectCloseParen(Reader *);
void __fastcall provisional_sub_a8d10(Reader *, int, int);
void __fastcall Tfendcnd_ReadDefineRegion(Reader *, int);
void __fastcall Tfscen_ParseSetTactAI(Reader *, int);
void __fastcall Tfscen_ParseAutoMoveOrder(Reader *, int);
void __fastcall provisional_Tfscen_c_routine_at_0xa94c0(Reader *, int);
void __fastcall provisional_Tfscen_c_routine_at_0xa9740(Reader *, int);
void __fastcall Tfendcnd_ReadDefineSpecialForces(Reader *);
void __cdecl Tfparse_ReportError(Reader *, const char *, ...);
void __cdecl Game_AppendErrorNote(const char *, ...);
void __cdecl Game_Error(int, const char *, ...);
extern unsigned char g_tfscenPlacementFailed, g_suppressDisplayState;
extern int g_tfscenCurrentTeam;
extern const char *g_tfparseErrorFile, *g_errorFile;
extern int g_tfparseErrorLine, g_errorLine;
extern const char text_1f7318[14];
extern const char text_1f7328[21];
extern const char text_1f7340[11];
extern const char text_1f734c[15];
extern const char text_1f735c[10];
extern const char text_1f7368[17];
extern const char text_1f737c[13];
extern const char text_1f738c[10];
extern const char text_1f7398[18];
extern const char text_1f73ac[15];
extern const char text_1f73bc[12];
extern const char text_1f73c8[20];
extern const char text_1f73dc[];
extern const char text_1f7400[];
extern const char text_1f7414[];
extern const char text_1f7440[];
extern const char text_1f7464[];
extern const char text_1f74b8[];
}
extern "C" int __fastcall provisional_Tfscen_c_routine_at_0xa8930(Reader *reader) {
    char token[64];
    char value[64];
    g_tfscenPlacementFailed = 0;
    while (Tfparse_ReadToken(reader, token, 64)) {
        if (!memcmp(token, text_1f7318, sizeof(text_1f7318))) {
            Tfscen_ParseAddBuildingAt(reader, 1, 0);
        }
        else if (!memcmp(token, text_1f7328, sizeof(text_1f7328))) {
            Tfscen_ParseAddBuildingAt(reader, 1, 1);
        }
        else if (!memcmp(token, text_1f7340, sizeof(text_1f7340))) {
            provisional_Tfscen_c_routine_at_0xa9dc0(reader, 1);
        }
        else if (!memcmp(token, text_1f734c, sizeof(text_1f734c))) {
            if (Tfparse_ExpectOpenParen(reader)) {
                if (!Tfparse_ReadIntegerToken(reader, value, &g_tfscenCurrentTeam))
                    Tfparse_ReportExpected(reader, text_1f74b8, value);
                else
                    Tfparse_ExpectCloseParen(reader);
            }
        }
        else if (!memcmp(token, text_1f735c, sizeof(text_1f735c))) {
            provisional_sub_a8d10(reader, 1, 0);
        }
        else if (!memcmp(token, text_1f7368, sizeof(text_1f7368))) {
            provisional_sub_a8d10(reader, 1, 1);
        }
        else if (!memcmp(token, text_1f737c, sizeof(text_1f737c))) {
            Tfendcnd_ReadDefineRegion(reader, 1);
        }
        else if (!memcmp(token, text_1f738c, sizeof(text_1f738c))) {
            Tfscen_ParseSetTactAI(reader, 1);
        }
        else if (!memcmp(token, text_1f7398, sizeof(text_1f7398))) {
            Tfscen_ParseAutoMoveOrder(reader, 1);
        }
        else if (!memcmp(token, text_1f73ac, sizeof(text_1f73ac))) {
            provisional_Tfscen_c_routine_at_0xa94c0(reader, 1);
        }
        else if (!memcmp(token, text_1f73bc, sizeof(text_1f73bc))) {
            provisional_Tfscen_c_routine_at_0xa9740(reader, 1);
        }
        else if (!memcmp(token, text_1f73c8, sizeof(text_1f73c8))) {
            Tfendcnd_ReadDefineSpecialForces(reader);
        }
        else {
            g_tfparseErrorFile = text_1f73dc;
            g_tfparseErrorLine = 808;
            Tfparse_ReportError(reader, text_1f7400, token);
        }
    }
    if (!g_suppressDisplayState && g_tfscenPlacementFailed) {
        Game_AppendErrorNote(text_1f7414);
        g_errorFile = text_1f7440;
        g_errorLine = 814;
        Game_Error(4, text_1f7464);
    }
    return 1;
}
