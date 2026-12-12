// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x28e80, 0x28e95) (21 bytes)
// Bound symbol: @IgiZone_Invalidate@4
// Compiler profile: vc42-squad (Visual C++ 4.2)
//
// Marks the in-game interface zone's dirty flag (`zones[zoneId].flag16 = 1`,
// offset +0x16 inside the 116-byte Zone record at _zones RVA 0x343dac,
// yielding effective target RVA 0x343dc2).

#include "igizone.h"

void __fastcall IgiZone_Invalidate(int zoneId) {
    zones[zoneId].flag16 = 1;
}
