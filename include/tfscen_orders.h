#pragma once

/* Shared declarations for Tfscen.c unit-order parsers (GOG 2.1.0.46 DKREIGN.EXE).
 * Reconciles the C89 int-returning parser ABI (clearing full EAX on failure paths)
 * with the canonical void __fastcall order setter at RVA 0xa1ff0.
 */

#include "game_report.h"
#include "text_reader.h"
#include "tfparse.h"

struct SquadMember;

#ifdef __cplusplus
extern "C" {
#endif

extern int g_tfscenCurrentTeam; /* RVA 0x317a88 */

/* String literals for @Tfscen_ParseAutoMoveOrder@8 (RVA 0xa9380). */
extern const char g_tfscenSetAutoMoveKeyword[];        /* RVA 0x1f7890: "SetSOrderAutoMove" */
extern const char g_tfscenSetAutoMoveExpected[];       /* RVA 0x1f78a4: "SetSOrderAutoMove" */
extern const char g_tfscenSetAutoMoveUnitIdExpected[]; /* RVA 0x1f78b8: "" */
extern const char g_tfscenSetAutoMoveModeExpected[];   /* RVA 0x1f78bc: "" */
extern const char g_tfscenSetAutoMoveInvalidUnitFile[];/* RVA 0x1f78c0: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c" */
extern const char g_tfscenSetAutoMoveInvalidUnitFmt[]; /* RVA 0x1f78e4 */
extern const char g_tfscenSetAutoMoveRangeFile[];      /* RVA 0x1f7918: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c" */
extern const char g_tfscenSetAutoMoveRangeFmt[];       /* RVA 0x1f793c */

unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
struct SquadMember *__fastcall Unit_FindByIdAndTeam(int unitId, int team);

/* Canonical void __fastcall order setter admitted at RVA 0xa1ff0 (src/unitact_set_order18.cpp). */
void __fastcall provisional_Unitact_c_routine_at_0xa1ff0(struct SquadMember *unit, int mode);

/* C89 int-returning scenario parser at RVA 0xa9380 ([0xa9380, 0xa94bf), 319 B). */
int __fastcall Tfscen_ParseAutoMoveOrder(TextReader *reader, int skipKeyword);

#ifdef __cplusplus
}
#endif
