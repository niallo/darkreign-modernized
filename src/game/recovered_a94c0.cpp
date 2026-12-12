// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA 0xa94c0.
// Names and incomplete record types are provisional. Only offset 0x110 is observed.
struct Parser { unsigned char unknown_000[0x110]; int line; };
struct Record;
extern "C" {
int __fastcall Tfparse_ExpectToken(Parser *, const char *, char *);
void __fastcall Tfparse_ReportExpected(Parser *, const char *, const char *);
int __fastcall Tfparse_ExpectOpenParen(Parser *);
int __fastcall Tfparse_ReadIntegerToken(Parser *, char *, int *);
int __fastcall Tfparse_ReadStringToken(Parser *, char *, int);
int __fastcall Tfparse_ExpectCloseParen(Parser *);
Record * __fastcall Unit_FindByIdAndTeam(int, int);
int __fastcall Unit_BeginLocalTrail(Record *, int);
void __cdecl Game_Report(int, const char *, ...);
// The retail slot is _strcmpi, distinct from _stricmp. VC4.2 canonicalizes
// a direct _strcmpi declaration to _stricmp, so use the actual import view.
extern int (__cdecl *_imp___strcmpi)(const char *, const char *);
extern int g_tfscenCurrentTeam;
extern const char *g_reportFile;
extern int g_reportLine;
extern const char *g_tfscenTrailDirections[2];
extern const char *g_tfscenTrailModes[3];
extern const char text_1f796c[];
extern const char text_1f797c[];
extern const char text_1f798c[];
extern const char text_1f7990[];
extern const char text_1f79b4[];
extern const char text_1f79e8[];
extern const char text_1f7a0c[];
extern const char text_1f7a48[];
extern const char text_1f7a6c[];
extern const char text_1f7aa0[];
extern const char text_1f7aa8[];
extern const char text_1f7acc[];
}
inline int find_name(const char *name, const char **table, int count)
{
    int i = 0;
    const char **p = table;
    for (; p < table + count; ++p, ++i)
        if (!_imp___strcmpi(*p, name)) break;
    return i == count ? -1 : i;
}
extern "C" int __fastcall provisional_Tfscen_c_routine_at_0xa94c0(Parser *parser, int already_read)
{
    char token[64];
    char operation[64];
    char kind[64];
    char mode[64];
    int id;
    Record *record;
    if (!already_read && !Tfparse_ExpectToken(parser, text_1f796c, token)) {
        Tfparse_ReportExpected(parser, text_1f797c, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(parser)) return 0;
    if (!Tfparse_ReadIntegerToken(parser, token, &id)) {
        Tfparse_ReportExpected(parser, text_1f798c, token);
        return 0;
    }
    if (!Tfparse_ReadStringToken(parser, operation, 64)) return 0;
    if (!Tfparse_ReadStringToken(parser, kind, 64)) return 0;
    if (!Tfparse_ReadStringToken(parser, mode, 64)) return 0;
    if (!Tfparse_ExpectCloseParen(parser)) return 0;
    record = Unit_FindByIdAndTeam(id, g_tfscenCurrentTeam);
    if (!record) {
        g_reportFile = text_1f7990;
        g_reportLine = 1283;
        Game_Report(1, text_1f79b4, parser->line, id);
        return 0;
    }
    int mode_index = find_name(mode, g_tfscenTrailDirections, 2);
    if (mode_index == -1) {
        g_reportFile = text_1f79e8;
        g_reportLine = 1290;
        Game_Report(1, text_1f7a0c, parser->line, mode);
        return 0;
    }
    int kind_index = find_name(kind, g_tfscenTrailModes, 3);
    if (kind_index == -1) {
        g_reportFile = text_1f7a48;
        g_reportLine = 1297;
        Game_Report(1, text_1f7a6c, parser->line, kind);
        return 0;
    }
    if (_imp___strcmpi(operation, text_1f7aa0)) {
        g_reportFile = text_1f7aa8;
        g_reportLine = 1303;
        Game_Report(1, text_1f7acc, parser->line, operation);
        return 0;
    }
    return Unit_BeginLocalTrail(record, kind_index);
}
