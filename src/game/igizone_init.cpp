// Contains reviewed behavioral reconstructions; see config/match-evidence.json
// and docs/drive/behavioral-backlog-admission.md. These are complete, not byte-exact.
#include "igizone.h"

extern "C" {
extern Zone zones[98];
extern int zoneCount;
void __fastcall Game_Assert(int, const char *, const char *);
char igizone_indexCondition_1e3400[] = "zd>=0 && zd<ZD_MAXIMUM";
char igizone_indexFile_1e3418[] = "D:\\Dev\\Projects\\DarkReign\\Igizone.c";
char igizone_typeCondition_1e343c[] = "type>=0 && type<ZT_MAXIMUM";
char typeFile[] = "D:\\Dev\\Projects\\DarkReign\\Igizone.c";
char leftCondition[] = "lx<=IGI_ZONEXMAX";
char leftFile[] = "D:\\Dev\\Projects\\DarkReign\\Igizone.c";
char topCondition[] = "ly<=IGI_ZONEYMAX";
char topFile[] = "D:\\Dev\\Projects\\DarkReign\\Igizone.c";
char rightCondition[] = "rx<=IGI_ZONEXMAX";
char rightFile[] = "D:\\Dev\\Projects\\DarkReign\\Igizone.c";
char bottomCondition[] = "ry<=IGI_ZONEYMAX";
char bottomFile[] = "D:\\Dev\\Projects\\DarkReign\\Igizone.c";
char boundsCondition[] = "lx<rx && ly<ry";
char boundsFile[] = "D:\\Dev\\Projects\\DarkReign\\Igizone.c";
char prevCondition[] = "igi_nfo.zone.data[zd].prevactive == NULL";
char prevFile[] = "D:\\Dev\\Projects\\DarkReign\\Igizone.c";
char nextCondition[] = "igi_nfo.zone.data[zd].nextactive == NULL";
char nextFile[] = "D:\\Dev\\Projects\\DarkReign\\Igizone.c";
}

extern "C" void __fastcall IgiZone_Init(int zd, int type,
    unsigned short lx, unsigned short ly, unsigned short rx, unsigned short ry,
    unsigned short value, unsigned long argument)
{
    if (!(zd >= 0 && zd < 98))
        Game_Assert(39, igizone_indexFile_1e3418, igizone_indexCondition_1e3400);
    if (!(type >= 0 && type < 6))
        Game_Assert(40, typeFile, igizone_typeCondition_1e343c);
    if (!(lx <= 639))
        Game_Assert(41, leftFile, leftCondition);
    if (!(ly <= 479))
        Game_Assert(42, topFile, topCondition);
    if (!(rx <= 639))
        Game_Assert(43, rightFile, rightCondition);
    if (!(ry <= 479))
        Game_Assert(44, bottomFile, bottomCondition);
    if (!(lx < rx && ly < ry))
        Game_Assert(45, boundsFile, boundsCondition);
    if (!(zones[zd].prevactive == 0))
        Game_Assert(46, prevFile, prevCondition);
    if (!(zones[zd].nextactive == 0))
        Game_Assert(47, nextFile, nextCondition);

    Zone *zone = &zones[zd];
    zone->id = zd;
    zone->state = 0;
    zone->type = type;
    zone->lx = lx;
    zone->ly = ly;
    zone->rx = rx;
    zone->ry = ry;
    zone->flag16 = 1;
    zone->nextactive = 0;
    zone->prevactive = 0;
    zone->argument = argument;
    zone->value = value;
    zone->flag17 = 1;
    ++zoneCount;
}
