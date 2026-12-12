// GOG 2.1.0.46 DKREIGN.EXE. Names describe observed operations; original names unknown.
#include "ai_resource.h"
#include "save_condition.h"
#include "building_id.h"

// Local extensions expose fields not yet promoted to ai_resource.h. Shared prefix layout.
struct AiProductTeam {
    int number;
    unsigned char unknown04[0x44];
    AiResourceProfile *profile;
    unsigned char unknown4c[0x24];
    int maximumProduct;
    unsigned char unknown74[0x10];
    int rows, cols;
    AiResourceCell ***grid;
};
struct AiSquadCell {
    unsigned char unknown00[0x44];
    short x, y;
    unsigned char unknown48[0x18];
    void *squad;
    int unknown64, kind, state;
    unsigned char direction;
};
struct AiSquadGrid {
    unsigned char unknown00[0x8c];
    AiSquadCell ***grid;
};
// Named extension of the shared team unknownE0 region: current unit count is +0x108.
struct TeamUnitCounterTail { unsigned char unknownE0[0x28]; int currentUnits; };
struct EndcondPercent { int reserved00, reserved04, percent; };
struct EndcondDescription {
    void *states;
    int reserved04, elapsedTicks, timeLimitTicks;
    char *description;
};
struct SaveTargets {
    unsigned char unknown00[0x3c];
    void *text, *primaryText, *secondaryText;
    unsigned unknown48;
    void *tertiaryText, *quaternaryText;
    unsigned char unknown54[0x30];
    void *gridRows, *gridColumns, *cells, *mask;
};
struct SaveApUnitInfo {
    BuildId unit;
    void *firstInfo;
    unsigned char unknown0c[0xc];
    void *lastInfo;
};
extern "C" {
extern void *creditTeams;
void __fastcall Squad_MoveToPartner(void *owner, void *squad);
extern int g_endcondTeamUnitCounts[9];
extern EndcondDescription *g_endcondTeamStates[9];
extern EndcondDescription *g_endcondWinConditions[9];
extern char *g_endcondEmptyDescription;
extern unsigned g_saveFlags;

// RVA [0x78520,0x78598), queue provisional_sub_78520.
// Signed rows/columns and signed maximum; profile multiplier at +0.
void __fastcall AiTeam_UpdateEnemyProducts(AiProductTeam *team) {
    for (int row = 0; row < team->rows; ++row) {
        for (int col = 0; col < team->cols; ++col) {
            AiResourceCell *cell = team->grid[row][col];
            cell->product = cell->enemyUnitCount * team->profile->multiplier;
            if (cell->product > team->maximumProduct) team->maximumProduct = cell->product;
        }
    }
}
// RVA [0x7b3c0,0x7b414), queue provisional_sub_7b3c0. Fastcall, ret 12.
void __fastcall AiTeam_ReleaseNeighborSquad(AiSquadGrid *team, AiSquadCell *cell,
                                          int dx, int dy, int directions) {
    AiSquadCell *neighbor = team->grid[cell->y + dy][cell->x + dx];
    if (neighbor->squad) {
        neighbor->state = 0;
        neighbor->direction = 0;
        Squad_MoveToPartner(creditTeams, neighbor->squad);
    }
    cell->direction &= ~directions;
}
// RVA [0x7ea30,0x7eaa1), queue provisional_sub_7ea30.
// g_teamData owns relationships (+0x20) and the current unit counter (+0x108).
// Signed 32-bit multiply and division by -100 mirror the pinned x86 profile.
int __fastcall Endcond_CheckAlliedUnitThreshold(int team, EndcondPercent *condition) {
    int initial = 0, current = 0;
    int other;
    for (other = 0; other < 9; ++other)
        if (g_teamData[team].relationships[other] == 1)
            initial += g_endcondTeamUnitCounts[other];
    int threshold = initial + (condition->percent * initial) / -100;
    for (other = 0; other < 9; ++other)
        if (g_teamData[team].relationships[other] == 1)
            current += ((TeamUnitCounterTail *)g_teamData[other].unknownE0)->currentUnits;
    return current <= threshold;
}
// RVA [0x805f0,0x80635), queue provisional_sub_805f0.
char *__fastcall Endcond_GetTeamDescription(int team, int kind) {
    if (team < 0 || team >= 9) return g_endcondEmptyDescription;
    EndcondDescription *table;
    if (kind == 0) table = g_endcondTeamStates[team];
    else if (kind == 1) table = g_endcondWinConditions[team];
    else return g_endcondEmptyDescription;
    if (!table || !table->description) return g_endcondEmptyDescription;
    return table->description;
}
// RVA [0x80e80,0x80f12), queue @provisional_80e80@4; TARGETS save tag 0x8f.
void __fastcall Save_RegisterTargetPointers(SaveTargets *targets) {
    Save_RegisterPointer(&targets->cells, targets->cells, 0x78);
    Save_RegisterPointer(&targets->mask, targets->mask, 0x7a);
    Save_RegisterPointer(&targets->gridRows, targets->gridRows, 0x72);
    Save_RegisterPointer(&targets->gridColumns, targets->gridColumns, 0x74);
    Save_RegisterPointer(&targets->primaryText, targets->primaryText, 1);
    Save_RegisterPointer(&targets->secondaryText, targets->secondaryText, 1);
    Save_RegisterPointer(&targets->tertiaryText, targets->tertiaryText, 1);
    Save_RegisterPointer(&targets->quaternaryText, targets->quaternaryText, 1);
    Save_RegisterPointer(&targets->text, targets->text, 1);
}
// RVA [0x82ae0,0x82b35), queue @provisional_82ae0@4; APUNITINFO tag 0x36.
void __fastcall Save_RegisterApUnitInfoPointers(SaveApUnitInfo *info) {
    if ((g_saveFlags & 2) && info->unit.building != (Building *)-1) {
        if (!info->unit.building || info->unit.id != info->unit.building->id) {
            info->unit.id = -1;
            info->unit.building = 0;
        }
    }
    Save_RegisterPointer(&info->unit.building, info->unit.building, 8);
    Save_RegisterPointer(&info->firstInfo, info->firstInfo, 0x37);
    Save_RegisterPointer(&info->lastInfo, info->lastInfo, 0x37);
}
// RVA [0x84de0,0x84e46), queue provisional_sub_84de0. IDLIST tags 0x6b/0x6c.
void __fastcall Save_RegisterIdList(GenList *list) {
    Save_RegisterPointer(&list->head, list->head, 0x6c);
    Save_RegisterPointer(&list->curr, list->curr, 0x6c);
    Save_RegisterPointer(&list->tail, list->tail, 0x6c);
    Save_RegisterBlock(0, list, 0x6b, 0x14);
    for (GenListNode *node = list->head; node; node = node->next) {
        Save_RegisterPointer(&node->next, node->next, 0x6c);
        Save_RegisterPointer(&node->prev, node->prev, 0x6c);
        Save_RegisterBlock(0, node, 0x6c, 0xc);
    }
}
}
