// Provisional views of the Trail.c records used in this span.
struct Waypoint {
    int kind;
    int field04;
    int field08;
    int field0c;
    Waypoint *next;
    Waypoint *previous;
};

struct Trail {
    Waypoint *head;
    Waypoint *tail;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern char trailFile61[], trailWp61[];
extern char trailFile291[], trailWp291[], trailFile292[], trailTp292[];
extern char trailFile325[], trailWp325[], trailFile326[], trailTp326[];
extern Waypoint *trailFreeHead;
}

static inline void recycle(Waypoint *wp)
{
    if (!wp)
        Game_Assert(61, trailFile61, trailWp61);
    wp->field04 = 0xffff;
    wp->field08 = 0xffff;
    wp->field0c = 0;
    wp->previous = 0;
    wp->next = trailFreeHead;
    trailFreeHead = wp;
}

static inline Waypoint *unlinkWaypoint(Trail *tp, Waypoint *wp)
{
    if (!wp)
        Game_Assert(291, trailFile291, trailWp291);
    if (!tp)
        Game_Assert(292, trailFile292, trailTp292);
    Waypoint *neighbor = wp->next ? wp->next : wp->previous;
    if (tp->head == wp)
        tp->head = wp->next;
    if (tp->tail == wp)
        tp->tail = wp->previous;
    if (wp->previous)
        wp->previous->next = wp->next;
    if (wp->next)
        wp->next->previous = wp->previous;
    recycle(wp);
    return neighbor;
}

extern "C" Waypoint *__fastcall Trail_RemoveWaypointGroup(Trail *tp, Waypoint *wp)
{
    if (!wp)
        Game_Assert(325, trailFile325, trailWp325);
    if (!tp)
        Game_Assert(326, trailFile326, trailTp326);
    if (wp->kind == 0) {
        while (wp->next && wp->next->kind == 1)
            unlinkWaypoint(tp, wp->next);
    }
    Waypoint *neighbor = wp->next ? wp->next : wp->previous;
    unlinkWaypoint(tp, wp);
    return neighbor;
}

extern "C" {
char trailWp325[] = "wp";
char trailTp326[] = "tp";
char trailWp291[] = "wp";
char trailTp292[] = "tp";
char trailWp61[] = "wp";
}

extern "C" {
#pragma data_seg(".data")
Waypoint *trailFreeHead = 0;
#pragma data_seg()
char trailFile61[] = "D:\\Dev\\Projects\\DarkReign\\Trail.c";
char trailFile291[] = "D:\\Dev\\Projects\\DarkReign\\Trail.c";
char trailFile292[] = "D:\\Dev\\Projects\\DarkReign\\Trail.c";
char trailFile325[] = "D:\\Dev\\Projects\\DarkReign\\Trail.c";
char trailFile326[] = "D:\\Dev\\Projects\\DarkReign\\Trail.c";
}

// The retail assertion paths and free list are shared with the recovered Trail.c unit.
#include "game_error.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
extern int trailWaypointCount;
extern char trailDestination375[], trailSource376[], trailTp211[], trailWaypointText[];
extern char retail_source_path_001db79c[], retail_source_path_001db7c8[];
extern char retail_source_path_001db680[], retail_source_path_001db54c[];
}

static inline void clearWaypoint(Waypoint *wp)
{
    wp->kind = 0;
    wp->field04 = 0;
    wp->field08 = 0;
    wp->field0c = 0;
    wp->next = 0;
    wp->previous = 0;
}

static inline Waypoint *allocateWaypoint()
{
    Waypoint *wp;
    if (trailFreeHead) {
        wp = trailFreeHead;
        trailFreeHead = wp->next;
    } else {
        wp = static_cast<Waypoint *>(Game_Allocate(sizeof(Waypoint)));
        if (!wp) {
            g_errorFile = retail_source_path_001db54c;
            g_errorLine = 40;
            Game_Error(3, trailWaypointText);
        }
        ++trailWaypointCount;
    }
    clearWaypoint(wp);
    return wp;
}


static inline void appendWaypoint(Trail *tp, int kind, int field04, int field08, int field0c)
{
    if (!tp)
        Game_Assert(211, retail_source_path_001db680, trailTp211);
    Waypoint *wp = allocateWaypoint();
    if (wp) {
        wp->kind = kind;
        wp->field04 = field04;
        wp->field08 = field08;
        wp->field0c = field0c;
        wp->next = 0;
        wp->previous = tp->tail;
        if (tp->tail)
            tp->tail->next = wp;
        else
            tp->head = wp;
        tp->tail = wp;
    }
}

static inline Waypoint *firstWaypoint(const Trail *tp)
{
    return tp->head;
}

static inline Waypoint *nextWaypoint(const Waypoint *wp)
{
    return wp->next;
}

extern "C" void __fastcall Trail_AppendCopy(Trail *destination, const Trail *source)
{
    if (!destination)
        Game_Assert(375, retail_source_path_001db79c, trailDestination375);
    if (!source)
        Game_Assert(376, retail_source_path_001db7c8, trailSource376);
    for (Waypoint *wp = firstWaypoint(source); wp; wp = nextWaypoint(wp))
        appendWaypoint(destination, wp->kind, wp->field04, wp->field08, wp->field0c);
}
