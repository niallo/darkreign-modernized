// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x82d20, 0x82d69) (73 bytes)
// Queue symbol: @Save_RegisterSquad@4 (bound at RVA 0x82d20)
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)

#include "squad.h"

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
}

extern "C" void __fastcall Save_RegisterSquad(Squad *squad) {
    Save_RegisterPointer(&squad->members.cachedCell, squad->members.cachedCell, 0x6e);
    Save_RegisterPointer(&squad->members.head, squad->members.head, 0x6e);
    Save_RegisterPointer(&squad->members.tail, squad->members.tail, 0x6e);
    Save_RegisterPointer(&squad->partner, squad->partner, 0x76);
    Save_RegisterPointer(&squad->owner, squad->owner, 0x89);
}
