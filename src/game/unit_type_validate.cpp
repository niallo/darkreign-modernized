#include "unit_type.h"
#include "game_report.h"

// Provisional validation routine, decoded GOG 2.1.0.46 RVA 0x74000.
// Unnamed fields use scalar views into the shared layout; no new layout is asserted.
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern const char data_1e7bb4[];
extern const char data_1e7bb8[];
extern const char data_1e7be0[];
extern const char data_1e7c08[];
extern const char data_1e7c28[];
extern const char data_1e7c50[];
extern const char data_1e7c68[];
extern const char data_1e7c90[];
extern const char data_1e7ca4[];
extern const char data_1e7ccc[];
extern const char data_1e7ce4[];
extern const char data_1e7d0c[];
extern const char data_1e7d28[];
extern const char data_1e7d50[];
extern const char data_1e7d68[];
extern const char data_1e7d90[];
extern const char data_1e7da8[];
extern const char data_1e7dd0[];
extern const char data_1e7de4[];
extern const char data_1e7e0c[];
extern const char data_1e7e20[];
extern const char data_1e7e48[];
extern const char data_1e7e70[];
extern const char data_1e7e98[];
}

extern "C" int __fastcall UnitType_Validate(UnitType *ut)
{
    if (!ut) Game_Assert(1353, data_1e7bb8, data_1e7bb4);
    if (!ut->name[0]) {
        g_reportFile = data_1e7be0;
        g_reportLine = 1357;
        Game_Report(1, data_1e7c08);
        return 0;
    }
    if (!ut->symbol[0]) {
        g_reportFile = data_1e7c28;
        g_reportLine = 1363;
        Game_Report(1, data_1e7c50, ut->name);
        return 0;
    }
    if (!ut->unknown84[0]) {
        g_reportFile = data_1e7c68;
        g_reportLine = 1369;
        Game_Report(1, data_1e7c90, ut->name);
        return 0;
    }
    if (!ut->menuSprite) {
        g_reportFile = data_1e7ca4;
        g_reportLine = 1375;
        Game_Report(1, data_1e7ccc, ut->name);
        return 0;
    }
    if (!ut->unknownac[0]) {
        g_reportFile = data_1e7ce4;
        g_reportLine = 1381;
        Game_Report(1, data_1e7d0c, ut->name);
        return 0;
    }
    if (!ut->effects) {
        g_reportFile = data_1e7d28;
        g_reportLine = 1387;
        Game_Report(1, data_1e7d50, ut->name);
        return 0;
    }
    if (ut->defenseType == 255) {
        g_reportFile = data_1e7d68;
        g_reportLine = 1393;
        Game_Report(1, data_1e7d90, ut->name);
        return 0;
    }
    if (!ut->partinfo.count) {
        g_reportFile = data_1e7da8;
        g_reportLine = 1399;
        Game_Report(1, data_1e7dd0, ut->name);
        return 0;
    }
    if (!*(unsigned short *)(ut->unknownfa0 + 2)) {
        g_reportFile = data_1e7de4;
        g_reportLine = 1405;
        Game_Report(1, data_1e7e0c, ut->name);
        return 0;
    }
    if ((ut->flags & 8) && !(ut->flags & 0x400)) {
        g_reportFile = data_1e7e20;
        g_reportLine = 1411;
        Game_Report(1, data_1e7e48, ut->name);
        return 0;
    }
    if ((ut->flags & 4) && !(ut->flags & 0x400)) {
        g_reportFile = data_1e7e70;
        g_reportLine = 1417;
        Game_Report(1, data_1e7e98, ut->name);
        return 0;
    }
    return 1;
}
