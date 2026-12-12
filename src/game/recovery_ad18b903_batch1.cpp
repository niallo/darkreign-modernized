// Reconstructed from DKREIGN.EXE (GOG 2.1.0.46), profile vc42-squad.
// Drain lane DRAIN-ad18b903-batch1: eight small independent routines.
// Names are semantic reconstructions; original names are unknown.
#include "game_report.h"
#include "map_element.h"
#include "graph_blit.h"
#include "retail_strings.h"
#include "team_data.h"

extern "C" {

// ---- shared data (existing bindings reused, see config/bindings.json) ----
extern int g_mapWidth;                          // RVA 0x1e5a7c
extern int g_mapHeight;                         // RVA 0x1e5a80
extern unsigned char **g_pathSearchRows;        // RVA 0x34f4e8 (rows of 6-byte cells; byte 0 = generation tag)
extern unsigned char *g_searchDebugGenerations; // RVA 0x34f4ec
extern const char *g_igiTextLookupKeys[58];     // RVA 0x1c9250
extern const char *g_igiTextEntries[58];        // RVA 0x343bf0
extern GraphBitmap g_igiInterfaceBitmaps[];     // RVA 0x33f4b0
extern unsigned char g_paletteRemaps[];         // RVA 0x36a000
extern unsigned char g_keyRawState[256];        // RVA 0x2172d8
extern const char g_fogTileLookupFile[];        // RVA 0x1cd910
extern unsigned char igidisp_debugFlags_347914; // RVA 0x347914
extern const char text_1d0bfc[];                // RVA 0x1d0bfc "Teams : %.3d ... Tot : %.4d"
extern const char text_1d0c40[];                // RVA 0x1d0c40 "Units   = %4d"
extern const char aibuildPath701[];             // RVA 0x1d7688
extern const char aibuildGetCC[];               // RVA 0x1d76ac
extern const char aibuildPath704[];             // RVA 0x1d76cc
extern const char aibuildNoCC[];                // RVA 0x1d76f0

// Unbound data (RVA only; no existing symbol at these RVAs):
extern unsigned short g_igiPlateWidth;          // RVA 0x1d07d0
extern unsigned short g_igiPlateHeight;         // RVA 0x1d07d2

struct LinkList;
void *__fastcall List_At(LinkList *list, int index);
const char *__fastcall Text_LookUp(const char *key, int reportMissing, const char *fallback);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
                              int index, const unsigned char *remap,
                              const GraphClipRect *clip, GraphBitmap *dest);
__declspec(dllimport) int __cdecl sprintf(char *, const char *, ...);
}

// ---------------------------------------------------------------------------
// RVA 0x6e30 (85 B): provisional_sub_6e30
// Advance the per-row generation tag of the path-search cell grid. When a
// tag wraps around to zero it is reset to one and every cell's first byte
// (the stale generation marker) in that row is cleared.
extern "C" void __fastcall PathSearch_AdvanceRowGenerations() {
    for (int y = 0; y < g_mapHeight; ++y) {
        ++g_searchDebugGenerations[y];
        if (g_searchDebugGenerations[y] == 0) {
            unsigned char *cell = g_pathSearchRows[y];
            g_searchDebugGenerations[y] = 1;
            for (int x = 0; x < g_mapWidth; ++x) {
                *cell = 0;
                cell += 6;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// RVA 0x16980 (39 B): provisional_sub_16980
// Resolve the 58 interface text keys through the multilingual string table.
extern "C" void __fastcall Igi_LoadTextEntries() {
    for (int i = 0; i < 58; ++i)
        g_igiTextEntries[i] = Text_LookUp(g_igiTextLookupKeys[i], 1, g_igiTextLookupKeys[i]);
}

// ---------------------------------------------------------------------------
// RVA 0x17670 (56 B): provisional_sub_17670
// Maximum of the int at +0x48 of each part definition over every part slot of
// every chained record starting at owner+0x218. Record and part layouts are
// only partially known, so offsets are explicit.
struct ChainedPartRecord {
    unsigned char *data;        // +0x00: record body (slot count at +0x50, slots at +0x20, stride 0xc)
    unsigned char unknown04[0xb4];
    ChainedPartRecord *next;    // +0xb8
};
struct PartOwner {
    unsigned char unknown00[0x218];
    ChainedPartRecord *firstRecord; // +0x218
};

extern "C" int __fastcall PartOwner_GetMaxPartValue(PartOwner *owner) {
    int best = 0;
    for (ChainedPartRecord *record = owner->firstRecord; record != 0; record = record->next) {
        unsigned char *body = record->data;
        int count = *(int *)(body + 0x50);
        unsigned char *slot = body + 0x20;
        for (; count > 0; --count) {
            int value = *(int *)(*(unsigned char **)slot + 0x48);
            if (best < value)
                best = value;
            slot += 0xc;
        }
    }
    return best;
}

// ---------------------------------------------------------------------------
// RVA 0x194b0 (55 B): provisional_sub_194b0
// Fog.c: tile height field (low five bits of map element word 6), or 0 when
// the coordinate is outside the map.
extern "C" unsigned __fastcall Fog_GetTileHeight(int x, int y) {
    if (x < 0 || x >= g_mapWidth || y < 0 || y >= g_mapHeight)
        return 0;
    return Line_MapElementAt(x, y, DR_STR(g_fogTileLookupFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c"), 144)
               ->words[6] & 31;
}

// ---------------------------------------------------------------------------
// RVA 0x25060 (35 B): provisional_sub_25060
// Reset a ring queue (tail/head/count at +0x184/+0x188/+0x18c; layout shared
// with RingQueue at 0x25030) and clear the 256-byte raw key state table.
struct KeyEventRingQueue {
    unsigned char storage[0x184];
    int tail;       // +0x184
    int head;       // +0x188
    int count;      // +0x18c
};

extern "C" void __fastcall KeyEventQueue_Reset(KeyEventRingQueue *queue) {
    queue->count = 0;
    queue->tail = 0;
    queue->head = 0;
    for (int i = 0; i < 64; ++i)
        ((unsigned *)g_keyRawState)[i] = 0;
}

// ---------------------------------------------------------------------------
// RVA 0x28a40 (91 B): provisional_sub_28a40
// Igidisp: draw the label plate bitmap at (640-1-plateWidth, y+3) and the
// caption text at (that x + 5, y).
extern "C" void __fastcall Igidisp_DrawLabelPlate(int y, const char *text) {
    int plateX = 639 - g_igiPlateWidth;
    Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, plateX, y + 3,
                     &g_igiInterfaceBitmaps[8], 0, 0, g_igiPlateWidth, g_igiPlateHeight);
    provisional_sub_5a900(plateX + 5, y, (const unsigned char *)text, 0, 1,
                  g_paletteRemaps + 512, 0, 0);
}

// ---------------------------------------------------------------------------
// RVA 0x2a8e0 (132 B): provisional_sub_2a8e0
// Format the per-team unit counts (debug flag 1) or only the total.
static inline int teamUnitCount(int index) {
    #ifdef DR_PORT_LP64
    return *reinterpret_cast<int *>(reinterpret_cast<char *>(&g_teamData[index]) + 292);
#else
    return *reinterpret_cast<int *>(reinterpret_cast<char *>(&g_teamData[index]) + 0x108);
#endif
}

extern "C" int __fastcall Igidisp_FormatTeamUnitCounts(char *buffer) {
    int total = 0;
    for (int i = 0; i < 9; ++i)
        total += teamUnitCount(i);
    if (igidisp_debugFlags_347914 & 1) {
        return sprintf(buffer, DR_STR(text_1d0bfc, "Teams : %.3d %.3d %.3d %.3d %.3d %.3d %.3d %.3d %.3d   Tot : %.4d"),
                       teamUnitCount(0), teamUnitCount(1), teamUnitCount(2),
                       teamUnitCount(3), teamUnitCount(4), teamUnitCount(5),
                       teamUnitCount(6), teamUnitCount(7), teamUnitCount(8), total);
    }
    return sprintf(buffer, DR_STR(text_1d0c40, "Units   = %4d"), total);
}

// ---------------------------------------------------------------------------
// RVA 0x4a740 (119 B): provisional_sub_4a740
// Aibuild.c: fetch the first unassigned command center of a team and log it.
struct UnassignedCenter {
    int unknown00;
    int id;         // +0x04
};
struct UnassignedTeam {
    int id;                     // +0x000
    unsigned char unknown04[0x284];
    unsigned char unassigned[1]; // +0x288: LinkList of unassigned centers
};

extern "C" UnassignedCenter *__fastcall AiBuild_GetUnassignedCommandCenter(UnassignedTeam *team) {
    UnassignedCenter *center =
        (UnassignedCenter *)List_At((LinkList *)team->unassigned, 0);
    if (center) {
        g_reportFile = DR_STR(aibuildPath701, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
        g_reportLine = 701;
        Game_Report(0x100, DR_STR(aibuildGetCC, "UnassignedCCGet team %d cc %d\n"), team->id, center->id);
    } else {
        g_reportFile = DR_STR(aibuildPath704, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
        g_reportLine = 704;
        Game_Report(0x100, DR_STR(aibuildNoCC, "UnassignedCCGet team %d no cc\n"), team->id);
    }
    return center;
}
