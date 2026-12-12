// GOG 2.1.0.46 DKREIGN.EXE [0x83880, 0x8389b) (27 bytes).
// Legacy binding / queue symbol: @provisional_83880@4 (proposed rename:
// @Save_RegisterTrail@4).
// Registers a TRAIL (tag 0x1f) record's head (+0x00) and tail (+0x04)
// WAYPOINT (tag 0x26) pointer slots via Save_RegisterPointer (RVA 0x8e250).

struct SaveWaypointRecord;

struct SaveTrailRecord {
    SaveWaypointRecord *head; // +0x00
    SaveWaypointRecord *tail; // +0x04
};

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
}

extern "C" void __fastcall Save_RegisterTrail(SaveTrailRecord *trail) {
    Save_RegisterPointer(&trail->head, trail->head, 0x26);
    Save_RegisterPointer(&trail->tail, trail->tail, 0x26);
}
