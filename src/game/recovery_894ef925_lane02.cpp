#include "path_search_state.h"
// GOG 2.1.0.46 DKREIGN.EXE. Inferred semantic names; queue provenance
// provisional_sub_5f70/5f90, 6ba0, a540/a570/a590/a5d0/a600,
// cf70, d020, d2f0 and d6e0. Layouts below are scoped evidence views.
#include "graph.h"
#include "packman.h"
#include <math.h>
struct ProgressState {
    unsigned char ownerState[0x1f40];
    int start, elapsed, progress;
};
struct TracePoint { int x, y; };
struct TerrainVector { float x, y, z; };
extern "C" {
extern int g_loadingBarReady, g_tacticsWindowActive;
extern const float terrainUnitWeight; // existing RVA 0x1b2058 identity
extern GraphBitmap g_loadingBarBitmap;
extern PackClass sounds, soundsEx, sprites, spritesEx, textfiles;
void __fastcall Packman_DetachClassArchives(PackClass *);
void __fastcall Key_Acquire();
void __fastcall Key_Unacquire();
void __fastcall Mouse_Acquire();
void __fastcall Mouse_Unacquire();
// RVA 0x5f70; three consecutive DWORD clears. Owner identity remains inferred.
void __fastcall Progress_Reset(ProgressState *state) {
    state->start = state->elapsed = state->progress = 0;
}
// RVA 0x5f90: full-width equality result.
int __fastcall Progress_IsComplete(ProgressState *state) { return state->progress == 1000; }
// RVA 0x6ba0: signed wrapped dot-product sign under pinned VC4.2.
int __fastcall Trace_ClassifyPoint(TracePoint *point) {
    int distance = (point->y-g_pathSearchTraceState.hitY)*g_pathSearchTraceState.lineDx +
                   (point->x-g_pathSearchTraceState.hitX)*g_pathSearchTraceState.lineDy;
    if (!distance) return 0;
    return distance < 0 ? -1 : 1;
}
// RVA 0xa540: ordered component writes retain aliasing behavior.
TerrainVector *__fastcall TerrainVector_Subtract(TerrainVector *out, const TerrainVector *left, const TerrainVector *right) {
    out->x=left->x-right->x; out->y=left->y-right->y; out->z=left->z-right->z; return out;
}
// RVA 0xa570.
TerrainVector *__fastcall TerrainVector_Add(TerrainVector *out, const TerrainVector *right) {
    out->x=right->x+out->x; out->y=right->y+out->y; out->z=right->z+out->z; return out;
}
// RVA 0xa590: no zero-length guard in retail; x87 sqrt and reciprocal.
TerrainVector *__fastcall TerrainVector_Normalize(TerrainVector *value) {
    float scale = terrainUnitWeight / (float)sqrt(value->x*value->x+value->y*value->y+value->z*value->z);
    value->x*=scale; value->y*=scale; value->z*=scale; return value;
}
// RVA 0xa5d0.
TerrainVector *__fastcall TerrainVector_Scale(TerrainVector *value, float scale) {
    value->x*=scale; value->y*=scale; value->z*=scale; return value;
}
// RVA 0xa600.
float __fastcall TerrainVector_Dot(const TerrainVector *left, const TerrainVector *right) {
    return right->x*left->x+right->y*left->y+right->z*left->z;
}
// RVA 0xcf70.
void __fastcall LoadingBar_FreeBitmap() { if (g_loadingBarReady) Graph_FreeBitmap(&g_loadingBarBitmap); }
// RVA 0xd020: keyboard then mouse acquisition, on both branches.
void __fastcall Tactics_UpdateInputAcquisition() {
    if (g_tacticsWindowActive) { Key_Acquire(); Mouse_Acquire(); }
    else { Key_Unacquire(); Mouse_Unacquire(); }
}
// RVA 0xd2f0: unsigned threshold is 20, not the usual ASCII space.
unsigned char *__fastcall Text_CopyUntilControl(unsigned char *destination, const unsigned char *source) {
    while (*source >= 20) *destination++ = *source++;
    *destination=0;
    return destination;
}
// RVA 0xd6e0: ordered class-address calls, final tail call.
void __fastcall Resources_DetachClassArchives() {
    Packman_DetachClassArchives(&sounds); Packman_DetachClassArchives(&soundsEx);
    Packman_DetachClassArchives(&sprites); Packman_DetachClassArchives(&spritesEx);
    Packman_DetachClassArchives(&textfiles);
}
}
