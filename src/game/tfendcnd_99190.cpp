// Independently recovered from GOG 2.1.0.46 DKREIGN.EXE, RVA 0x99190
// (Tfendcnd.c recursive criteria parser).
// Names describe observed roles; original names and complete owner types remain provisional.
#include <string.h>

struct TextReader;

struct ProvisionalGllList {
    void *field_00;
    void *field_04;
    void *field_08;
    int count;
};

struct ProvisionalCriteria {
    unsigned short type;
    unsigned short pad_02;
    union {
        struct {
            void *list;
        } composite;
        struct {
            ProvisionalCriteria *child;
            int state;
            int team;
        } unary;
        struct {
            int field_04;
            int regionId;
            void *region;
            int field_10;
            int field_14;
            int field_18;
        } regionCheck;
        struct {
            int field_04;
            int field_08;
            char *name;
            int field_10;
            int count_14;
            int count_18;
        } namedCount;
        struct {
            int regionId;
            void *region;
            ProvisionalGllList *unitIds;
            int requiredCount;
            int allowedLosses;
        } moveUnits;
        struct {
            int field_04;
            int field_08;
            void *idList;
            int field_10;
            int field_14;
            int team;
        } destroyList;
        struct {
            int arg0;
            int arg1;
        } ints;
        struct {
            char *name;
            unsigned short field_08;
            unsigned char player;
            unsigned char pad_0b;
        } stealPlan;
    } u;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned int size);
char *__fastcall Game_DuplicateString(const char *str);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __cdecl Game_Error(int code, const char *fmt, ...);
void __cdecl Game_Report(int level, const char *fmt, ...);

int __fastcall Tfparse_ReadToken(TextReader *reader, char *buf, int maxLen);
int __fastcall Tfparse_PeekToken(TextReader *reader, char *buf, int maxLen);
int __fastcall Tfparse_ExpectEmptyParens(TextReader *reader);
int __fastcall Tfparse_ReadInteger(TextReader *reader, int *outValue);
int __fastcall Tfparse_ReadIntegerPair(TextReader *reader, int *outFirst, int *outSecond);
int __fastcall Tfparse_ReadLinkedIntegers(TextReader *reader, void *list);
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *tokenBuf, int *outValue);
int __fastcall Tfparse_ReadStringToken(TextReader *reader, char *buf, int maxLen);
void __fastcall Tfparse_ReportExpected(TextReader *reader, const char *expected, const char *got);
int __fastcall Tfparse_ExpectOpenParen(TextReader *reader);
int __fastcall Tfparse_ExpectCloseParen(TextReader *reader);
int __fastcall Tfparse_ExpectOpenBrace(TextReader *reader);
int __fastcall Tfparse_ExpectCloseBrace(TextReader *reader);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *fmt, ...);

void *__fastcall GLL_Create();
void __fastcall GLL_Insert(void *list, void *item);

// Unbound/unclaimed retail callees (recorded in missing_bindings for parent review):
void *__fastcall Region_FindById(int regionId);
int __fastcall Tfendcnd_ParseHarassRegion(TextReader *reader, ProvisionalCriteria *crit);
int __fastcall Tfendcnd_ParseHoldRegion(TextReader *reader, ProvisionalCriteria *crit);
int __fastcall Tfendcnd_ParseTeamInRegion(TextReader *reader, ProvisionalCriteria *crit);
int __fastcall Tfendcnd_ParseBuildBuilding(TextReader *reader, ProvisionalCriteria *crit);

extern const char *g_errorFile;
extern int g_errorLine;
extern const char *g_reportFile;
extern int g_reportLine;
extern int g_tfparseErrorLine;
extern const char *g_tfparseErrorFile;

int __fastcall provisional_Tfendcnd_c_routine_at_0x99190(TextReader *reader, ProvisionalCriteria **out);
}

#define TFENDCND_SOURCE_PATH "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c"

static inline int parse_crit_list(TextReader *reader, ProvisionalCriteria *crit) {
    ProvisionalCriteria *child;
    char peek[1000];

    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    if (!Tfparse_ExpectOpenBrace(reader)) return 0;

    crit->u.composite.list = GLL_Create();
    for (;;) {
        if (!provisional_Tfendcnd_c_routine_at_0x99190(reader, &child)) return 0;
        GLL_Insert(crit->u.composite.list, child);
        peek[0] = '\0';
        Tfparse_PeekToken(reader, peek, 1000);
        if (strcmp(peek, "}") == 0) break;
    }
    return Tfparse_ExpectCloseBrace(reader) != 0;
}

static inline int parse_crit_unary(TextReader *reader, ProvisionalCriteria *crit) {
    crit->u.unary.state = 0;
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    if (!Tfparse_ExpectOpenBrace(reader)) return 0;
    if (!provisional_Tfendcnd_c_routine_at_0x99190(reader, &crit->u.unary.child)) return 0;
    return Tfparse_ExpectCloseBrace(reader) != 0;
}

static inline int parse_crit_region_only(TextReader *reader, ProvisionalCriteria *crit) {
    char token[64];

    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &crit->u.regionCheck.regionId)) {
        Tfparse_ReportExpected(reader, "", token);
        return 0;
    }
    crit->u.regionCheck.field_18 = 0;
    crit->u.regionCheck.field_10 = 0;
    crit->u.regionCheck.field_14 = 0;
    crit->u.regionCheck.region = Region_FindById(crit->u.regionCheck.regionId);
    if (!crit->u.regionCheck.region) {
        g_reportFile = TFENDCND_SOURCE_PATH;
        g_reportLine = 1022;
        Game_Report(1, "Region %d does not exist", crit->u.regionCheck.regionId);
        return 0;
    }
    return Tfparse_ExpectCloseParen(reader) != 0;
}

static inline int parse_crit_named_type(TextReader *reader, ProvisionalCriteria *crit) {
    char nameBuf[64];
    char token[64];
    int count;
    char *name;

    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadStringToken(reader, nameBuf, 64)) {
        Tfparse_ReportExpected(reader, "", token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &count)) {
        Tfparse_ReportExpected(reader, "", token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    name = Game_DuplicateString(nameBuf);
    if (!name) {
        Game_Assert(1433, TFENDCND_SOURCE_PATH, "name");
    }
    crit->u.namedCount.field_04 = 0;
    crit->u.namedCount.field_08 = 0;
    crit->u.namedCount.count_14 = 0;
    crit->u.namedCount.name = name;
    crit->u.namedCount.field_10 = 0;
    crit->u.namedCount.count_18 = count;
    return 1;
}

static inline int parse_crit_destroy_list(TextReader *reader, ProvisionalCriteria *crit) {
    crit->u.destroyList.field_04 = 0;
    crit->u.destroyList.field_08 = 0;
    crit->u.destroyList.idList = GLL_Create();
    if (!Tfparse_ExpectEmptyParens(reader)) return 0;
    return Tfparse_ReadLinkedIntegers(reader, crit->u.destroyList.idList);
}

static inline int parse_crit_team_destroy_list(TextReader *reader, ProvisionalCriteria *crit) {
    crit->u.destroyList.field_04 = 0;
    crit->u.destroyList.field_08 = 0;
    crit->u.destroyList.idList = GLL_Create();
    if (!Tfparse_ReadInteger(reader, &crit->u.destroyList.team)) return 0;
    return Tfparse_ReadLinkedIntegers(reader, crit->u.destroyList.idList);
}

extern "C" int __fastcall provisional_Tfendcnd_c_routine_at_0x99190(TextReader *reader, ProvisionalCriteria **out) {
    char token[64];

    *out = (ProvisionalCriteria *)Game_Allocate(sizeof(ProvisionalCriteria));
    if (!*out) {
        g_errorFile = TFENDCND_SOURCE_PATH;
        g_errorLine = 572;
        Game_Error(3, "criteria");
    }

    if (!Tfparse_ReadToken(reader, token, 64)) {
        return 1;
    }

    if (!memcmp(token, "CritOR", sizeof("CritOR"))) {
        if (!parse_crit_list(reader, *out)) return 0;
        (*out)->type = 0x0;
        return 1;
    }
    else if (!memcmp(token, "CritAND", sizeof("CritAND"))) {
        if (!parse_crit_list(reader, *out)) return 0;
        (*out)->type = 0x1;
        return 1;
    }
    else if (!memcmp(token, "CritNOT", sizeof("CritNOT"))) {
        if (!parse_crit_unary(reader, *out)) return 0;
        (*out)->type = 0x2;
        return 1;
    }
    else if (!memcmp(token, "CritONCE", sizeof("CritONCE"))) {
        if (!parse_crit_unary(reader, *out)) return 0;
        (*out)->type = 0x1f;
        return 1;
    }
    else if (!memcmp(token, "CritEvalTeam", sizeof("CritEvalTeam"))) {
        ProvisionalCriteria *crit = *out;
        char numToken[64];
        crit->u.unary.state = 0;
        if (!Tfparse_ExpectOpenParen(reader)) return 0;
        if (!Tfparse_ReadIntegerToken(reader, numToken, &crit->u.unary.team)) {
            Tfparse_ReportExpected(reader, "", numToken);
            return 0;
        }
        if (!Tfparse_ExpectCloseParen(reader)) return 0;
        if (!Tfparse_ExpectOpenBrace(reader)) return 0;
        if (!provisional_Tfendcnd_c_routine_at_0x99190(reader, &crit->u.unary.child)) return 0;
        if (!Tfparse_ExpectCloseBrace(reader)) return 0;
        (*out)->type = 0x21;
        return 1;
    }
    else if (!memcmp(token, "CritHoldRegion", sizeof("CritHoldRegion"))) {
        if (!Tfendcnd_ParseHoldRegion(reader, *out)) return 0;
        (*out)->type = 0x3;
        return 1;
    }
    else if (!memcmp(token, "CritEnemyInRegion", sizeof("CritEnemyInRegion"))) {
        if (!parse_crit_region_only(reader, *out)) return 0;
        (*out)->type = 0x19;
        return 1;
    }
    else if (!memcmp(token, "CritTeamInRegion", sizeof("CritTeamInRegion"))) {
        if (!Tfendcnd_ParseTeamInRegion(reader, *out)) return 0;
        (*out)->type = 0x1d;
        return 1;
    }
    else if (!memcmp(token, "CritInRegion", sizeof("CritInRegion"))) {
        if (!parse_crit_region_only(reader, *out)) return 0;
        (*out)->type = 0x1a;
        return 1;
    }
    else if (!memcmp(token, "CritHarassRegion", sizeof("CritHarassRegion"))) {
        if (!Tfendcnd_ParseHarassRegion(reader, *out)) return 0;
        (*out)->type = 0x4;
        return 1;
    }
    else if (!memcmp(token, "CritBuildBuilding", sizeof("CritBuildBuilding"))) {
        if (!Tfendcnd_ParseBuildBuilding(reader, *out)) return 0;
        (*out)->type = 0x5;
        return 1;
    }
    else if (!memcmp(token, "CritBeginBuildBuilding", sizeof("CritBeginBuildBuilding"))) {
        if (!Tfendcnd_ParseBuildBuilding(reader, *out)) return 0;
        (*out)->type = 0x1b;
        return 1;
    }
    else if (!memcmp(token, "CritBuildUnit", sizeof("CritBuildUnit"))) {
        ProvisionalCriteria *crit = *out;
        char nameBuf[64];
        char errTok[64];
        int count;
        char *name;
        if (!Tfparse_ExpectOpenParen(reader)) return 0;
        if (!Tfparse_ReadStringToken(reader, nameBuf, 64)) {
            Tfparse_ReportExpected(reader, "", errTok);
            return 0;
        }
        if (!Tfparse_ReadIntegerToken(reader, errTok, &count)) {
            Tfparse_ReportExpected(reader, "", errTok);
            return 0;
        }
        if (!Tfparse_ExpectCloseParen(reader)) return 0;
        name = Game_DuplicateString(nameBuf);
        if (!name) {
            Game_Assert(1161, TFENDCND_SOURCE_PATH, "name");
        }
        crit->u.namedCount.field_04 = 0;
        crit->u.namedCount.field_08 = 0;
        crit->u.namedCount.count_14 = count;
        crit->u.namedCount.name = name;
        crit->u.namedCount.field_10 = 0;
        (*out)->type = 0x6;
        return 1;
    }
    else if (!memcmp(token, "CritMoveUnitsToRegion", sizeof("CritMoveUnitsToRegion"))) {
        ProvisionalCriteria *crit = *out;
        if (!Tfparse_ReadIntegerPair(reader, &crit->u.moveUnits.regionId, &crit->u.moveUnits.requiredCount)) return 0;
        crit->u.moveUnits.region = Region_FindById(crit->u.moveUnits.regionId);
        if (!crit->u.moveUnits.region) {
            g_reportFile = TFENDCND_SOURCE_PATH;
            g_reportLine = 1185;
            Game_Report(1, "Region %d does not exist", crit->u.moveUnits.regionId);
            return 0;
        }
        crit->u.moveUnits.unitIds = (ProvisionalGllList *)GLL_Create();
        if (!Tfparse_ReadLinkedIntegers(reader, crit->u.moveUnits.unitIds)) return 0;
        if (crit->u.moveUnits.requiredCount != 0) {
            crit->u.moveUnits.allowedLosses = crit->u.moveUnits.unitIds->count - crit->u.moveUnits.requiredCount;
        } else {
            crit->u.moveUnits.allowedLosses = 0;
        }
        (*out)->type = 0x7;
        return 1;
    }
    else if (!memcmp(token, "CritDestroyBuilding", sizeof("CritDestroyBuilding"))) {
        if (!parse_crit_destroy_list(reader, *out)) return 0;
        (*out)->type = 0x8;
        return 1;
    }
    else if (!memcmp(token, "CritTeamDestroyBuilding", sizeof("CritTeamDestroyBuilding"))) {
        if (!parse_crit_team_destroy_list(reader, *out)) return 0;
        (*out)->type = 0x23;
        return 1;
    }
    else if (!memcmp(token, "CritDestroyBuildingType", sizeof("CritDestroyBuildingType"))) {
        if (!parse_crit_named_type(reader, *out)) return 0;
        (*out)->type = 0x13;
        return 1;
    }
    else if (!memcmp(token, "CritKillUnitType", sizeof("CritKillUnitType"))) {
        if (!parse_crit_named_type(reader, *out)) return 0;
        (*out)->type = 0x1e;
        return 1;
    }
    else if (!memcmp(token, "CritDestroyUnit", sizeof("CritDestroyUnit"))) {
        if (!parse_crit_destroy_list(reader, *out)) return 0;
        (*out)->type = 0x9;
        return 1;
    }
    else if (!memcmp(token, "CritTeamDestroyUnit", sizeof("CritTeamDestroyUnit"))) {
        if (!parse_crit_team_destroy_list(reader, *out)) return 0;
        (*out)->type = 0x24;
        return 1;
    }
    else if (!memcmp(token, "CritCaptureUnit", sizeof("CritCaptureUnit"))) {
        if (!parse_crit_destroy_list(reader, *out)) return 0;
        (*out)->type = 0xa;
        return 1;
    }
    else if (!memcmp(token, "CritCollectMineral", sizeof("CritCollectMineral"))) {
        if (!Tfparse_ReadInteger(reader, &(*out)->u.ints.arg0)) return 0;
        (*out)->type = 0xb;
        return 1;
    }
    else if (!memcmp(token, "CritCollectWater", sizeof("CritCollectWater"))) {
        if (!Tfparse_ReadInteger(reader, &(*out)->u.ints.arg0)) return 0;
        (*out)->type = 0xc;
        return 1;
    }
    else if (!memcmp(token, "CritCollectResource", sizeof("CritCollectResource"))) {
        if (!Tfparse_ReadIntegerPair(reader, &(*out)->u.ints.arg1, &(*out)->u.ints.arg0)) return 0;
        (*out)->type = 0x20;
        return 1;
    }
    else if (!memcmp(token, "CritKillTeamUnits", sizeof("CritKillTeamUnits"))) {
        if (!Tfparse_ReadIntegerPair(reader, &(*out)->u.ints.arg0, &(*out)->u.ints.arg1)) return 0;
        (*out)->type = 0xd;
        return 1;
    }
    else if (!memcmp(token, "CritKillEnemyUnits", sizeof("CritKillEnemyUnits"))) {
        if (!Tfparse_ReadInteger(reader, &(*out)->u.ints.arg1)) return 0;
        (*out)->type = 0xe;
        return 1;
    }
    else if (!memcmp(token, "CritMoreUnitsThanEnemy", sizeof("CritMoreUnitsThanEnemy"))) {
        if (!Tfparse_ReadInteger(reader, &(*out)->u.ints.arg1)) return 0;
        (*out)->type = 0x14;
        return 1;
    }
    else if (!memcmp(token, "CritLessUnitsThanEnemy", sizeof("CritLessUnitsThanEnemy"))) {
        if (!Tfparse_ReadInteger(reader, &(*out)->u.ints.arg1)) return 0;
        (*out)->type = 0x15;
        return 1;
    }
    else if (!memcmp(token, "CritDestroyTeamBuildings", sizeof("CritDestroyTeamBuildings"))) {
        if (!Tfparse_ReadIntegerPair(reader, &(*out)->u.ints.arg0, &(*out)->u.ints.arg1)) return 0;
        (*out)->type = 0xf;
        return 1;
    }
    else if (!memcmp(token, "CritDestroyEnemyBuildings", sizeof("CritDestroyEnemyBuildings"))) {
        if (!Tfparse_ReadInteger(reader, &(*out)->u.ints.arg1)) return 0;
        (*out)->type = 0x10;
        return 1;
    }
    else if (!memcmp(token, "CritKillAll", sizeof("CritKillAll"))) {
        if (!Tfparse_ExpectEmptyParens(reader)) return 0;
        (*out)->type = 0x11;
        return 1;
    }
    else if (!memcmp(token, "CritKillAllAndAllies", sizeof("CritKillAllAndAllies"))) {
        if (!Tfparse_ExpectEmptyParens(reader)) return 0;
        (*out)->type = 0x12;
        return 1;
    }
    else if (!memcmp(token, "CritTimer", sizeof("CritTimer"))) {
        if (!Tfparse_ReadInteger(reader, &(*out)->u.ints.arg0)) return 0;
        (*out)->type = 0x16;
        return 1;
    }
    else if (!memcmp(token, "CritTimerGame", sizeof("CritTimerGame"))) {
        if (!Tfparse_ReadInteger(reader, &(*out)->u.ints.arg0)) return 0;
        (*out)->type = 0x17;
        return 1;
    }
    else if (!memcmp(token, "CritHaveCredits", sizeof("CritHaveCredits"))) {
        if (!Tfparse_ReadInteger(reader, &(*out)->u.ints.arg0)) return 0;
        (*out)->type = 0x1c;
        return 1;
    }
    else if (!memcmp(token, "CritFlag", sizeof("CritFlag"))) {
        if (!Tfparse_ReadInteger(reader, &(*out)->u.ints.arg1)) return 0;
        (*out)->type = 0x22;
        return 1;
    }
    else if (!memcmp(token, "CritStealPlan", sizeof("CritStealPlan"))) {
        ProvisionalCriteria *crit = *out;
        char argTok[64];
        int player;
        char *name;
        if (!Tfparse_ExpectOpenParen(reader)) return 0;
        if (!Tfparse_ReadIntegerToken(reader, argTok, &player)) {
            Tfparse_ReportExpected(reader, "", argTok);
            return 0;
        }
        if (!Tfparse_ReadStringToken(reader, argTok, 64)) {
            Tfparse_ReportExpected(reader, "", argTok);
            return 0;
        }
        if (!Tfparse_ExpectCloseParen(reader)) return 0;
        name = (char *)Game_Allocate(strlen(argTok) + 1);
        if (!name) {
            Game_Assert(1335, TFENDCND_SOURCE_PATH, "name");
        }
        strcpy(name, argTok);
        crit->u.stealPlan.player = (unsigned char)player;
        crit->u.stealPlan.name = name;
        crit->u.stealPlan.field_08 = 0;
        (*out)->type = 0x18;
        return 1;
    }
    else {
        g_tfparseErrorFile = TFENDCND_SOURCE_PATH;
        g_tfparseErrorLine = 801;
        Tfparse_ReportError(reader, "Invalid criteria");
    }

    return 1;
}
