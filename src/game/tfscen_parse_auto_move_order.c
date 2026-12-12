/* GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0xa9380..0xa94bf (319 bytes).
 * Original C89 unit: D:\Dev\Projects\DarkReign\Tfscen.c (diagnostic paths at
 * 0x1f78c0 and 0x1f7918, lines 1229 and 1234).
 * Parses: SetSOrderAutoMove(unitId mode)
 * Compiled as C89 because retail falls off the end of this int-returning
 * function without a trailing return statement.
 */

#include "retail_strings.h"
#include "tfscen_orders.h"

int __fastcall Tfscen_ParseAutoMoveOrder(TextReader *reader, int skipKeyword) {
    int mode;
    int unitId;
    char token[64];
    struct SquadMember *unit;

    if (!skipKeyword &&
        !Tfparse_ExpectToken(reader, DR_STR(g_tfscenSetAutoMoveKeyword, "SetSOrderAutoMove"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfscenSetAutoMoveExpected, "SetSOrderAutoMove"), token);
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &unitId)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfscenSetAutoMoveUnitIdExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &mode)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfscenSetAutoMoveModeExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    unit = Unit_FindByIdAndTeam(unitId, g_tfscenCurrentTeam);
    if (!unit) {
        g_reportFile = DR_STR(g_tfscenSetAutoMoveInvalidUnitFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_reportLine = 1229;
        Game_Report(1, DR_STR(g_tfscenSetAutoMoveInvalidUnitFmt, "line %d: SetSOrderAutomove has invalid unit id [%d]"), reader->line, unitId);
    } else if (mode >= 0 && mode <= 2) {
        provisional_Unitact_c_routine_at_0xa1ff0(unit, mode);
    } else {
        g_reportFile = DR_STR(g_tfscenSetAutoMoveRangeFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_reportLine = 1234;
        Game_Report(1, DR_STR(g_tfscenSetAutoMoveRangeFmt, "line %d: automove order is out of range [%d]"), reader->line, mode);
    }
}
