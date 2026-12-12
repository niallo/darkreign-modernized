// GOG 2.1.0.46 decoded RVA [0x31220,0x313b2).
// IgiDisp_RefreshDirtyPanels is descriptive, not recovered original spelling.
#include "graph_blit.h"
#include "team_data_full.h"
#include "igizone.h"
extern "C" {
extern unsigned char g_igiBackdropDirty; // RVA 0x346f91
extern unsigned char g_igiModePanelDirty; // RVA 0x346f90
extern int g_igiOrderMode; // legacy igi_343ce0, RVA 0x343ce0
extern int g_viewTeam; // legacy d_34d664, RVA 0x34d664
extern unsigned char g_igiSelectionCommonOrderParam;
extern unsigned g_igiNextMinimapRefreshTime; // RVA 0x1d08e0
extern GraphBitmap g_igiEdgeBackdrop; // RVA 0x33f4d0
extern GraphBitmap g_igiSideBackdrop; // RVA 0x33f4f0
extern Zone zones[98];
void __fastcall IgiDisp_DrawModePanel(int mode); // RVA 0x30c40
void __fastcall IgiDisp_DrawMapOverview(); // RVA 0x2bec0
unsigned __fastcall Timer_ReadMilliseconds(); // RVA 0x71b40, Miles AIL_ms_count thunk
void __fastcall IgiDisp_DrawSelectionMarker(int x, int y, int width, int height, int color); // RVA 0x28ec0
}
extern "C" void __fastcall IgiDisp_RefreshDirtyPanels()
{
    if (g_igiBackdropDirty) {
        Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 0, 0, &g_igiEdgeBackdrop, 0, 0, 6, 32);
        Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 441, 0, &g_igiEdgeBackdrop, 147, 0, 7, 32);
        Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 448, 342, &g_igiSideBackdrop, 0, 0, 140, 138);
        g_igiBackdropDirty = 0;
    }
    if (g_igiModePanelDirty) {
        IgiDisp_DrawModePanel(g_igiOrderMode);
        g_igiModePanelDirty = 0;
    }
    int team = g_viewTeam;
    if (g_teamData[team].minimapAvailable > 0 &&
        g_teamData[team].powerSupply >= g_teamData[team].powerDemand &&
        Timer_ReadMilliseconds() > g_igiNextMinimapRefreshTime) {
        IgiDisp_DrawMapOverview();
        g_igiNextMinimapRefreshTime = Timer_ReadMilliseconds() + 1000u;
    }
    if (g_igiOrderMode == 2) {
        IgiDisp_DrawSelectionMarker(zones[47].lx - 9, zones[47].ly + 6,
                                    9, 10, g_igiSelectionCommonOrderParam == 0 ? 25 : 0);
        IgiDisp_DrawSelectionMarker(zones[48].lx - 9, zones[48].ly + 6,
                                    9, 10, g_igiSelectionCommonOrderParam == 1 ? 25 : 0);
        IgiDisp_DrawSelectionMarker(zones[49].lx - 9, zones[49].ly + 6,
                                    9, 10, g_igiSelectionCommonOrderParam == 2 ? 25 : 0);
    }
}
