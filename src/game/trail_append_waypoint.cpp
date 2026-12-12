// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0x56710, 0x567e9).
// The original function/type names and scalar meanings remain unestablished.
// Layout and helper spelling follow src/trail_remove_group.cpp's retained
// append-copy reconstruction. Retail accesses establish the offsets below.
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
void *__fastcall Game_Allocate(unsigned size);
unsigned __cdecl Game_Error(int category, const char *format, ...);
extern const char *g_errorFile;
extern int g_errorLine;
extern Waypoint *trailFreeHead;
extern int trailWaypointCount;
extern char trailTp211[], trailWaypointText[];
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
    // Retail clears through wp even after the allocation error path. Preserve
    // this pinned VC4.2 behavior; a returning error with null wp has undefined
    // behavior in C++. Other compiler profiles require separate verification.
    clearWaypoint(wp);
    return wp;
}

extern "C" Waypoint *__fastcall provisional_Trail_AppendWaypoint(
    Trail *tp, int kind, int field04, int field08, int field0c)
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
    return wp;
}
