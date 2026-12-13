#include "player_path.h"
#include "unit.h"
#include "unit_part.h"

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned g_gameTick;
unsigned __fastcall PathRequest_NextId();
void __fastcall UnitPart_ResetMotion(UnitPart *part);
void __fastcall Unit_RequestMove(SquadMember *unit, int x, int y, unsigned request);
void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern const char g_moveUnitCondition[] = "u";
extern const char g_moveUnitFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitact.c";
extern const char g_moveMinXCondition[] = "destx > 0";
extern const char g_moveMinXFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitact.c";
extern const char g_moveMinYCondition[] = "desty > 0";
extern const char g_moveMinYFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitact.c";
extern const char g_moveMaxXCondition[] = "destx < mapsizex";
extern const char g_moveMaxXFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitact.c";
extern const char g_moveMaxYCondition[] = "desty < mapsizey";
extern const char g_moveMaxYFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitact.c";
}

static void moveTo(SquadMember *unit, int x, int y, bool direct) {
    if (!unit)
        Game_Assert(491, g_moveUnitFile, g_moveUnitCondition);
    if (x <= 0)
        Game_Assert(492, g_moveMinXFile, g_moveMinXCondition);
    if (y <= 0)
        Game_Assert(493, g_moveMinYFile, g_moveMinYCondition);
    if (x >= g_mapWidth)
        Game_Assert(494, g_moveMaxXFile, g_moveMaxXCondition);
    if (y >= g_mapHeight)
        Game_Assert(495, g_moveMaxYFile, g_moveMaxYCondition);

    unsigned request = PathRequest_NextId();
    for (UnitPart *part = unit->parts; part; part = part->next)
        UnitPart_ResetMotion(part);
    if (direct) PlayerPath::markMove(unit, request);
    Unit_RequestMove(unit, x, y, request);
    unit->order = 2;
    unit->orderTick = g_gameTick;
    unit->destinationX = x;
    unit->destinationY = y;
    unit->moveRequest = request;
    unit->field6c = 0;
}

extern "C" void __fastcall Unit_MoveTo(SquadMember *unit, int x, int y) {
    moveTo(unit, x, y, false);
}

extern "C" void __fastcall Unit_PlayerMoveTo(SquadMember *unit, int x, int y) {
    moveTo(unit, x, y, true);
}
