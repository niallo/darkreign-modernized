#include "player_path.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE RVA 0x99a0.
// Independent scoped candidate; external storage remains owned by its existing TU.
#include "unit.h"
#include "path.h"
#include "unit_id_handle.h"
#include "game_report.h"

struct TilePosition { int x, y; };
struct PathSearchQueue {
    UnitId entries[1000];
    int tail, head, count, unknown1f4c;
};
extern "C" {
extern PathSearchQueue g_pathSearchQueues[9];
extern SquadMember *g_activeSearchUnit;
extern int g_mapWidth, g_mapHeight;
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall UnitId_Set(UnitId *, SquadMember *);
extern const char g_pathSearchAddUnitCondition[];
extern const char g_pathSearchAddUnitFile[];
extern const char g_pathSearchCancelTeamCondition[];
extern const char g_pathSearchCancelTeamFile[];
extern const char g_pathSearchCancelUnitCondition[];
extern const char g_pathSearchCancelUnitFile[];
extern const char g_pathSearchContinueCondition[];
extern const char g_pathSearchContinueFile[];
extern const char g_pathSearchFullFile[];
extern const char g_pathSearchFullFormat[];
extern const char g_pathSearchMaxXCondition[];
extern const char g_pathSearchMaxXFile[];
extern const char g_pathSearchMaxYCondition[];
extern const char g_pathSearchMaxYFile[];
extern const char g_pathSearchMinXCondition[];
extern const char g_pathSearchMinXFile[];
extern const char g_pathSearchMinYCondition[];
extern const char g_pathSearchMinYFile[];
extern const char g_pathSearchQueueTeamCondition[];
extern const char g_pathSearchQueueTeamFile[];
extern const char g_pathSearchQueueUnitCondition[];
extern const char g_pathSearchQueueUnitFile[];
extern const char g_pathSearchRemoveUnitCondition[];
extern const char g_pathSearchRemoveUnitFile[];
extern const char g_pathSearchDirections[];
extern const char g_searchDebugGenerations[];
extern const char g_pathSearchRows[];
}

static inline PathSearchQueue *queueFor(SquadMember *u) {
    if (!u) Game_Assert(1176, g_pathSearchQueueUnitFile, g_pathSearchQueueUnitCondition);
    if (u->teamIndex >= 9) Game_Assert(1178, g_pathSearchQueueTeamFile, g_pathSearchQueueTeamCondition);
    TilePosition *search = reinterpret_cast<TilePosition *>(u->unknown1c8);
    if (search->x <= 0) Game_Assert(1179, g_pathSearchMinXFile, g_pathSearchMinXCondition);
    if (search->y <= 0) Game_Assert(1180, g_pathSearchMinYFile, g_pathSearchMinYCondition);
    if (search->x >= g_mapWidth) Game_Assert(1181, g_pathSearchMaxXFile, g_pathSearchMaxXCondition);
    if (search->y >= g_mapHeight) Game_Assert(1182, g_pathSearchMaxYFile, g_pathSearchMaxYCondition);
    return &g_pathSearchQueues[u->teamIndex];
}
static inline void removeRequest(PathSearchQueue *queue, SquadMember *u) {
    if (!u) Game_Assert(240, g_pathSearchRemoveUnitFile, g_pathSearchRemoveUnitCondition);
    int index = queue->head;
    int tail = queue->tail;
    while (index != tail) {
        if (queue->entries[index].unit == u && queue->entries[index].id == u->id) {
            if (tail == 0) tail = 999; else --tail;
            queue->entries[index] = queue->entries[tail];
            queue->tail = tail;
            --queue->count;
            if (u->motionState == 3) u->motionState = 0;
            break;
        }
        if (index == 999) index = 0; else ++index;
    }
}
static inline void cancelRequest(SquadMember *u) {
    if (!u) Game_Assert(1231, g_pathSearchCancelUnitFile, g_pathSearchCancelUnitCondition);
    if (u->teamIndex >= 9) Game_Assert(1233, g_pathSearchCancelTeamFile, g_pathSearchCancelTeamCondition);
    removeRequest(&g_pathSearchQueues[u->teamIndex], u);
    if (g_activeSearchUnit == u) g_activeSearchUnit = 0;
}
extern "C" unsigned char __fastcall Unit_QueuePath(SquadMember *u) {
    if (!u) Game_Assert(2308, g_pathSearchContinueFile, g_pathSearchContinueCondition);
    Path_Clear(reinterpret_cast<Path *>(reinterpret_cast<unsigned char *>(u) + 1024));
    // These two 8-byte coordinate fields are established by the retail copy.
    // The pinned VC4.2 profile supports these views into the existing unit layout.
    *reinterpret_cast<TilePosition *>(u->unknown1c8) =
        *reinterpret_cast<TilePosition *>(&u->moveDestinationX);
    PathSearchQueue *queue = queueFor(u);
    cancelRequest(u);
    PlayerPath::cancel(u);
    if (PlayerPath::enqueue(u)) {
        u->motionState = 3;
        u->unknown1e8[0] = 0;
        return 0;
    }
    if (queue->count == 1000) {
        g_reportFile = g_pathSearchFullFile;
        g_reportLine = 1192;
        Game_Report(1, g_pathSearchFullFormat);
        return 0;
    }
    if (!u) Game_Assert(271, g_pathSearchAddUnitFile, g_pathSearchAddUnitCondition);
    if (queue->count < 1000) {
        UnitId_Set(&queue->entries[queue->tail], u);
        if (queue->tail == 999) queue->tail = 0; else ++queue->tail;
        ++queue->count;
    }
    u->motionState = 3;
    u->unknown1e8[0] = 0;
    return 0;
}
