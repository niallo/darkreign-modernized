// Isolated retained predicate from d03f890, tails-18; no encoding trials.
#include "unit.h"
#include <stdlib.h>
extern "C" {
extern int g_mapWidth, g_mapHeight;
void __fastcall UnitType_GetTilePassability(const UnitType *, int, int, int *, int *);
void * __fastcall Line_MapElementAt(int,int,const char *,int);
extern const char g_unitCanEnterFile1[], g_unitCanEnterFile2[];
}
extern "C" int __fastcall Unit_CanEnterTile(SquadMember *unit,int x,int y,int nx,int ny) {
    int allowed0, slope0, allowed1, slope1;
    if (nx<=0 || g_mapWidth<=nx || ny<=0 || g_mapHeight<=ny) return 0;
    UnitType_GetTilePassability(unit->type,x,y,&allowed0,&slope0);
    UnitType_GetTilePassability(unit->type,nx,ny,&allowed1,&slope1);
    int a=*(unsigned short *)((char *)Line_MapElementAt(x,y,g_unitCanEnterFile1,1309)+12)&31;
    int b=*(unsigned short *)((char *)Line_MapElementAt(nx,ny,g_unitCanEnterFile2,1309)+12)&31;
    int delta=abs(a-b);
    if (delta<=slope0 && slope1>=delta && allowed1) return 1;
    return 0;
}
