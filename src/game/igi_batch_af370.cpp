// GOG 2.1.0.46 DKREIGN.EXE decoded RVAs [0xaf370,0xaf401) and [0xaf410,0xaf4a1).
// IGI trail-editing helpers: add a waypoint at (x, y) to the pending trail,
// first seeding the pending trail from the selected trail when it is empty.
// Original function names are unknown; Igi_* names are inferred roles
// (queue provisional_sub_af370 / provisional_sub_af410).
struct TrailWaypoint {
    int kind, param, x, y;
    TrailWaypoint *next, *previous;
};
struct TrailList { TrailWaypoint *head, *tail; };
struct IgiTrailRecord { int words[4]; };

extern "C" {
TrailWaypoint *__fastcall provisional_sub_56630(TrailList *, int *, int *, int *, int *);       // RVA 0x56630 head read
TrailWaypoint *__fastcall provisional_Trail_GetTail(TrailList *, int *, int *, int *, int *);   // RVA 0x566a0
TrailWaypoint *__fastcall Trail_InsertWaypoint(TrailList *, TrailWaypoint *, int, int, int, int); // RVA 0x567f0
void __fastcall Trail_AppendCopy(TrailList *, TrailList *);                                       // RVA 0x56c80
TrailWaypoint *__fastcall provisional_Trail_c_routine_at_0x56f40(TrailList *, int, int);          // RVA 0x56f40 find by coords

extern TrailWaypoint *g_igiSelectedWaypoint;  // RVA 0x347278
extern TrailList g_igiPendingTrail;           // RVA 0x347284
TrailList *g_igiSelectedTrail = {};         // RVA 0x34728c
extern char g_igiTrailCreateFlag;             // RVA 0x347294
}

// RVA 0xaf370 (145 B): fastcall(x in ECX, y in EDX); coordinates are masked to 16 bits for the lookup.
extern "C" void __fastcall Igi_AddPendingTrailPointMasked(int x, int y)
{
    if (!g_igiTrailCreateFlag && g_igiSelectedTrail
        && !provisional_sub_56630(&g_igiPendingTrail, 0, 0, 0, 0)) {
        Trail_AppendCopy(&g_igiPendingTrail, g_igiSelectedTrail);
        g_igiSelectedWaypoint = provisional_Trail_GetTail(&g_igiPendingTrail, 0, 0, 0, 0);
    }
    if (!provisional_Trail_c_routine_at_0x56f40(&g_igiPendingTrail, x & 0xffff, y & 0xffff)) {
        g_igiSelectedWaypoint = Trail_InsertWaypoint(&g_igiPendingTrail, g_igiSelectedWaypoint, 0, x, y, 0);
    }
}

// RVA 0xaf410 (145 B): fastcall(x in ECX, y in EDX).
extern "C" void __fastcall Igi_AddPendingTrailPoint(int x, int y)
{
    if (g_igiSelectedTrail && !provisional_sub_56630(&g_igiPendingTrail, 0, 0, 0, 0)) {
        Trail_AppendCopy(&g_igiPendingTrail, g_igiSelectedTrail);
        g_igiSelectedWaypoint = provisional_Trail_GetTail(&g_igiPendingTrail, 0, 0, 0, 0);
    }
    if (provisional_sub_56630(&g_igiPendingTrail, 0, 0, 0, 0)
        && !provisional_Trail_c_routine_at_0x56f40(&g_igiPendingTrail, x, y)) {
        g_igiSelectedWaypoint = Trail_InsertWaypoint(&g_igiPendingTrail, g_igiSelectedWaypoint, 1, x, y, 0);
    }
}
