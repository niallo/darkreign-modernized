#include "game_error.h"
// Provisional field layout: only retail-observed offsets have semantic names.
#include <string.h>
struct UnitAllocationPoint { int x, y; };
struct UnitAllocationPartLink { unsigned char unknown00[240]; UnitAllocationPartLink *next; };
struct UnitAllocationRecord {
 unsigned char unknown00[400];
 UnitAllocationPoint tile;            // arm64: 400 (SquadMember::x, y)
 UnitAllocationPoint scaled;          // arm64: 408
 unsigned char unknown13c[596 - 416]; // -> 596 (after moveDestinationY@584)
 UnitAllocationPoint previous;        // arm64: 596
 unsigned char unknown1d8[2]; unsigned char flag1da;
 unsigned char unknown1db[704 - 607]; // -> 704 (SquadMember::parts)
 UnitAllocationPartLink *parts;       // arm64: 704
 unsigned char unknown21c[736 - 712]; // -> 736 (TileOccupantUnit::teamNext)
 UnitAllocationRecord *nextFree;      // arm64: 736
 unsigned char unknown220[1408 - 744]; // total 1408 bytes (1024..1055 PathWithEnd, 1088..1343 MapgridLinks[16])
};
extern "C" {
extern const char literal_1e7480[] = "x > 0";
extern const char literal_1e7488[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
void __fastcall Game_Assert(int, const char *, const char *);
extern const char literal_1e74b0[] = "y > 0";
extern const char literal_1e74b8[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern int g_mapWidth;
extern const char literal_1e74e0[] = "x < mapsizex";
extern const char literal_1e74f0[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern int g_mapHeight;
extern const char literal_1e7518[] = "y < mapsizey";
extern const char literal_1e7528[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern UnitAllocationRecord * free_units;
void * __fastcall Game_Allocate(unsigned);
extern const char * g_errorFile;
extern const char literal_1e71bc[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern int g_errorLine;
extern const char literal_1e71e4[] = "unit";

extern int allocated_units;
extern const char literal_1e7384[] = "x > 0";
extern const char literal_1e738c[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char literal_1e73b4[] = "y > 0";
extern const char literal_1e73bc[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char literal_1e73e4[] = "x < mapsizex";
extern const char literal_1e73f4[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char literal_1e741c[] = "y < mapsizey";
extern const char literal_1e742c[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char literal_1e7454[] = "u";
extern const char literal_1e7458[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
void __fastcall provisional_initialize(UnitAllocationRecord *, void *, int, int);
extern const char literal_1e7868[] = "u";
extern const char literal_1e786c[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char literal_1e7894[] = "x>0";
extern const char literal_1e7898[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char literal_1e78c0[] = "x<mapsizex";
extern const char literal_1e78cc[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char literal_1e78f4[] = "y>0";
extern const char literal_1e78f8[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
extern const char literal_1e7920[] = "y<mapsizey";
extern const char literal_1e792c[] = "D:\\Dev\\Projects\\DarkReign\\Unitinit.c";
void __fastcall provisional_sub_67ac0(UnitAllocationPartLink *);
void __fastcall Unit_UpdateShadowDisplay(UnitAllocationRecord *);
void __fastcall Unit_AddToTile(UnitAllocationRecord *);
UnitAllocationRecord *__fastcall provisional_Unitinit_c_routine_at_0x730c0(void *type, int parameter, int id, int x, int y) {
 if (!(x>0)) Game_Assert(911, literal_1e7488, literal_1e7480);
 if (!(y>0)) Game_Assert(912, literal_1e74b8, literal_1e74b0);
 if (!(x<g_mapWidth)) Game_Assert(913, literal_1e74f0, literal_1e74e0);
 if (!(y<g_mapHeight)) Game_Assert(914, literal_1e7528, literal_1e7518);
 UnitAllocationRecord *u;
 if (free_units) { u=free_units; free_units=u->nextFree; }
 else {
  u=(UnitAllocationRecord *)Game_Allocate(sizeof(UnitAllocationRecord));
  if (!u) { g_errorFile=literal_1e71bc; g_errorLine=303; Game_Error(3,literal_1e71e4); }
  ++allocated_units;
 }
 memset(u,0,sizeof(UnitAllocationRecord));
 if (!(x>0)) Game_Assert(882, literal_1e738c, literal_1e7384);
 if (!(y>0)) Game_Assert(883, literal_1e73bc, literal_1e73b4);
 if (!(x<g_mapWidth)) Game_Assert(884, literal_1e73f4, literal_1e73e4);
 if (!(y<g_mapHeight)) Game_Assert(885, literal_1e742c, literal_1e741c);
 if (!((unsigned long)u)) Game_Assert(886, literal_1e7458, literal_1e7454);
 provisional_initialize(u,type,parameter,id);
 if (!((unsigned long)u)) Game_Assert(1209, literal_1e786c, literal_1e7868);
 if (!(x>0)) Game_Assert(1210, literal_1e7898, literal_1e7894);
 if (!(x<g_mapWidth)) Game_Assert(1211, literal_1e78cc, literal_1e78c0);
 if (!(y>0)) Game_Assert(1212, literal_1e78f8, literal_1e78f4);
 if (!(y<g_mapHeight)) Game_Assert(1213, literal_1e792c, literal_1e7920);
 u->tile.x=x; u->tile.y=y;
 u->previous=u->tile;
 u->flag1da=0;
 u->scaled.x=u->tile.x*24;
 u->scaled.y=u->tile.y*24;
 for (UnitAllocationPartLink *part=u->parts; part; part=part->next) provisional_sub_67ac0(part);
 Unit_UpdateShadowDisplay(u);
 Unit_AddToTile(u);
 return u;
}
}
