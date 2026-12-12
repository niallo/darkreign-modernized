// GOG 2.1.0.46 DKREIGN.EXE. Local partial record views retain unknown fields.
#include "linklist.h"
#include "genllist_types.h"
#include "pcx.h"
#include "game_report.h"
#include "game_error.h"
#include "retail_strings.h"

struct AiTransportTeam {
    int id;
    unsigned char reserved04[0x29c - 4];
    LinkList unassignedTransports;
    LinkList assignedTransports;
};
struct AiTransport { void *type; int id; };
struct BuildReservation { short x, y, width, height; };
struct BlipCreateRecord {
    void *style;
    unsigned char expired;
    unsigned char reserved05[0x18 - 5];
    BlipCreateRecord *previous;
    BlipCreateRecord *next;
};
extern "C" {
extern unsigned char g_buildReservationUsed[][32];
extern BuildReservation g_buildReservations[][32];
extern BlipCreateRecord *blipRecordCreateHead;
extern GenList *regions_330334;
extern char g_graphicsPath[];
extern const char text_1d7a10[], text_1d7a34[];
extern const char retail_source_path_001d7af4[], retail_source_path_001d7b30[];
extern const char g_aibuildReservedHeading[], g_aibuildReservedRectangle[];
extern const char waveLoadFile[], waveLoadError[];
void __fastcall Game_FreeSlot(void *slot);
void __fastcall provisional_sub_6ac30(GenList *list);
void *__fastcall provisional_sub_6a7a0(GenList *list);

// RVA 0x4aad0; queue provisional_sub_4aad0. Name retained in report string.
void __fastcall AIBuild_AssignedTransportAdd(AiTransportTeam *team, AiTransport *transport)
{
    g_reportFile = DR_STR(text_1d7a10, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 952;
    Game_Report(0x100, DR_STR(text_1d7a34, "AIBuild_AssignedTransportAdd team %d Transport %d\n"), team->id, transport->id);
    List_Prepend(&team->assignedTransports, transport);
}
// RVA 0x4b010; queue provisional_sub_4b010. Signed half-open rectangle test.
int __fastcall AIBuild_IsPointReserved(int team, int x, int y)
{
    int found = 0;
    BuildReservation *area = g_buildReservations[team];
    for (int slot = 0; slot < 32 && !found; ++slot, ++area) {
        if (g_buildReservationUsed[team][slot]) {
            int left = area->x;
            int top = area->y;
            if (x >= left && y >= top && x < left + area->width && y < top + area->height)
                found = 1;
        }
    }
    return found;
}
// RVA 0x4b100; queue provisional_sub_4b100. Report inclusive far corner.
void __fastcall AIBuild_DumpReservedAreas(int team)
{
    g_reportFile = DR_STR(retail_source_path_001d7af4, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 1384;
    Game_Report(0x100, DR_STR(g_aibuildReservedHeading, "Dumping Reserved Areas\n"));
    BuildReservation *area = g_buildReservations[team];
    for (int slot = 0; slot < 32; ++slot, ++area) {
        if (g_buildReservationUsed[team][slot]) {
            g_reportFile = DR_STR(retail_source_path_001d7b30, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
            g_reportLine = 1393;
            Game_Report(0x100, DR_STR(g_aibuildReservedRectangle, "   (%d, %d)->(%d, %d)"),
                area->x, area->y, area->x + area->width - 1, area->y + area->height - 1);
        }
    }
}
// RVA 0x54290; queue provisional_sub_54290. EAX forwards load/error result.
unsigned __fastcall Wave_LoadBitmap(GraphBitmap *bitmap, int width, int height, const char *name)
{
    unsigned result = Pcx_LoadBitmap(g_graphicsPath, name, bitmap, width, height);
    if (!result) {
        g_errorFile = DR_STR(waveLoadFile, "D:\\Dev\\Projects\\DarkReign\\Swave.c");
        g_errorLine = 313;
        result = Game_Error(4, DR_STR(waveLoadError, "Could not load [%s]"), name);
    }
    return result;
}
// RVA 0x55a70; queue provisional_sub_55a70. Only flag value 1 is removed.
void __fastcall Blip_RemoveExpiredRecords()
{
    BlipCreateRecord *record = blipRecordCreateHead;
    while (record) {
        BlipCreateRecord *next = record->next;
        if (record->expired == 1) {
            BlipCreateRecord *removed = record;
            if (record->previous) record->previous->next = record->next;
            if (record->next) record->next->previous = record->previous;
            if (record == blipRecordCreateHead) blipRecordCreateHead = record->next;
            Game_FreeSlot(&removed);
        }
        record = next;
    }
}
// RVA 0x56090; queue provisional_sub_56090. Shared GenList::count is +0x0c.
void __fastcall Regions_ClearEntries()
{
    provisional_sub_6ac30(regions_330334);
    while (regions_330334->count) {
        void *removed = provisional_sub_6a7a0(regions_330334);
        Game_FreeSlot(&removed);
    }
}
// RVA 0x5ad10; queue provisional_sub_5ad10. Unsigned samples, signed limits.
void __fastcall Raster_MarkHeightRange(unsigned short **source, unsigned short **destination,
    int minimum, int maximum, int rows, int columns)
{
    for (; rows > 0; --rows, ++source, ++destination) {
        for (int column = 0; column < columns; ++column) {
            int sample = (*source)[column];
            if (minimum <= sample && maximum >= sample) (*destination)[column] = 2001;
            else (*destination)[column] = 0;
        }
    }
}
}
