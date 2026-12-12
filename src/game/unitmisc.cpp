#include "cre.h"
#include "unit.h"

struct EffectType {
    unsigned char unknown00[0x164];
    int index;
};

#include "part_type.h"

#include "unit_part.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern const char g_FlyersUnitCondition[] = "unit";
extern const char g_FlyersUnitFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_FlyersPartCondition[] = "part";
extern const char g_FlyersPartFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_FlyersTypeCondition[] = "part_type";
extern const char g_FlyersTypeFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_FlyersCountCondition[] = "(part_type->nrweapons < 5) && (part_type->nrweapons >= 0)";
extern const char g_FlyersCountFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_GroundUnitCondition[] = "unit";
extern const char g_GroundUnitFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_GroundPartCondition[] = "part";
extern const char g_GroundPartFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_GroundTypeCondition[] = "part_type";
extern const char g_GroundTypeFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_GroundCountCondition[] = "(part_type->nrweapons < 5) && (part_type->nrweapons >= 0)";
extern const char g_GroundCountFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
}

static inline int withinWeaponSlots(int index, int count);

extern "C" unsigned char __fastcall SquadMember_CanShootFlyers(SquadMember *unit) {
    if (!unit)
        Game_Assert(2674, g_FlyersUnitFile, g_FlyersUnitCondition);
    UnitPart *part = unit->parts;
    if (!part)
        Game_Assert(2678, g_FlyersPartFile, g_FlyersPartCondition);
    while (part) {
        PartType *type = part->type;
        if (!type)
            Game_Assert(2684, g_FlyersTypeFile, g_FlyersTypeCondition);

        int i = 0;
        if (type->weaponCount >= 5 || type->weaponCount < 0)
            Game_Assert(2688, g_FlyersCountFile, g_FlyersCountCondition);
        for (; withinWeaponSlots(i, type->weaponCount); ++i) {
            WeaponDefinition *weapon = type->weapons[i].weapon;
            if (weapon && weapon->canShootFlyers)
                return 1;
        }
        part = part->next;
    }
    return 0;
}

static inline int withinWeaponSlots(int index, int count) {
    return index < count;
}

extern "C" unsigned char __fastcall SquadMember_CanShootGround(SquadMember *unit) {
    UnitPart *part;
    PartType *type;
    int i;
    if (!unit)
        Game_Assert(2715, g_GroundUnitFile, g_GroundUnitCondition);
    part = unit->parts;
    if (!part)
        Game_Assert(2719, g_GroundPartFile, g_GroundPartCondition);
    while (part) {
        type = part->type;
        if (!type)
            Game_Assert(2725, g_GroundTypeFile, g_GroundTypeCondition);

        i = 0;
        if (type->weaponCount >= 5 || type->weaponCount < 0)
            Game_Assert(2729, g_GroundCountFile, g_GroundCountCondition);
        const int weaponCount = type->weaponCount;
        for (; withinWeaponSlots(i, weaponCount); ++i) {
            WeaponDefinition *weapon = type->weapons[i].weapon;
            if (weapon && weapon->canShootGround)
                return 1;
        }
        part = part->next;
    }
    return 0;
}

#include "unit_type.h"

extern "C" int __fastcall Unit_SharesRegion(SquadMember *unit, int x, int y) {
    const int posX = unit->x;
    const int posY = unit->y;
    unsigned short current, destination;
    const int effect = unit->type->effects->index;
    current = RegionGrid_LookupEffect(effect, posX, posY);
    destination = RegionGrid_LookupEffect(effect, x, y);
    return current == destination;
}

extern "C" int __fastcall Unit_GetRegion(SquadMember *unit) {
    UnitType *type = unit->type;
    EffectType *effects = type->effects;
    int effect = effects->index;
    int x = unit->x;
    int y = unit->y;
    return RegionGrid_LookupEffect(effect, x, y);
}

#include "game_report.h"

extern "C" {
extern const char g_moveLevelUnknownFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_moveLevelUnknownFormat[] = "Unknown move mode [%d]";
}

extern "C" int __fastcall Unit_MoveLevelForType(int moveType) {
    switch (moveType) {
        default:
            g_reportFile = g_moveLevelUnknownFile;
            g_reportLine = 388;
            Game_Report(1, g_moveLevelUnknownFormat, moveType);
            return 1;
        case 0: return 0;
        case 1: return 1;
        case 2: return 1;
        case 3: return 1;
        case 4: return 2;
    }
}


extern "C" {
void __fastcall Unit_SetPartRenderLayer(SquadMember *unit, int layer);
void __fastcall Unit_UpdatePartMotion(SquadMember *unit);
void __fastcall Unit_UpdatePartPalette(SquadMember *unit);

extern const char g_unitLayerCondition[] = "u";
extern const char g_unitLayerFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_unitLayerCheckCondition[] = "u";
extern const char g_unitLayerCheckFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_unitLayerModeFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_unitLayerModeFormat[] = "Unknown move mode [%d]";
}

static inline int unitMoveType(SquadMember *unit) {
    if (!unit)
        Game_Assert(329, g_unitLayerCheckFile, g_unitLayerCheckCondition);
    return unit->field08;
}

extern "C" void __fastcall Unit_RefreshPartLayers(SquadMember *unit) {
    if (!unit)
        Game_Assert(2116, g_unitLayerFile, g_unitLayerCondition);
    switch (unitMoveType(unit)) {
        default:
            g_reportFile = g_unitLayerModeFile;
            g_reportLine = 354;
            Game_Report(1, g_unitLayerModeFormat, unit->field08);
            Unit_SetPartRenderLayer(unit, 0);
            break;
        case 0: Unit_SetPartRenderLayer(unit, 5); break;
        case 1: Unit_SetPartRenderLayer(unit, 2); break;
        case 2: Unit_SetPartRenderLayer(unit, 4); break;
        case 3: Unit_SetPartRenderLayer(unit, 2); break;
        case 4: Unit_SetPartRenderLayer(unit, 0); break;
    }
}

extern "C" void __fastcall Unit_RefreshMotion(SquadMember *unit) {
    Unit_UpdatePartMotion(unit);
    Unit_UpdatePartPalette(unit);
}

struct MapElement;
extern "C" MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
extern "C" void **dr_map_tile_head_slot(int x, int y);

static inline SquadMember *nextTileOccupant(const SquadMember *unit) {
    // Unitmisc follows the tile link beyond the shared SquadMember view (arm64: 768).
    const unsigned char *record = reinterpret_cast<const unsigned char *>(unit);
    return *reinterpret_cast<SquadMember *const *>(record + 768);
}

extern "C" {
void __fastcall Game_ReportStack();
extern const char g_tileLevelCondition[] = "level>=0 && level<ML_MAX";
extern const char g_tileLevelFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_tileLookupFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_tileDeadUnitFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_tileDeadUnitFormat[] = "Dead unit on the map [%s] (%d,%d) (%d,%d)";
extern const char g_tileConfusedUnitFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_tileConfusedUnitFormat[] = "Unit was confused [%s] (%d,%d) (%d,%d)";
}

extern "C" SquadMember *__fastcall Unit_AtTile(int level, int x, int y) {
    if (level < 0 || level >= 3)
        Game_Assert(221, g_tileLevelFile, g_tileLevelCondition);
    (void)Line_MapElementAt(x, y, g_tileLookupFile, 223);
    SquadMember *unit = reinterpret_cast<SquadMember *>(*dr_map_tile_head_slot(x, y));
    while (unit && unit->moveLevel != level)
        unit = nextTileOccupant(unit);
    if (unit) {
        if (unit->id == -1) {
            g_reportFile = g_tileDeadUnitFile;
            g_reportLine = 232;
            Game_Report(1, g_tileDeadUnitFormat, unit->type->symbol, x, y, unit->x, unit->y);
            Game_ReportStack();
            return 0;
        }
        if (!(unit->flags & 2)) {
            g_reportFile = g_tileConfusedUnitFile;
            g_reportLine = 240;
            Game_Report(1, g_tileConfusedUnitFormat, unit->type->symbol, x, y, unit->x, unit->y);
            Game_ReportStack();
            unit = 0;
        }
    }
    return unit;
}

#include "map_element.h"

extern "C" {
int __fastcall Map_IsInteriorTile(int x, int y);
int __fastcall UnitType_GetTilePassability(UnitType *type, int x, int y,
                                            int *speed, int *maxSlope);
char g_searchUnitCondition[] = "u";
char g_searchUnitFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
char g_searchTerrainFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
}

static inline int canUseSearchTile(SquadMember *unit, int x, int y) {
    if (!unit)
        Game_Assert(125, g_searchUnitFile, g_searchUnitCondition);
    int valid = Map_IsInteriorTile(x, y) && !Unit_AtTile(unit->moveLevel, x, y)
        && UnitType_GetTilePassability(unit->type, x, y, 0, 0);
    if (valid && unit->moveLevel == 1) {
        const MapElement *tile = Line_MapElementAt(x, y, g_searchTerrainFile, 138);
        int terrain = (unsigned short)((tile->words[6] & 0x3e0) >> 5);
        valid = terrain != 5 && terrain != 2;
    }
    return valid;
}

extern "C" int __fastcall provisional_sub_6d940(SquadMember *unit, int x, int y,
                                                 int *outX, int *outY, int radius) {
    int distance, dy;
    for (distance = 0; distance <= radius; ++distance) {
        for (dy = 0; dy <= distance; ++dy) {
            int dx = distance - dy;
            *outX = x + dx;
            *outY = y + dy;
            if (canUseSearchTile(unit, *outX, *outY))
                return 1;
            *outX = x + dx;
            *outY = y - dy;
            if (canUseSearchTile(unit, *outX, *outY))
                return 1;
            *outX = x - dx;
            *outY = y + dy;
            if (canUseSearchTile(unit, *outX, *outY))
                return 1;
            *outX = x - dx;
            *outY = y - dy;
            if (canUseSearchTile(unit, *outX, *outY))
                return 1;
        }
    }
    return 0;
}

#include "team_data.h"

struct UnitListCursor { unsigned state[16]; };
struct UnitList;

extern "C" {
extern const char changeTeamUnit[], changeTeamRange[], clearOrderUnit[];
extern const char retail_source_path_001e625c[], retail_source_path_001e62a8[];
extern const char assertClearFile[];
void __fastcall provisional_sub_41cf0(SquadMember *);
void __fastcall Unit_RemoveFromTile(SquadMember *);
void __fastcall Unit_SetTeam(SquadMember *, int);
void __fastcall provisional_sub_a0e40(SquadMember *);
void __fastcall provisional_sub_56590(void *);
void __fastcall Unit_AddToTile(SquadMember *);
void __fastcall Ai_RegisterUnitParticipation(SquadMember *);
void __fastcall provisional_sub_6b7d0(UnitListCursor *, UnitList *);
SquadMember *__fastcall provisional_Iterate_06b7e0(UnitListCursor *);
}

struct TeamCountView {
    unsigned char unknown00[0x108];
    int unitCount;
    unsigned char unknown10c[sizeof(TeamData) - 0x10c];
};

// Also inlined from the routine at RVA 0x6cd50.
static inline void clearUnitOrders(SquadMember *unit) {
    if (!unit)
        Game_Assert(255, assertClearFile, clearOrderUnit);
    if (unit->trail)
        provisional_sub_56590(unit->trail);
    if (unit->order == 9) {
        unit->field6c = 0;
    }
}

extern "C" void __fastcall Unit_ChangeTeam(SquadMember *unit, int newTeam, int skipUpdate) {
    if (!unit)
        Game_Assert(597, retail_source_path_001e625c, changeTeamUnit);
    if (newTeam < 0 || newTeam >= 9)
        Game_Assert(598, retail_source_path_001e62a8, changeTeamRange);
    if (unit->field08 == 2)
        return;

    provisional_sub_41cf0(unit);
    int onMap = (unit->flags & 2) ? -1 : 0;
    int oldTeam = unit->teamIndex;
    --(*reinterpret_cast<int *>(g_teamData[oldTeam].unknownE0 + 68));
    ++(*reinterpret_cast<int *>(g_teamData[newTeam].unknownE0 + 68));
    if (onMap)
        Unit_RemoveFromTile(unit);
    Unit_SetTeam(unit, newTeam);
    provisional_sub_a0e40(unit);
    clearUnitOrders(unit);
    if (onMap)
        Unit_AddToTile(unit);
    if (!skipUpdate)
        Ai_RegisterUnitParticipation(unit);

    UnitListCursor cursor;
    provisional_sub_6b7d0(&cursor, reinterpret_cast<UnitList *>(reinterpret_cast<unsigned char *>(unit) + 976));
    SquadMember *child;
    while ((child = provisional_Iterate_06b7e0(&cursor)) != 0)
        Unit_ChangeTeam(child, newTeam, 0);
}


struct BuildId;

extern "C" {
extern const char g_healthUnitCondition[] = "u";
extern const char retail_source_path_001e6550[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern int g_viewTeam;
extern void *g_healthEffectFlagged, *g_healthEffectOther;
extern int g_healthTotal;
int __fastcall provisional_sub_64100(BuildId *);
void __fastcall Effect_PlayAt(void *, int, int);
void __fastcall provisional_sub_69d80(UnitPart *, int, int);

static inline int exceeds(int value, int limit) { return value > limit; }

void __fastcall notifyOwner(SquadMember *unit, int health) {
    if (!unit)
        Game_Assert(1440, retail_source_path_001e6550, g_healthUnitCondition);
    if (!unit->health || provisional_sub_64100(reinterpret_cast<BuildId *>(reinterpret_cast<char *>(unit) + 488)))
        return;

    if (exceeds(health, unit->type->maxHealth)) {
        health = unit->type->maxHealth;
        *reinterpret_cast<int *>(unit->unknowne4 + 0x10) = 0;
        if (unit->teamIndex == g_viewTeam) {
            if (unit->type->flags & 0x400)
                Effect_PlayAt(g_healthEffectFlagged, unit->x, unit->y);
            else
                Effect_PlayAt(g_healthEffectOther, unit->x, unit->y);
        }
    }
    if (health < 0)
        health = 0;

    g_healthTotal += health;
    g_healthTotal -= unit->health;
    int newPercent = health * 100 / unit->type->maxHealth;
    int oldPercent = unit->health * 100 / unit->type->maxHealth;
    for (UnitPart *part = unit->parts; part; part = part->next)
        provisional_sub_69d80(part, oldPercent, newPercent);
    unit->health = health;
}
}

// Independent reconstruction of GOG 2.1.0.46 RVA 0x6dcd0.
// Names and the building view are provisional. Shared SquadMember/UnitType
// definitions remain authoritative; only additional observed fields are read.
struct PairBuilding {
    UnitType *type;
    unsigned char unknown04[184 - 8]; // LP64: Building::tileX @ 184, tileY @ 188
    int x, y;
};

struct BuildingPair {
    UnitType *first, *second;
    int resource;
    unsigned char unknown0c[0x8c - 0x0c];
};

extern "C" {
struct DrLp64SrcDstPair {
    UnitType *srcDef;
    UnitType *dstDef;
    int resource;
};
extern DrLp64SrcDstPair g_drLp64UnitSrcDst[256][20];
}

static inline int buildingPairCount(UnitType *type) {
    return type->buildingSrcDstCount;
}

extern "C" {
extern const char pairUnitCondition[], pairBuildingCondition[];
extern const char pairNonnegativeCondition[], pairLimitCondition[];
extern const char retail_source_path_001e62fc[], retail_source_path_001e6328[];
extern const char retail_source_path_001e6370[], retail_source_path_001e63c8[];
// Callee reads only the low byte of the first stack argument and RETs 16.
PairBuilding *__fastcall Build_FindNearestResourceBuilding(UnitType *, int team,
    unsigned char reverse, int resource, int x, int y);
}

extern "C" PairBuilding *__fastcall provisional_sub_6dcd0(SquadMember *unit, PairBuilding *building) {
    if (!unit)
        Game_Assert(837, retail_source_path_001e62fc, pairUnitCondition);
    if (!building)
        Game_Assert(838, retail_source_path_001e6328, pairBuildingCondition);
    if (buildingPairCount(unit->type) < 0)
        Game_Assert(839, retail_source_path_001e6370, pairNonnegativeCondition);
    if (buildingPairCount(unit->type) > 20)
        Game_Assert(840, retail_source_path_001e63c8, pairLimitCondition);
    for (int i = 0; i < buildingPairCount(unit->type); ++i) {
        const DrLp64SrcDstPair &pair = g_drLp64UnitSrcDst[unit->type->index][i];
        UnitType *other;
        unsigned char reverse;
        if (pair.srcDef == building->type) {
            reverse = 0;
            other = pair.dstDef;
        } else if (pair.dstDef == building->type) {
            reverse = 1;
            other = pair.srcDef;
        } else {
            continue;
        }
        PairBuilding *result = Build_FindNearestResourceBuilding(other, unit->teamIndex,
            reverse, pair.resource, building->x, building->y);
        if (result)
            return result;
    }
    return 0;
}

// GOG RVA 0x6cd50: out-of-line entry for the shared order-clear operation.
// Original symbol name and return type remain provisional.
extern "C" void __fastcall provisional_Unitmisc_c_routine_at_0x6cd50(SquadMember *unit) {
    clearUnitOrders(unit);
}

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x6dcb0. Provisional name.
// Callers supply UnitType in ECX, X in EDX and Y on the stack.
// Retail returns a full-width zero/one inverse of the movement-cost result.
extern "C" int __fastcall provisional_sub_6dcb0(UnitType *type, int x, int y) {
    return !UnitType_GetTilePassability(type, x, y, 0, 0);
}
