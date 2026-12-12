// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x566a0,0x56706).
// Provisional record views, consistent with the adjacent Trail.c owners.
struct Waypoint {
    int kind;
    int field04;
    int field08;
    int field0c;
    Waypoint *next;
    Waypoint *previous;
};
struct Trail { Waypoint *head; Waypoint *tail; };
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern char trailPath185[], trailTp185[];
}
// Inferred role; original name and complete original TU are unknown.
// Each output write may alias the trail; retain the source-level tail reloads.
extern "C" Waypoint *__fastcall provisional_Trail_GetTail(
    Trail *tp, int *kind, int *field04, int *field08, int *field0c)
{
    if (!tp) Game_Assert(185, trailPath185, trailTp185);
    if (tp->tail) {
        if (kind) *kind = tp->tail->kind;
        if (field04) *field04 = tp->tail->field04;
        if (field08) *field08 = tp->tail->field08;
        if (field0c) *field0c = tp->tail->field0c;
    }
    return tp->tail;
}
