// Port LP64 override for src/recovery_894ef925_lane06.cpp.
// Fixes AiDiffusionTeam LP64 offsets (matching ai_team_78610.cpp: profile=136,
// maximum=200, rows=208, cols=212, grid=216) and Endcond_CheckTeamUnitThreshold
// to read canonical g_teamData[team].unknownE0 + 68 (unitCount) instead of
// detached 32-bit 0x274-stride p_3612a8.
#include "igizone.h"
#include "battle_camera.h"
#include "team_data.h"
#include "unit_part_id.h"

struct TrackedAllocation { unsigned unknown[3]; TrackedAllocation *next; };
struct EndcondDeadItem { int itemId, killerTeam; };
struct EndcondThreshold { int type, team, percentage; };
struct EndcondTimer { int type; unsigned duration, deadline; };
struct OverlayRecord;
typedef void (__fastcall *OverlayVisitor)(OverlayRecord *, void *);

extern "C" {
extern TrackedAllocation *g_dynamicAllocationHead, *g_dynamicAllocationTail;
extern int g_trackedAllocationCount;
extern Zone *activeHead, *activeTail;
extern int zoneCount;
extern EndcondDeadItem g_endcondDeadItems[];
extern int g_endcondDeadItemCount, g_endcondTeamUnitCounts[];
extern unsigned g_gameTick, g_saveFlags;
extern int g_mapViewX, g_mapViewY;
void __fastcall MapGrid_ForEachOverlayInRect(OverlayVisitor, void *, int, int, int, int);
void __fastcall Ovl_SelectActiveOverlayCallback(OverlayRecord *, void *);
void __fastcall Save_RegisterPointer(void *, const void *, int);

TrackedAllocation *__fastcall AllocationTracker_PopDynamicHead() {
    TrackedAllocation *head = g_dynamicAllocationHead;
    if (head) {
        TrackedAllocation *next = head->next;
        int wasTail = g_dynamicAllocationTail == head;
        g_dynamicAllocationHead = next;
        if (wasTail) g_dynamicAllocationTail = 0;
        --g_trackedAllocationCount;
        return head;
    }
    return 0;
}

void __fastcall IgiZone_ClearActiveList() {
    Zone *zone = activeHead;
    while (zone) {
        activeHead = zone->nextactive;
        zone->prevactive = 0;
        zone->nextactive = 0;
        zone = activeHead;
    }
    activeTail = 0;
}

void __fastcall IgiZone_DispatchEvent(int index, int event) {
    if (zones[index].flag17) {
        void (__fastcall *callback)(int) = (void (__fastcall *)(int))zones[index].argument;
        if (callback) callback(event);
    }
}

void __fastcall IgiZone_InitializeActiveList() {
    Zone *zone = zones;
    do {
        zone->prevactive = 0;
        zone->nextactive = 0;
        ++zone;
    } while (zone < zones + 98);
    activeHead = 0;
    activeTail = 0;
    zoneCount = 0;
}

int __fastcall EditBuffer_ContainsCharacter(const char *text, char character) {
    char current;
    while ((current = *text) != 0) {
        ++text;
        if (current == character) return 1;
    }
    return 0;
}

OverlayRecord *__fastcall Ovl_FindActiveAtViewPoint(int x, int y) {
    x = BattleNativeX(x) + g_mapViewX;
    y = BattleNativeY(y) + g_mapViewY - 32;
    OverlayRecord *selected = 0;
    MapGrid_ForEachOverlayInRect(Ovl_SelectActiveOverlayCallback, &selected,
        x, y, x + 1, y + 1);
    return selected;
}
}

struct AiDiffusionCell { char unknown00[12]; int weightedAmount, diffusedAmount; };
struct AiDiffusionProfile { char unknown00[0x78]; int spreadIterations; float spreadDecay; };
struct AiDiffusionTeam {
#ifdef DR_PORT_LP64
    char unknown00[136];
    AiDiffusionProfile *profile;
    char unknown4c[200 - 144];
    int maximum;
    char unknown74[208 - 204];
#else
    char unknown00[0x48];
    AiDiffusionProfile *profile;
    char unknown4c[0x24];
    int maximum;
    char unknown74[0x10];
#endif
    int rows, cols;
    AiDiffusionCell ***grid;
};

extern "C" {
void __fastcall AiTeam_AddWeightedCell(AiDiffusionTeam *team, AiDiffusionCell *target,
    int row, int column, float divisor) {
    if (row >= 0 && column >= 0 && row < team->rows && column < team->cols) {
        target->diffusedAmount += (int)(team->grid[row][column]->weightedAmount *
            team->profile->spreadDecay / divisor);
        if (team->maximum < target->diffusedAmount)
            team->maximum = target->diffusedAmount;
    }
}

int __fastcall Endcond_FindDeadItemKillerTeam(int itemId) {
    for (int index = 0; index < g_endcondDeadItemCount; ++index)
        if (g_endcondDeadItems[index].itemId == itemId)
            return g_endcondDeadItems[index].killerTeam;
    return -1;
}

int __fastcall Endcond_CheckTeamUnitThreshold(int unused, EndcondThreshold *condition) {
    int team = condition->team;
    int threshold = g_endcondTeamUnitCounts[team] * condition->percentage / 100;
    int currentUnits = *reinterpret_cast<int *>(g_teamData[team].unknownE0 + 68);
    return threshold >= currentUnits;
}

int __fastcall Endcond_CheckTimerDeadline(int unused, EndcondTimer *condition) {
    return condition->deadline < g_gameTick;
}

int __fastcall Endcond_CheckTimerDuration(int unused, EndcondTimer *condition) {
    return condition->duration < g_gameTick;
}

void __fastcall Save_RegisterUnitPartReference(UnitPartId *reference) {
    if (g_saveFlags & 2) {
        if (!reference->part || reference->part->id != reference->id) {
            reference->id = -1;
            reference->part = 0;
        }
    }
    Save_RegisterPointer(reference, reference->part, 0x14);
}
}
