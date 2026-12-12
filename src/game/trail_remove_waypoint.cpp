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

// Provisional name. Caller RVA 0xe93e9 supplies ECX=trail, EDX=waypoint.
// Standalone reconstruction of the span, using the source-supported neighbor views.
extern "C" Waypoint *__fastcall Trail_RemoveWaypoint(Trail *tp, Waypoint *wp)
{
    return unlinkWaypoint(tp, wp);
}
