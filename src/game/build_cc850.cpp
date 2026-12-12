// LP64 override for src/build_cc850.cpp (Build_GetQueueSlotPosition).
// Uses canonical LP64 Building / BuildingType from building_full.h.
#include "building_full.h"

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;

void __fastcall Build_GetQueueSlotPosition(
    Building *building,
    int slotIndex,
    int *outX,
    int *outY) {
    int baseX = building->tileX + building->type->assocOffsetX;
    int baseY = building->tileY + building->type->assocOffsetY;
    if (baseX < 1) baseX = 1;
    if (baseY < 1) baseY = 1;
    if (g_mapWidth > 2 && baseX >= g_mapWidth - 1) baseX = g_mapWidth - 2;
    if (g_mapHeight > 2 && baseY >= g_mapHeight - 1) baseY = g_mapHeight - 2;
    *outX = baseX;
    *outY = baseY;

    if (slotIndex == 5) {
        if (building->unknown88 != -1 && building->unknown8c != -1) {
            *outX = building->unknown88;
            *outY = building->unknown8c;
        } else if (baseY + 7 < g_mapHeight - 1) {
            *outY = baseY + 7;
        } else if (baseY - 7 > 0) {
            *outY = baseY - 7;
        } else if (baseX + 7 < g_mapWidth - 1) {
            *outX = baseX + 7;
        } else {
            *outX = baseX - 7;
        }
    } else if (slotIndex != 0) {
        if (baseY + 7 < g_mapHeight - 1) {
            *outY = baseY + slotIndex + 1;
        } else if (baseY - 7 > 0) {
            *outY = baseY - slotIndex - 1;
        } else if (baseX + 7 < g_mapWidth - 1) {
            *outX = baseX + slotIndex + 1;
        } else {
            *outX = baseX - slotIndex - 1;
        }
    }
    if (*outX < 1) *outX = 1;
    if (*outY < 1) *outY = 1;
    if (g_mapWidth > 2 && *outX >= g_mapWidth - 1) *outX = g_mapWidth - 2;
    if (g_mapHeight > 2 && *outY >= g_mapHeight - 1) *outY = g_mapHeight - 2;
}
}
