// Clean-room recovery batch DRAIN-b3fc0e1a-batch01
// Target: GOG 2.1.0.46 DKREIGN.EXE
// Compiler profile: vc42-squad

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "path.h"
#include "region_effects.h"
#include "retail_strings.h"

// ---------------------------------------------------------------------------
// 0x24a0 (95 B) @_dr_dup_ParseIt_EvalExpr@40
// ---------------------------------------------------------------------------
extern "C" double __fastcall Expressn_EvalEquality(
    void *expr,
    int *pos,
    int endPos,
    int *arg4,
    double *arg5,
    char (*arg6)[80],
    int *arg7,
    int *arg8,
    int *arg9,
    int *outError);

extern "C" double __fastcall _dr_dup_ParseIt_EvalExpr(
    void *expr,
    int startPos,
    int endPos,
    int *arg4,
    double *arg5,
    char (*arg6)[80],
    int *arg7,
    int *arg8,
    int *arg9,
    int *outError)
{
    double result = 0;
    int pos = startPos;

    *outError = 0;
    if (endPos < pos) {
        *outError = -1;
        return result;
    }

    result = Expressn_EvalEquality(
        expr, &pos, endPos, arg4, arg5, arg6, arg7, arg8, arg9, outError);
    return result;
}

// ---------------------------------------------------------------------------
// 0x4090 (86 B) @_dr_dup_FindBuildingDefinition@4
// ---------------------------------------------------------------------------
struct BuildingDefRecord {
    unsigned char padding00[0x88];
    char name[64];
    unsigned char paddingC8[0x2cc - 0xc8];
};

extern "C" {
extern int g_gridBuildingTypeCount;
extern BuildingDefRecord *g_gridBuildingTypes;
}

extern "C" int __fastcall _dr_dup_FindBuildingDefinition(const char *name)
{
    int i;
    for (i = 0; i < g_gridBuildingTypeCount; ++i) {
        if (strncmp(g_gridBuildingTypes[i].name, name, 64) == 0) {
            return i;
        }
    }
    return -1;
}

// ---------------------------------------------------------------------------
// 0x55a0 (98 B) @Path_ClearFreeNodes@0
// ---------------------------------------------------------------------------
extern "C" {
extern int g_allocatedPathNodeCount;
extern int g_freePathNodeCount;
extern PathNode *g_freePathNodes;
void __fastcall Game_FreeSlot(void **slot);
}

extern "C" void __fastcall Path_ClearFreeNodes(void)
{
    while (g_freePathNodes != 0) {
        PathNode *node = g_freePathNodes;
        g_freePathNodes = node->previous;
        memset(node, 0, sizeof(PathNode));
        g_freePathNodeCount--;
        Game_FreeSlot((void **)&node);
        g_allocatedPathNodeCount--;
    }
}

// ---------------------------------------------------------------------------
// 0x5e70 (108 B) @_dr_dup_Path_GetPointFromEnd@16
// Provenance: @provisional_sub_5e70@16
// ---------------------------------------------------------------------------
struct PathStepBits {
    signed char dx : 2;
    signed char dy : 2;
};

struct PathStepNode {
    PathStepNode *previous;
    PathStepNode *next;
    PathStepBits steps[32];
};

struct PathWithEnd {
    PathStepNode *head;
    PathStepNode *tail;
    unsigned int count;
    int endX;
    int endY;
};

extern "C" int __fastcall _dr_dup_Path_GetPointFromEnd(
    const PathWithEnd *path,
    int *outX,
    int *outY,
    unsigned int stepsBack)
{
    unsigned int count = path->count;
    if (stepsBack >= count) {
        return 0;
    }

    unsigned int idx = (count - 1) & 31;
    *outX = path->endX;
    *outY = path->endY;
    PathStepNode *node = path->tail;

    while (stepsBack != 0) {
        *outX -= node->steps[idx].dx;
        *outY -= node->steps[idx].dy;
        if (idx == 0) {
            node = node->next;
            idx = 32;
        }
        idx--;
        stepsBack--;
    }

    return 1;
}

// ---------------------------------------------------------------------------
// 0x16190 (113 B) @Effects_SetEntry@20
// Provenance: @provisional_sub_16190@20
// ---------------------------------------------------------------------------
extern "C" void __fastcall Effects_SetEntry(
    EffectRecord *effect,
    int row,
    int col,
    unsigned char speed,
    unsigned char modifier)
{
    if (col == -1) {
        int c;
        for (c = 0; c < 8; ++c) {
            effect->speed[row * 8 + c] = speed;
            effect->speed[144 + row * 8 + c] = modifier;
        }
    } else {
        effect->speed[row * 8 + col] = speed;
        effect->speed[144 + row * 8 + col] = modifier;
    }

    effect->unknown160[0] =
        (effect->unknown160[0] < speed) ? effect->unknown160[0] : speed;
    effect->unknown160[1] =
        (effect->unknown160[1] > speed) ? effect->unknown160[1] : speed;
}
