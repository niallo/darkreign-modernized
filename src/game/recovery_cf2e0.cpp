#include <stdio.h>
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0xcf2e0 (52 bytes)
// Queue symbol: provisional_sub_cf2e0; semantic name: Orders_DumpBuildingState

#include "retail_strings.h"

struct BuildingTypeInfo {
    unsigned char pad00[0xc8];
    char name[1];               // +0xc8
};

struct BuildingDumpInfo {
    const BuildingTypeInfo *type; // +0x00
    unsigned char pad04[0x48];
    int id;                       // +0x4c
    int team;                     // +0x50
    int orderState;               // +0x54
    unsigned char pad58[0x10];
    int hitPoints;                // +0x68
    unsigned char pad6c[0x04];
    int tileX;                    // +0x70
    int tileY;                    // +0x74
};

extern "C" {
#ifndef DR_PORT_NATIVE
    __declspec(dllimport) int __cdecl fprintf(FILE *stream, const char *format, ...);
#endif
    extern char g_ordersDumpBuildingFormat[]; // RVA 0x1fc1c8
}

extern "C" void __fastcall Orders_DumpBuildingState(const BuildingDumpInfo *building, FILE *stream)
{
    fprintf(
        stream,
        DR_STR(g_ordersDumpBuildingFormat, " ! Build id:[%4d] team:[%d] x:[%4d] y:[%4d] hp:[%4d] ord:[%3d] type:[%s]\n"),
        building->id,
        building->team,
        building->tileX,
        building->tileY,
        building->hitPoints,
        building->orderState,
        building->type->name
    );
}
