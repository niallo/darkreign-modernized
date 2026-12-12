// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x66850, 0x668de) (142 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Igizone.c (queue alias: provisional_sub_66850).
// Semantic name: IgiZone_Deactivate (original symbol name unresolved).

#include "igizone.h"
#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *expression);

extern Zone zones[98]; // RVA 0x343dac (_zones)
extern Zone *activeHead; // RVA 0x346a14 (_activeHead)
extern Zone *activeTail; // RVA 0x346a18 (_activeTail)
extern char retail_source_path_001e3684[]; // RVA 0x1e3684: "D:\\Dev\\Projects\\DarkReign\\Igizone.c"
extern char igizone_assert_zd_range[]; // RVA 0x1e366c: "zd>=0 && zd<ZD_MAXIMUM"
}

extern "C" void __fastcall IgiZone_Deactivate(int zd) {
    if (zd < 0 || zd >= 98) {
        Game_Assert(
            129,
            DR_STR(retail_source_path_001e3684, "D:\\Dev\\Projects\\DarkReign\\Igizone.c"),
            DR_STR(igizone_assert_zd_range, "zd>=0 && zd<ZD_MAXIMUM"));
    }

    Zone *zone = &zones[zd];
    if (zone->prevactive || zone->nextactive) {
        if (zone->prevactive) {
            zone->prevactive->nextactive = zone->nextactive;
        }
        if (zone->nextactive) {
            zone->nextactive->prevactive = zone->prevactive;
        }
        if (zone == activeHead) {
            activeHead = zone->nextactive;
        }
        if (zone == activeTail) {
            activeTail = zone->prevactive;
        }
        zone->nextactive = 0;
        zone->prevactive = 0;
    }
}
