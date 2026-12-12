// GOG 2.1.0.46 DKREIGN.EXE RVA [0x56f40,0x56f87).
// Provisional views only; original names and full source TU are unknown.
// Field offsets agree with retained Trail append/remove/next views.
struct TrailWaypointView {
    int kind, field04, field08, field0c;
    TrailWaypointView *next, *previous;
};
struct TrailView { TrailWaypointView *head, *tail; };
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern char trailTp485[], trailPath485[];
}
extern "C" TrailWaypointView *__fastcall provisional_Trail_c_routine_at_0x56f40(
    TrailView *tp, int field04, int field08)
{
    if (!tp) Game_Assert(485, trailPath485, trailTp485);
    TrailWaypointView *wp = tp->head;
    while (wp) {
        if (wp->field04 == field04 && wp->field08 == field08)
            return wp;
        wp = wp->next;
    }
    return 0;
}
