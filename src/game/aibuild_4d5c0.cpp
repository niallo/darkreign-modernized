#include "dr_types.h"
// Behavioral reconstruction of provisional_sub_4d5c0
// Retail target: GOG 2.1.0.46 DKREIGN.EXE (decoded build/game.pe)
// RVA [0x4d5c0, 0x4dac2) (1282 bytes), profile vc42-squad.
// Source clues: D:\Dev\Projects\DarkReign\Aibuild.c (assert line 3087, report line 3733).

#include <stddef.h>
#include "aibuild_team_lp64.h"
#include "game_report.h"

struct BuildSearchState {
    int radius;
    int cooldown;
    int inProgress;
};

struct AibuildTeam {
    int id;
    unsigned char unknown04[0x280 - 4];
    int baseX;
    int baseY;
#ifdef DR_PORT_LP64
    unsigned char unknown288[AITEAM_LP64_SEARCH_STATE - 0x288];
#else
    unsigned char unknown288[0x6bc - 0x288];
#endif
    BuildSearchState searchState[1];
};
#ifdef DR_PORT_LP64
static_assert(offsetof(AibuildTeam, baseX) == AITEAM_LP64_BASE_X, "LP64 baseX");
static_assert(offsetof(AibuildTeam, baseY) == AITEAM_LP64_BASE_Y, "LP64 baseY");
static_assert(offsetof(AibuildTeam, searchState) == AITEAM_LP64_SEARCH_STATE, "LP64 searchState");
#endif

struct BuildingType {
    int index;
    unsigned char unknown04[0xc8 - 4];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_200_0[4];
#endif
    char name[0x224 - 0xc8];
    unsigned int unknown224_lo : 16;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_550_1[20];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_550_3[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_550_5[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_550_6[4];
#endif
    signed int width : 4;
    signed int height : 4;
    unsigned int unknown224_hi : 8;
    unsigned char unknown228[0x27c - 0x228];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_636_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_636_4[4];
#endif
    unsigned int flags27c;
};

DR_I386_SIZE_CHECK(BuildSearchStateSize, sizeof(BuildSearchState) == 0xc);
DR_I386_SIZE_CHECK(TeamBaseXOffset, offsetof(AibuildTeam, baseX) == 0x280);
DR_I386_SIZE_CHECK(TeamBaseYOffset, offsetof(AibuildTeam, baseY) == 0x284);
DR_I386_SIZE_CHECK(TeamSearchStateOffset, offsetof(AibuildTeam, searchState) == 0x6bc);
DR_I386_SIZE_CHECK(BuildingNameOffset, offsetof(BuildingType, name) == 0xc8);
DR_I386_SIZE_CHECK(BuildingUnknown228Offset, offsetof(BuildingType, unknown228) == 0x228);
DR_I386_SIZE_CHECK(BuildingFlags27cOffset, offsetof(BuildingType, flags27c) == 0x27c);

extern "C" {
__declspec(dllimport) unsigned long __stdcall timeGetTime();
void __fastcall Game_Assert(int line, const char *file, const char *condition);
BuildingType *__fastcall Prereq_GetBuildingType(int buildingId);
int __fastcall provisional_sub_4c6c0(BuildingType *bt, int x, int y);
int __fastcall Aibuild_CheckAdjacentPlacement(BuildingType *bt, int x, int y);
int __fastcall AIBuild_IsRectangleReserved(int teamId, int x, int y, int width, int height);

extern int g_mapWidth;
extern int g_mapHeight;
extern int g_gameTick;
extern const char retail_source_path_001d82c8[];
extern const char retail_source_path_001d83e0[];
extern const char aibuildBtCondition_001d82c4[] = "bt";
extern const char aibuildCanbuildReportFormat_001d8404[] =
    "[uc:%8d ms:%ld r:%d] AI %d canbuild at %d,%d %s";
}

static inline int canBuildAt(AibuildTeam *team, BuildingType *bt, int x, int y)
{
    if (!bt)
        Game_Assert(3087, retail_source_path_001d82c8, aibuildBtCondition_001d82c4);

    int ok;
    if (bt->flags27c & 0x100)
        ok = Aibuild_CheckAdjacentPlacement(bt, x, y);
    else
        ok = provisional_sub_4c6c0(bt, x, y);

    if (!ok)
        return 0;

    return AIBuild_IsRectangleReserved(team->id, x, y, bt->width, bt->height) == 0;
}

extern "C" int __fastcall provisional_sub_4d5c0(
    AibuildTeam *team, int buildingId, int *outX, int *outY)
{
    unsigned long startTime = timeGetTime();
    int checkedCount = 0;
    int radius = 1;
    BuildingType *bt = Prereq_GetBuildingType(buildingId);
    BuildSearchState *entry = &team->searchState[bt->index];

    if (entry->inProgress)
        radius = entry->radius;
    else
        entry->inProgress = 1;

    int found;
    int sideOk[4];
    for (;;) {
        found = 0;
        sideOk[0] = 1;
        sideOk[1] = 1;
        sideOk[2] = 1;
        sideOk[3] = 1;

        int maxX = team->baseX + radius;
        int minX = team->baseX - radius;
        int maxY = team->baseY + radius;
        int minY = team->baseY - radius;

        int width = bt->width;
        int height = bt->height;

        if (minX + width < 0)
            sideOk[1] = 0;
        if (minY + height < 0)
            sideOk[0] = 0;
        if (maxX - width >= g_mapWidth)
            sideOk[3] = 0;
        if (maxY - height >= g_mapHeight)
            sideOk[2] = 0;

        int sideLen = radius * 2 + 1;
        for (int i = 0; i < sideLen; ++i) {
            if (sideOk[0] && canBuildAt(team, bt, minX + i, minY)) {
                *outX = minX + i;
                *outY = minY;
                found = 1;
                break;
            }
            if (sideOk[2] && canBuildAt(team, bt, maxX - i, maxY)) {
                *outX = maxX - i;
                *outY = maxY;
                found = 1;
                break;
            }
            if (sideOk[1] && canBuildAt(team, bt, minX, minY + i)) {
                *outX = minX;
                *outY = minY + i;
                found = 1;
                break;
            }
            if (sideOk[3] && canBuildAt(team, bt, maxX, maxY - i)) {
                *outX = maxX;
                *outY = maxY - i;
                found = 1;
                break;
            }
        }

        checkedCount += radius * 8;
        ++radius;

        if (found) {
            entry->inProgress = 0;
            g_reportFile = retail_source_path_001d83e0;
            g_reportLine = 3733;
            Game_Report(8, aibuildCanbuildReportFormat_001d8404, g_gameTick,
                        timeGetTime() - startTime, radius, team->id,
                        *outX, *outY, bt->name);
            return 1;
        }

        if ((!sideOk[0] && !sideOk[1] && !sideOk[2] && !sideOk[3]) ||
            (radius >= (g_mapWidth >> 1) && radius >= (g_mapHeight >> 1))) {
            entry->inProgress = 0;
            entry->cooldown = 300;
            return 0;
        }

        if (checkedCount > 100) {
            entry->radius = radius;
            entry->cooldown = ((radius * 8) / 100 + 1) * 9;
            return 0;
        }
    }
}
