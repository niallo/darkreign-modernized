#include "retail_strings.h"
#include "trail.h"

// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0x567f0, 0x568db), 235 bytes.
// Trail.c: inserts a newly allocated waypoint after `after` (or at the list
// head when `after` is null), updating adjacent links and initializing `tail`
// if the trail was previously empty.

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_Allocate(unsigned size);
unsigned __cdecl Game_Error(int category, const char *format, ...);
extern const char *g_errorFile;
extern int g_errorLine;
extern TrailWaypoint *trailFreeHead;
extern int trailWaypointCount;
extern char trailTp253[];
extern char trailWaypointText[];
extern char retail_source_path_001db6a8[];
extern char retail_source_path_001db54c[];
}

static inline void clearWaypoint(TrailWaypoint *wp)
{
    wp->kind = 0;
    wp->param = 0;
    wp->x = 0;
    wp->y = 0;
    wp->next = 0;
    wp->previous = 0;
}

static inline TrailWaypoint *allocateWaypoint()
{
    TrailWaypoint *wp;
    if (trailFreeHead) {
        wp = trailFreeHead;
        trailFreeHead = wp->next;
    } else {
        wp = static_cast<TrailWaypoint *>(Game_Allocate(sizeof(TrailWaypoint)));
        if (!wp) {
            g_errorFile = DR_STR(retail_source_path_001db54c,
                                 "D:\\Dev\\Projects\\DarkReign\\Trail.c");
            g_errorLine = 40;
            Game_Error(3, DR_STR(trailWaypointText, "waypoint"));
        }
        ++trailWaypointCount;
    }
    // Retail clears through wp even after the allocation error path. Preserve
    // this pinned VC4.2 behavior; a returning error with null wp has undefined
    // behavior in C++. Other compiler profiles require separate verification.
    clearWaypoint(wp);
    return wp;
}

extern "C" TrailWaypoint *__fastcall Trail_InsertWaypoint(
    TrailList *tp, TrailWaypoint *after, int kind, int param, int x, int y)
{
    if (!tp) {
        DR_ASSERT_FILE_AT(253,
                          retail_source_path_001db6a8,
                          "D:\\Dev\\Projects\\DarkReign\\Trail.c",
                          trailTp253,
                          "tp");
    }
    TrailWaypoint *wp = allocateWaypoint();
    if (wp) {
        wp->kind = kind;
        wp->param = param;
        wp->x = x;
        wp->y = y;
        wp->previous = after;
        if (after) {
            wp->next = after->next;
            after->next = wp;
        } else {
            wp->next = tp->head;
            tp->head = wp;
        }
        if (wp->next)
            wp->next->previous = wp;
        if (!tp->tail)
            tp->tail = wp;
    }
    return wp;
}
