// GOG 2.1.0.46 DKREIGN.EXE RVA [0x56e50,0x56f36).
// Provisional names and minimal record views; offsets agree with TrailView's
// admitted append/remove routines. No original function name is established.
struct TrailWaypointView {
    int kind, field04, field08, field0c;
    TrailWaypointView *next, *previous;
};
struct TrailView { TrailWaypointView *head, *tail; };
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
unsigned char __cdecl Game_Report(int, const char *, ...);
extern const char *g_reportFile;
extern int g_reportLine;
extern char trailCt428[], trailDir429[], trailCwp430[];
extern char trailPath428[], trailPath429[], trailPath430[], trailPath471[];
extern char trailUnknownMode[];
}

extern "C" TrailWaypointView *__fastcall Trail_NextWaypoint(
    TrailView *ct, TrailWaypointView *cwp, int mode, int *dir)
{
    if (!ct) Game_Assert(428, trailPath428, trailCt428);
    if (!dir) Game_Assert(429, trailPath429, trailDir429);
    if (!cwp) Game_Assert(430, trailPath430, trailCwp430);
    switch (mode) {
    case 0: {
        TrailWaypointView *next, *other;
        if (*dir == 1) {
            next = cwp->previous;
            other = cwp->next;
        } else {
            next = cwp->next;
            other = cwp->previous;
        }
        if (!next) {
            *dir = (*dir != 1);
            next = other;
        }
        return next;
    }
    case 1:
        return cwp->next ? cwp->next : ct->head;
    case 2:
        return cwp->next ? cwp->next : 0;
    default:
        g_reportFile = trailPath471;
        g_reportLine = 471;
        Game_Report(1, trailUnknownMode, mode);
        return 0;
    }
}
