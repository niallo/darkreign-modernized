// GOG 2.1.0.46 decoded RVA [0x2bec0,0x2c012).
// IgiDisp_DrawMapOverview is descriptive; original spelling is unknown.
#include "graph_blit.h"
#include "team_data_full.h"
#include "unit_full.h"
#include "unitlist_layout.h"

// Scoped extension of the shared Unit layout: shared teamIndex at +0x10,
// specialMode (+0x100, selection-state owner), and x/y (+0x12c/+0x130).
// Per-view bytes are indexed by the current view team, not the owning team.
// Kept local because this worker cannot promote shared header changes.
struct OverviewIterator { unsigned storage[16]; };
struct OverviewArea;
extern "C" {
extern int g_mapWidth, g_mapHeight, g_viewTeam;
GraphBitmap g_overviewBitmap{}, g_overviewTerrain{};
extern UnitList g_igiSelectedUnits;
int __fastcall Input_IsScanCodeDown(int scanCode);
void __fastcall Graph_FillBitmapRect(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, int);
void __fastcall IgiDisp_DrawOverviewEffectLayer(GraphBitmap *);
void __fastcall IgiDisp_DrawOverviewMarkerLayer(GraphBitmap *);
void __fastcall OverviewArea_VisitActive(void (__fastcall *callback)(OverviewArea *));
void __fastcall IgiDisp_DrawOverviewArea(OverviewArea *);
void __fastcall UnitTeamIterator_StartAll(OverviewIterator *);
SquadMember *__fastcall UnitTeamIterator_Next(OverviewIterator *);
void __fastcall provisional_sub_6b7d0(OverviewIterator *, const UnitList *);
SquadMember *__fastcall provisional_Iterate_06b7e0(OverviewIterator *);
void __fastcall Fog_ApplyOverviewMask(GraphBitmap *, int paletteIndex, int team);
}
extern "C" void __fastcall IgiDisp_DrawMapOverview() {
    if (Input_IsScanCodeDown(0x2c))
        Graph_FillBitmapRect(&g_overviewBitmap, 0, 0, 0, 0, g_mapWidth, g_mapHeight, 0);
    else
        Graph_BlitBitmap(&g_overviewBitmap, 0, 0, 0, 0, &g_overviewTerrain, 0, 0, g_mapWidth, g_mapHeight);
    IgiDisp_DrawOverviewEffectLayer(&g_overviewBitmap);
    IgiDisp_DrawOverviewMarkerLayer(&g_overviewBitmap);
    OverviewArea_VisitActive(IgiDisp_DrawOverviewArea);
    OverviewIterator iterator;
    UnitTeamIterator_StartAll(&iterator);
    SquadMember *unit;
    while ((unit = UnitTeamIterator_Next(&iterator)) != 0) {
        if (!unit->visibleToTeam[g_viewTeam])
            continue;
        if (unit->specialMode == 3 && unit->teamIndex != g_viewTeam)
            continue;
        unsigned char color = (unsigned char)g_teamData[unit->displayTeamForViewer[g_viewTeam]].paletteRamp;
        g_overviewBitmap.pixels[unit->y * g_mapWidth + unit->x] = color;
    }
    provisional_sub_6b7d0(&iterator, &g_igiSelectedUnits);
    while ((unit = provisional_Iterate_06b7e0(&iterator)) != 0)
        g_overviewBitmap.pixels[unit->y * g_mapWidth + unit->x] = 15;
    Fog_ApplyOverviewMask(&g_overviewBitmap, 16, g_viewTeam);
}
