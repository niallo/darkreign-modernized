#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x2e2d0,0x2e68d).
// Descriptive name; original spelling is unknown. No retained prior candidate.
#include <stddef.h>
#include "graph_blit.h"
#include "team_data.h"

// Scope-local proposal for the existing zones owner (RVA 0x343dac).
// Same 116-byte record as src/igizone_init.cpp. Shared promotion is parent work.
struct IgiZoneRecord {
    int id, state, type;
    unsigned short left, top, right, bottom, value;
    unsigned char dirty, visible;
    unsigned long argument;
    IgiZoneRecord *nextActive, *previousActive;
    #ifdef DR_PORT_LP64
    unsigned char payload[88];
#else
    unsigned char payload[80];
#endif
};
struct IgiAllianceSlot { int active; int team; int available; };
DR_I386_SIZE_CHECK(ZoneStrideCheck, sizeof(IgiZoneRecord) == 116);
DR_I386_SIZE_CHECK(ZoneDirtyCheck, offsetof(IgiZoneRecord, dirty) == 22);
DR_I386_SIZE_CHECK(ZoneTopCheck, offsetof(IgiZoneRecord, top) == 14);
DR_I386_SIZE_CHECK(TeamStrideCheck, sizeof(TeamData) == 628);

extern "C" {
extern IgiZoneRecord zones[98];
extern IgiAllianceSlot g_igiAllianceSlots[7];
extern int g_igiAllianceSelectedRow, g_viewTeam;
extern int g_igiMouseX, g_igiMouseY;
extern int g_igiMouseButtons, g_igiActiveZone;
extern GraphBitmap g_igiSkinBitmaps[];
extern unsigned char g_paletteRemaps[];
// Descriptive aliases for claimed legacy names at RVAs 0x23d0 and 0x5a900.
const unsigned char *__fastcall provisional_sub_23d0(int team);
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
                         int font, const unsigned char *remap,
                         const GraphClipRect *clip, GraphBitmap *bitmap);
int __fastcall Team_GetRelationship(int first, int second);
void __fastcall Graph_DrawLine(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *,
                               int x1, int y1, int x2, int y2, unsigned char color);
}

extern "C" void __fastcall IgiDisp_DrawAllianceZones(int zoneId)
{
    IgiZoneRecord *zone = &zones[zoneId];
    if (!zone->dirty) return;
    switch (zoneId) {
    case 68: {
        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, 464, 104, 464, 220, 1);
        int row = 0;
        int y = 95;
        IgiAllianceSlot *slot = g_igiAllianceSlots;
        do {
            unsigned char state = 0;
            int bitmapIndex = slot == g_igiAllianceSlots ? 19 : 20;
            if (row == g_igiAllianceSelectedRow) state = 2;
            else if (slot->active && g_igiActiveZone == 68 &&
                     (g_igiMouseY - (int)zones[68].top) / 18 == row)
                state = (g_igiMouseButtons & 1) != 0 ? 2 : 1;
            Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 465, y,
                             &g_igiSkinBitmaps[bitmapIndex], state * 95, 0, 95, 18);
            if (state == 2)
                Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, 464, y + 9, 464, 220, 51);
            if (slot->active)
                provisional_sub_5a900(476, y + 3, provisional_sub_23d0((unsigned char)slot->team), 81, 1,
                          g_paletteRemaps + (g_teamData[(unsigned char)slot->team].palette << 8),
                          0, 0);
            y += 18; ++slot; ++row;
        } while (slot < g_igiAllianceSlots + 7);
        break;
    }
    case 69: {
        int y = 95;
        int row = 0;
        IgiAllianceSlot *slot = g_igiAllianceSlots;
        do {
            unsigned char sourceX = slot->active && slot->available ? 0 : 22;
            if (g_igiActiveZone == 69 &&
                (g_igiMouseY - (int)zones[69].top) / 18 == row) sourceX += 11;
            Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 560, y,
                             &g_igiSkinBitmaps[21], sourceX, 0, 11, 18);
            ++slot; ++row; y += 18;
        } while (slot < g_igiAllianceSlots + 7);
        break;
    }
    case 70: {
        int hoveredColumn = (g_igiMouseX - (int)zones[70].left) / 22;
        int hoveredRow = (g_igiMouseY - (int)zones[70].top) / 18;
        int row = 0;
        int y = 95;
        IgiAllianceSlot *slot = g_igiAllianceSlots;
        do {
            unsigned char incomingState, outgoingState;
            // Retail has no default assignment. Out-of-domain relationship
            // values read uninitialized stack bytes; closure needs a domain
            // proof or a pinned output/stack equivalence proof for that path.
            switch (Team_GetRelationship(g_viewTeam, slot->team)) {
            case 1: incomingState = 0; break;
            case 2: incomingState = 1; break;
            case 4: incomingState = 2; break;
            }
            switch (Team_GetRelationship(slot->team, g_viewTeam)) {
            case 1: outgoingState = 0; break;
            case 2: outgoingState = 1; break;
            case 4: outgoingState = 2; break;
            }
            int column = 0;
            int x = 571;
            signed char baseX = 0;
            do {
                unsigned char sourceX = baseX;
                if (slot->active) {
                    if (incomingState == column) sourceX -= 124;
                    else {
                        if (g_igiActiveZone == 70 && column == hoveredColumn && row == hoveredRow)
                            sourceX += 66;
                        if (outgoingState == column) {
                            Graph_BlitRemapped(Graph_GetDrawBitmap(), 0, 0, x, y,
                                &g_igiSkinBitmaps[22], sourceX, 0, 22, 18,
                                g_paletteRemaps + 13 * 256);
                            goto nextColumn;
                        }
                    }
                }
                Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, x, y,
                    &g_igiSkinBitmaps[22], sourceX, 0, 22, 18);
nextColumn:
                x += 22; ++column; baseX += 22;
            } while (x < 637);
            ++slot; ++row; y += 18;
        } while (slot < g_igiAllianceSlots + 7);
        break;
    }
    }
    zone->dirty = 0;
}
