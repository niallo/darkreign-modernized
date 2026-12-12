#include <stdio.h>
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0xcf320 (57 bytes)
// Queue symbol: provisional_sub_cf320; semantic name: Orders_DumpUnitState

#include "retail_strings.h"

struct UnitTypeInfo {
    unsigned char pad00[0x44];
    char name[1];               // +0x44
};

struct UnitDumpInfo {
    const UnitTypeInfo *type;   // +0x00
    int id;                     // +0x04
    unsigned char pad08[0x08];
    unsigned char team;         // +0x10
    unsigned char pad11[0xcf];
    int hitPoints;              // +0xe0
    unsigned char pade4[0x48];
    int tileX;                  // +0x12c
    int tileY;                  // +0x130
};

extern "C" {
#ifndef DR_PORT_NATIVE
    __declspec(dllimport) int __cdecl fprintf(FILE *stream, const char *format, ...);
#endif
    extern char g_ordersDumpUnitFormat[]; // RVA 0x1fc214
}

extern "C" void __fastcall Orders_DumpUnitState(const UnitDumpInfo *unit, FILE *stream)
{
    fprintf(
        stream,
        DR_STR(g_ordersDumpUnitFormat, "Unit id:[%4d] team:[%d] x:[%4d] y:[%4d] hp:[%4d] type:[%s]\n"),
        unit->id,
        unit->team,
        unit->tileX,
        unit->tileY,
        unit->hitPoints,
        unit->type->name
    );
}
