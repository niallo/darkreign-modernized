// GOG 2.1.0.46 DKREIGN.EXE RVA [0x9a3f0, 0x9a4a0) (176 bytes).
// Queue provisional symbol: provisional_sub_9a3f0.
// Parses unary criteria blocks (CritNOT, CritONCE, CritEvalTeam) in Tfendcnd.c;
// also inlined into Tfendcnd_ReadCriteria (0x99190).
#include "tfparse.h"

struct TfendcndCriteria;

struct TfendcndUnaryCriteria {
    int type;
    TfendcndCriteria *child;
    int state;
    int team;
};

extern "C" {
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
int __fastcall Tfparse_ExpectOpenBrace(TextReader *reader);
int __fastcall Tfparse_ExpectCloseBrace(TextReader *reader);
int __fastcall provisional_Tfendcnd_c_routine_at_0x99190(TextReader *reader, TfendcndCriteria **outCriteria);
}

extern "C" int __fastcall Tfendcnd_ParseUnaryCriteria(
    TextReader *reader,
    TfendcndUnaryCriteria *criteria,
    int readTeam)
{
    char token[64];

    criteria->state = 0;

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (readTeam) {
        if (!Tfparse_ReadIntegerToken(reader, token, &criteria->team)) {
            Tfparse_ReportExpected(reader, "", token);
            return 0;
        }
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    if (!Tfparse_ExpectOpenBrace(reader)) {
        return 0;
    }

    if (!provisional_Tfendcnd_c_routine_at_0x99190(reader, &criteria->child)) {
        return 0;
    }

    return Tfparse_ExpectCloseBrace(reader) != 0;
}
