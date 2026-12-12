// LP64 override for src/trail_clear.cpp (provisional_sub_56590).
// Uses 32-bit int fields matching Waypoint in src/trail_append_waypoint.cpp (sizeof == 32).

struct TrailNode56590 {
    unsigned int unknown0;
    unsigned int field4, field8, fieldC;
    TrailNode56590 *next;
    TrailNode56590 *previous;
};
struct TrailHeader56590 {
    TrailNode56590 *head;
    TrailNode56590 *tail;
};

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern const char condition143[], file143[], trailWp61[], trailFile61[], condition124[], file124[];
extern TrailNode56590 *trailFreeHead;
}

inline void recycle56590(TrailNode56590 *wp) {
    if (!wp) Game_Assert(61, trailFile61, trailWp61);
    wp->field4 = 65535;
    wp->field8 = 65535;
    wp->fieldC = 0;
    wp->previous = 0;
    wp->next = trailFreeHead;
    trailFreeHead = wp;
}

inline void clear56590(TrailHeader56590 *tp) {
    if (!tp) Game_Assert(124, file124, condition124);
    tp->tail = 0;
    tp->head = 0;
}

extern "C" void __fastcall provisional_sub_56590(TrailHeader56590 *tp) {
    if (!tp) Game_Assert(143, file143, condition143);
    TrailNode56590 *wp = tp->head;
    while (wp) {
        TrailNode56590 *next = wp->next;
        recycle56590(wp);
        wp = next;
    }
    clear56590(tp);
}
