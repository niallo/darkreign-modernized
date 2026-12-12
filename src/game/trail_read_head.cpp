// GOG 2.1.0.46 DKREIGN.EXE RVA [0x56630,0x56691).
// Provisional function and scalar names. Record views follow the retained
// src/trail_append_waypoint.cpp; no common owner header currently exists.
struct Waypoint {
    int kind, field04, field08, field0c;
    Waypoint *next, *previous;
};
struct Trail { Waypoint *head, *tail; };
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern char trailCt165[], trailPath165[];
}
extern "C" Waypoint *__fastcall provisional_sub_56630(
    Trail *ct, int *kind, int *field04, int *field08, int *field0c)
{
    if (!ct) Game_Assert(165, trailPath165, trailCt165);
    if (ct->head) {
        if (kind) *kind = ct->head->kind;
        if (field04) *field04 = ct->head->field04;
        if (field08) *field08 = ct->head->field08;
        if (field0c) *field0c = ct->head->field0c;
    }
    return ct->head;
}
