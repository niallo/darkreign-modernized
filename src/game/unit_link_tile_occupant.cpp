// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x71ec0, 0x71fe9) (297 bytes).
// Unitinit.c lines 101-142: Unit_LinkTileOccupant (@Unit_LinkTileOccupant@4).
// Inserts a unit into its map tile's moveLevel-sorted doubly linked occupant
// list, reporting a conflict if another occupant already holds the same
// moveLevel, then registers the unit with the mapgrid cell and fog of war.

#include "game_report.h"
#include "retail_strings.h"
#include "unit_full.h"
#include "unit_type.h"

struct MapElement;

#pragma pack(push, 2)
struct MapOccupantHead {
    struct TileOccupantUnit *head;
};
#pragma pack(pop)

struct TileOccupantUnit {
    SquadMember base;


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_540_0[24];
#endif
    TileOccupantUnit *teamNext; // +0x21c
    TileOccupantUnit *teamPrev; // +0x220
    TileOccupantUnit *cellNext; // +0x224
    TileOccupantUnit *cellPrev; // +0x228
    TileOccupantUnit *tileNext; // +0x22c
    TileOccupantUnit *tilePrev; // +0x230
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
void **dr_map_tile_head_slot(int x, int y);
// RVA 0x1dbc0 (legacy binding @provisional_call_1dbc0@12); counterpart to
// Fog_NotifyUnitRemoved (RVA 0x1dd00).
void __fastcall Fog_NotifyUnitAdded(TileOccupantUnit *u, int x, int y);
void __fastcall Fog_AddUnitCoverage(TileOccupantUnit *u);

// Retail .data literals in Unitinit.c (legacy _provisional_* bindings exist).
extern const char g_unitLinkConditionU[];        // RVA 0x1e6f54 (_provisional_condition_u)
extern const char g_unitLinkFile101[];           // RVA 0x1e6f58 (_provisional_file_101)
extern const char g_unitLinkConditionTilePrev[]; // RVA 0x1e6f80 (_provisional_condition_prev)
extern const char g_unitLinkFile102[];           // RVA 0x1e6f94 (_provisional_file_102)
extern const char g_unitLinkConditionTileNext[]; // RVA 0x1e6fbc (_provisional_condition_next)
extern const char g_unitLinkFile103[];           // RVA 0x1e6fd0 (_provisional_file_103)
extern const char g_unitLinkFile109[];           // RVA 0x1e6ff8 (_provisional_file_109)
extern const char g_unitLinkFile142[];           // RVA 0x1e7020 (_provisional_file_142)
extern const char g_unitLinkOwnedFormat[];       // RVA 0x1e7048 (_provisional_format_142)

void __fastcall Unit_LinkTileOccupant(TileOccupantUnit *u) {
    if (!u) {
        DR_ASSERT_FILE_AT(
            101,
            g_unitLinkFile101,
            "D:\\Dev\\Projects\\DarkReign\\Unitinit.c",
            g_unitLinkConditionU,
            "u");
    }
    if (u->tilePrev != 0) {
        DR_ASSERT_FILE_AT(
            102,
            g_unitLinkFile102,
            "D:\\Dev\\Projects\\DarkReign\\Unitinit.c",
            g_unitLinkConditionTilePrev,
            "u->tileprev == NULL");
    }
    if (u->tileNext != 0) {
        DR_ASSERT_FILE_AT(
            103,
            g_unitLinkFile103,
            "D:\\Dev\\Projects\\DarkReign\\Unitinit.c",
            g_unitLinkConditionTileNext,
            "u->tilenext == NULL");
    }

    (void)Line_MapElementAt(
        u->base.x,
        u->base.y,
        DR_STR(g_unitLinkFile109, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c"),
        109);
    TileOccupantUnit **tileHeadSlot =
        reinterpret_cast<TileOccupantUnit **>(dr_map_tile_head_slot(u->base.x, u->base.y));
    TileOccupantUnit *prev = 0;
    TileOccupantUnit *occupant = *tileHeadSlot;
    while (occupant && occupant->base.moveLevel < u->base.moveLevel) {
        prev = occupant;
        occupant = occupant->tileNext;
    }

    if (occupant && occupant->base.moveLevel == u->base.moveLevel) {
        g_reportFile = DR_STR(g_unitLinkFile142, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c");
        g_reportLine = 142;
        Game_Report(
            1,
            DR_STR(g_unitLinkOwnedFormat, "%s (%d) claimed %d,%d but owned by %s (%d)"),
            u->base.type->symbol,
            u->base.id,
            u->base.x,
            u->base.y,
            occupant->base.type->symbol,
            occupant->base.id);
        return;
    }

    u->tileNext = occupant;
    u->tilePrev = prev;
    if (prev)
        prev->tileNext = u;
    else
        *tileHeadSlot = u;
    if (occupant)
        occupant->tilePrev = u;

    Fog_NotifyUnitAdded(u, u->base.x, u->base.y);
    Fog_AddUnitCoverage(u);
}
}
