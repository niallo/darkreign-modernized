#include <string.h>
#include "unit_type.h"

extern "C" {
int g_unitTypeCount = 0;
UnitType g_unitTypes[200];
extern const char g_getUnitTypeCondition[] = "i>=0 && i<nrunittypes";
extern const char g_getUnitTypeFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
void __fastcall Game_Assert(int line, const char *file, const char *condition);

UnitType *__fastcall Units_FindUnitType(const char *name) {
    int i = 0;
    if (g_unitTypeCount > 0) {
        do {
            if (_stricmp(name, g_unitTypes[i].name) == 0)
                return &g_unitTypes[i];
        } while (++i < g_unitTypeCount);
    }
    return 0;
}

UnitType *__fastcall Units_GetUnitType(int i) {
    if (i < 0 || i >= g_unitTypeCount)
        Game_Assert(1109, g_getUnitTypeFile, g_getUnitTypeCondition);
    return &g_unitTypes[i];
}

int __fastcall Units_UnitTypeCount() {
    return g_unitTypeCount;
}
}

#include "unitinit.h"

#include "sprite.h"

extern "C" {
void __fastcall UnitType_ReleaseSprites(UnitType *type) {
    if (type->menuSprite) {
        Sprite_Release(type->menuSprite);
        type->menuSprite = 0;
    }
    if (type->fielda8Sprite) {
        Sprite_Release(type->fielda8Sprite);
        type->fielda8Sprite = 0;
    }
}
}

#include "unit.h"
#include "unit_part.h"
#include "team_data.h"

struct SortDisplayElement;

extern "C" {
void __fastcall Prereq_RemoveUnit(unsigned short id, unsigned char team);
void __fastcall Unit_UnlinkTileOccupant(SquadMember *unit);
void __fastcall UnitPart_Hide(UnitPart *part);
void __fastcall SortDisplay_Hide(SortDisplayElement *element);
extern const char g_unitTileRemoveCondition[] = "u";
extern const char g_unitTileRemoveFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char g_unitTileRemoveTeamCondition[] = "u->team>=0 && u->team<TEAM_MAXTEAMS";
extern const char g_unitTileRemoveTeamFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char g_unitTileRemoveMoveCondition[] = "u->movemode>=0 && u->movemode<MM_MAXIMUM";
extern const char g_unitTileRemoveMoveFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char g_unitTileRemoveOnMapCondition[] = "u->onmap";
extern const char g_unitTileRemoveOnMapFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char g_unitTeamRemoveCondition[] = "u";
extern const char g_unitTeamRemoveFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char g_unitTeamRemoveHeadCondition[] = "*first";
extern const char g_unitTeamRemoveHeadFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char g_unitTeamInsertCondition[] = "u";
extern const char g_unitTeamInsertFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
}

static inline SquadMember *&teamNext(SquadMember *unit) {
    return *reinterpret_cast<SquadMember **>(reinterpret_cast<unsigned char *>(unit) + 736);
}

static inline SquadMember *&teamPrevious(SquadMember *unit) {
    return *reinterpret_cast<SquadMember **>(reinterpret_cast<unsigned char *>(unit) + 744);
}

static inline SquadMember **teamUnitHead(unsigned team, int offset) {
    return reinterpret_cast<SquadMember **>(g_teamData[team].unknownE0) + offset;
}

static inline void unlinkTeamUnit(SquadMember *unit, SquadMember **first) {
    if (!unit)
        Game_Assert(63, g_unitTeamRemoveFile, g_unitTeamRemoveCondition);
    if (!*first)
        Game_Assert(64, g_unitTeamRemoveHeadFile, g_unitTeamRemoveHeadCondition);
    if (teamPrevious(unit))
        teamNext(teamPrevious(unit)) = teamNext(unit);
    if (teamNext(unit))
        teamPrevious(teamNext(unit)) = teamPrevious(unit);
    if (*first == unit)
        *first = teamNext(unit);
    teamNext(unit) = 0;
}

static inline void linkTeamUnit(SquadMember *unit, SquadMember **first) {
    if (!unit)
        Game_Assert(85, g_unitTeamInsertFile, g_unitTeamInsertCondition);
    SquadMember *next = *first;
    teamPrevious(unit) = 0;
    teamNext(unit) = next;
    if (*first)
        teamPrevious(*first) = unit;
    *first = unit;
}

extern "C" void __fastcall Unit_RemoveFromTile(SquadMember *unit) {
    if (!unit)
        Game_Assert(1289, g_unitTileRemoveFile, g_unitTileRemoveCondition);
    if (unit->teamIndex >= 9)
        Game_Assert(1290, g_unitTileRemoveTeamFile, g_unitTileRemoveTeamCondition);
    if (unit->field08 < 0 || unit->field08 >= 5)
        Game_Assert(1291, g_unitTileRemoveMoveFile, g_unitTileRemoveMoveCondition);
    if (!(unit->flags & 2))
        Game_Assert(1292, g_unitTileRemoveOnMapFile, g_unitTileRemoveOnMapCondition);

    unit->flags &= ~2u;
    Prereq_RemoveUnit(*reinterpret_cast<const unsigned short *>(unit->type->unknownfa0 + 2), unit->teamIndex);

    for (UnitPart *part = unit->parts; part; part = part->next)
        UnitPart_Hide(part);
    SortDisplayElement *display =
        *reinterpret_cast<SortDisplayElement **>(reinterpret_cast<unsigned char *>(unit) + 784);
    if (display)
        SortDisplay_Hide(display);
    Unit_UnlinkTileOccupant(unit);

    unlinkTeamUnit(unit, teamUnitHead(unit->teamIndex, unit->field08 + 1));
    teamPrevious(unit) = 0;
    linkTeamUnit(unit, teamUnitHead(unit->teamIndex, 0));
}

#include "game_report.h"
#include "unit.h"
#include "unit_type.h"

struct MapElement;

#pragma pack(push, 2)
struct MapOccupantHead {
    SquadMember *head;
};
#pragma pack(pop)

extern "C" {
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
void **dr_map_tile_head_slot(int x, int y);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Fog_RemoveUnitCoverage(SquadMember *unit);
void __fastcall Fog_NotifyUnitRemoved(SquadMember *unit, int x, int y);
extern const char g_tileUnlinkCondition[] = "u";
extern const char g_tileUnlinkFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char g_tileUnlinkLookupFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char g_tileUnlinkOwnedFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char g_tileUnlinkOwnedFormat[] = "%s (%d) unclaimed %d,%d but owned by %s (%d)";
extern const char g_tileUnlinkVacantFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char g_tileUnlinkVacantFormat[] = "%s (%d) unclaimed %d,%d but tile is vacant";
}

static inline SquadMember *&tileNext(SquadMember *unit) {
    return *reinterpret_cast<SquadMember **>(reinterpret_cast<unsigned char *>(unit) + 768);
}

static inline SquadMember *&tilePrevious(SquadMember *unit) {
    return *reinterpret_cast<SquadMember **>(reinterpret_cast<unsigned char *>(unit) + 776);
}

static inline void reportTileUnlinkFailure(SquadMember *unit, SquadMember *occupant) {
    if (occupant && occupant->moveLevel == unit->moveLevel) {
        g_reportFile = g_tileUnlinkOwnedFile;
        g_reportLine = 188;
        Game_Report(1, g_tileUnlinkOwnedFormat, unit->type->symbol, unit->id, unit->x, unit->y,
                    occupant->type->symbol, occupant->id);
        return;
    }
    g_reportFile = g_tileUnlinkVacantFile;
    g_reportLine = 198;
    Game_Report(1, g_tileUnlinkVacantFormat, unit->type->symbol, unit->id, unit->x, unit->y);
}

extern "C" void __fastcall Unit_UnlinkTileOccupant(SquadMember *unit) {
    if (!unit)
        Game_Assert(154, g_tileUnlinkFile, g_tileUnlinkCondition);
    (void)Line_MapElementAt(unit->x, unit->y, g_tileUnlinkLookupFile, 157);
    SquadMember **tileHeadSlot =
        reinterpret_cast<SquadMember **>(dr_map_tile_head_slot(unit->x, unit->y));
    SquadMember *occupant = *tileHeadSlot;
    while (occupant && occupant->moveLevel < unit->moveLevel)
        occupant = tileNext(occupant);

    goto checkOccupant;
unlinkOccupant:
    {
        SquadMember *previous = tilePrevious(unit);
        SquadMember **next = &tileNext(unit);
        if (previous)
            tileNext(previous) = *next;
        else
            *tileHeadSlot = *next;
        if (*next)
            tilePrevious(*next) = tilePrevious(unit);
        *next = 0;
        tilePrevious(unit) = 0;
        Fog_RemoveUnitCoverage(unit);
        Fog_NotifyUnitRemoved(unit, unit->x, unit->y);
        return;
    }
checkOccupant:
    if (occupant == unit)
        goto unlinkOccupant;
    reportTileUnlinkFailure(unit, occupant);
}

extern "C" {
void __fastcall Prereq_AddUnit(unsigned short id, unsigned char team);
void __fastcall Unit_LinkTileOccupant(SquadMember *unit);
void __fastcall UnitPart_Show(UnitPart *part);
void __fastcall SortDisplay_Show(SortDisplayElement *element);
void __fastcall Unit_RefreshMotion(SquadMember *unit);
void __fastcall Unit_RefreshPartLayers(SquadMember *unit);
extern const char g_unitTileAddCondition[];
extern const char g_unitTileAddFile[];
extern const char g_unitTileAddTeamCondition[];
extern const char g_unitTileAddTeamFile[];
extern const char g_unitTileAddMoveCondition[];
extern const char g_unitTileAddMoveFile[];
extern const char g_unitTileAddOnMapCondition[];
extern const char g_unitTileAddOnMapFile[];
}

extern "C" void __fastcall Unit_AddToTile(SquadMember *unit) {
    if (!unit)
        Game_Assert(1253, g_unitTileAddFile, g_unitTileAddCondition);
    if (unit->teamIndex >= 9)
        Game_Assert(1254, g_unitTileAddTeamFile, g_unitTileAddTeamCondition);
    if (unit->field08 < 0 || unit->field08 >= 5)
        Game_Assert(1255, g_unitTileAddMoveFile, g_unitTileAddMoveCondition);
    if (unit->flags & 2)
        Game_Assert(1256, g_unitTileAddOnMapFile, g_unitTileAddOnMapCondition);
    Prereq_AddUnit(*reinterpret_cast<const unsigned short *>(unit->type->unknownfa0 + 2), unit->teamIndex);
    unlinkTeamUnit(unit, teamUnitHead(unit->teamIndex, 0));
    teamPrevious(unit) = 0;
    linkTeamUnit(unit, teamUnitHead(unit->teamIndex, unit->field08 + 1));
    Unit_LinkTileOccupant(unit);
    unit->flags |= 2;
    for (UnitPart *part = unit->parts; part; part = part->next)
        UnitPart_Show(part);
    SortDisplayElement *display =
        *reinterpret_cast<SortDisplayElement **>(reinterpret_cast<unsigned char *>(unit) + 784);
    if (display)
        SortDisplay_Show(display);
    Unit_RefreshMotion(unit);
    Unit_RefreshPartLayers(unit);
}
