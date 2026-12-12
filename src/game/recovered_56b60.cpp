// GOG 2.1.0.46 DKREIGN.EXE RVA [0x56b60,0x56c78).
// Provisional identities and record views supported by adjacent Trail.c owners.
struct Waypoint {
    int kind, field04, field08, field0c;
    Waypoint *next, *previous;
};
struct Trail { Waypoint *head, *tail; };
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern char trailTp353[], retail_source_path_001db770[];
extern char trailCt165[], trailPath165[], trailTp292[], trailFile292[];
extern char trailWp61[], trailFile61[];
extern Waypoint *trailFreeHead;
}
static inline void recycle(Waypoint *wp)
{
    if (!wp) Game_Assert(61, trailFile61, trailWp61);
    wp->field04 = 0xffff;
    wp->field08 = 0xffff;
    wp->field0c = 0;
    wp->previous = 0;
    wp->next = trailFreeHead;
    trailFreeHead = wp;
}
static inline void readHead(Trail *tp, int *kind, int *x, int *y, int *z)
{
    if (!tp) Game_Assert(165, trailPath165, trailCt165);
    if (tp->head) {
        if (kind) *kind = tp->head->kind;
        if (x) *x = tp->head->field04;
        if (y) *y = tp->head->field08;
        if (z) *z = tp->head->field0c;
    }
}
static inline void removeHead(Trail *tp, Waypoint *wp)
{
    if (!tp) Game_Assert(292, trailFile292, trailTp292);
    Waypoint *next = wp->next;
    if (tp->head == wp) tp->head = next;
    if (tp->tail == wp) tp->tail = wp->previous;
    if (wp->previous) wp->previous->next = wp->next;
    if (wp->next) wp->next->previous = wp->previous;
    recycle(wp);
}
extern "C" int __fastcall provisional_Trail_c_routine_at_0x56b60(
    Trail *tp, int *kind, int *x, int *y, int *z)
{
    if (!tp) Game_Assert(353, retail_source_path_001db770, trailTp353);
    readHead(tp, kind, x, y, z);
    Waypoint *wp = tp->head;
    if (wp) {
        removeHead(tp, wp);
        return 1;
    }
    return 0;
}
