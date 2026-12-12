// Native storage for pointer-bearing tables and LP64 layout adaptations.

#include <stddef.h>
#include <stdlib.h>

extern "C" {

struct ReportOption {
    const char *key;
    unsigned int mask;
};

extern const ReportOption g_reportOptionTable[13] = {
    {"EnableErrors",      0x0001u},
    {"EnableWarnings",    0x0002u},
    {"EnableDiagnostics", 0x0004u},
    {"EnableAFI",         0x0008u},
    {"EnableAJP",         0x0010u},
    {"EnableBCA",         0x0020u},
    {"EnableCBC",         0x0040u},
    {"EnableCRA",         0x0080u},
    {"EnableGDM",         0x0100u},
    {"EnableILD",         0x0200u},
    {"EnableMBJ",         0x0800u},
    {"EnableMDV",         0x1000u},
    {"EnableNET",         0x8000u},
};

extern const char *g_reportCategories[16] = {
    "!ERROR",
    "?WARN",
    "+DIAG",
    ".AFI",
    ".AJP",
    ".BCA",
    ".CBC",
    ".CRA",
    ".GDM",
    ".ILD",
    ".JHP",
    ".MBJ",
    "\x02MDV",
    "-MONO",
    "#MEM",
    "$NET",
};

extern int g_mapWidth;
extern int g_mapHeight;
extern void **g_mapElementRows;

static void **g_drMapTileHeads = 0;
static void **g_drMapTileHeadsOwnerRows = 0;
static int g_drMapTileHeadsW = 0;
static int g_drMapTileHeadsH = 0;
static void *g_drMapTileDummySlot = 0;

void **dr_map_tile_head_slot(int x, int y) {
    if (g_mapElementRows != g_drMapTileHeadsOwnerRows ||
        g_mapWidth != g_drMapTileHeadsW ||
        g_mapHeight != g_drMapTileHeadsH) {
        free(g_drMapTileHeads);
        g_drMapTileHeads = 0;
        g_drMapTileHeadsOwnerRows = g_mapElementRows;
        g_drMapTileHeadsW = g_mapWidth;
        g_drMapTileHeadsH = g_mapHeight;
        if (g_mapWidth > 0 && g_mapHeight > 0) {
            g_drMapTileHeads = static_cast<void **>(
                calloc(static_cast<size_t>(g_mapWidth) * static_cast<size_t>(g_mapHeight),
                       sizeof(void *)));
        }
    }
    if (!g_drMapTileHeads || x < 0 || y < 0 || x >= g_drMapTileHeadsW || y >= g_drMapTileHeadsH) {
        g_drMapTileDummySlot = 0;
        return &g_drMapTileDummySlot;
    }
    return &g_drMapTileHeads[y * g_drMapTileHeadsW + x];
}

void *g_drUnitMsgConstruct[200] = { 0 };
void *g_drUnitMsgCharged[200] = { 0 };
alignas(8) unsigned char g_drTeamArtilleryList[9 * 24] = { 0 };

alignas(8) unsigned char provisional_effect_pairs[18 * 8 * 4] = { 0 };
asm(".globl _effects_entries_347b90\n.set _effects_entries_347b90, _provisional_effect_pairs + 0x200\n");

alignas(8) unsigned char g_apEntries[9 * 200 * 48] = { 0 };
asm(
    ".globl _apEntries\n.set _apEntries, _g_apEntries\n"
    ".globl _apEntries_0x08\n.set _apEntries_0x08, _g_apEntries + 16\n"
    ".globl _apEntries_0x10\n.set _apEntries_0x10, _g_apEntries + 28\n"
    ".globl _apEntries_0x18\n.set _apEntries_0x18, _g_apEntries + 40\n"
);

alignas(8) unsigned char g_pathSearchQueues[9 * (1000 * 16 + 24)] = { 0 };

extern const char *g_igiTextLookupKeys[58] = {
    "MLS_IGI_SAVE_OUTDATE",
    "MLS_IGI_SAVE_OVERWRITE",
    "MLS_ORD_NOW",
    "MLS_ORDER_NOT",
    "MLS_DISP_WATERSALE",
    "MLS_DISP_PATHDIR",
    "MLS_DISP_CURRPATH",
    "MLS_DISP_SAVEDPATHS",
    "MLS_DISP_PLAYERS",
    "MLS_DISP_FILES",
    "MLS_DISP_OPTIONS",
    "MLS_DISP_ORDERS",
    "MLS_DISP_BEHAVIOURS",
    "MLS_DISP_UNITS",
    "MLS_DISP_BUILDINGS",
    "MLS_DISP_BASIC",
    "MLS_DISP_ADVANCED",
    "MLS_DISP_SELL",
    "MLS_DISP_POWER",
    "MLS_DISP_REPAIR",
    "MLS_DISP_CREDIT",
    "MLS_DISP_MOVE",
    "MLS_DISP_FIRE",
    "MLS_DISP_STOP",
    "MLS_DISP_NOUP",
    "MLS_DISP_SELUP",
    "MLS_DISP_CONST",
    "MLS_DISP_CHARGE",
    "MLS_DISP_DEMO",
    "MLS_DISP_UPGRADE",
    "MLS_DISP_DISABLE",
    "MLS_DISP_PACK",
    "MLS_DISP_UNPACK",
    "MLS_DISP_PWRDN",
    "MLS_DISP_PWROFF",
    "MLS_DISP_PWRUP",
    "MLS_DISP_N_QUEUED",
    "MLS_DISP_UPGRADE_N",
    "MLS_DISP_PAUSED",
    "MLS_DISP_COMPUTER",
    "MLS_DISP_EMPTY",
    "MLS_DISP_PURSUIT",
    "MLS_DISP_DAMAGE",
    "MLS_DISP_TOLERANCE",
    "MLS_DISP_INDEP",
    "MLS_DISP_NETOUT",
    "MLS_DISP_DROPNODE",
    "MLS_DISP_GOSINGLE",
    "MLS_DISP_ORWAIT",
    "MLS_DISP_NOBRIEF",
    "MLS_EVNT_NEWTRAIL",
    "MLS_EVNT_NOTRAIL",
    "MLS_EVNT_MSUCCESS",
    "MLS_EVNT_MFAILURE",
    "MLS_EVNT_OUTOFSYNC1",
    "MLS_EVNT_OUTOFSYNC2",
    "IGI_EVNT_AREUSURE",
    "IGI_EVNT_DISKFULL",
};

extern const char *g_igiTextEntries[58] = { 0 };

asm(
    ".globl _p_343bf4\n.set _p_343bf4, _g_igiTextEntries + 1*8\n"
    ".globl _g_igiTooltipWaterFormat\n.set _g_igiTooltipWaterFormat, _g_igiTextEntries + 4*8\n"
    ".globl _g_igiBasicTabLabel\n.set _g_igiBasicTabLabel, _g_igiTextEntries + 15*8\n"
    ".globl _g_igiAdvancedTabLabel\n.set _g_igiAdvancedTabLabel, _g_igiTextEntries + 16*8\n"
    ".globl _g_igiMainZoneTooltip0\n.set _g_igiMainZoneTooltip0, _g_igiTextEntries + 17*8\n"
    ".globl _g_igiMainZoneTooltip1\n.set _g_igiMainZoneTooltip1, _g_igiTextEntries + 18*8\n"
    ".globl _g_igiMainZoneTooltip2\n.set _g_igiMainZoneTooltip2, _g_igiTextEntries + 19*8\n"
    ".globl _g_igiMainZoneTooltip3\n.set _g_igiMainZoneTooltip3, _g_igiTextEntries + 20*8\n"
    ".globl _g_igiMainZoneTooltip4\n.set _g_igiMainZoneTooltip4, _g_igiTextEntries + 21*8\n"
    ".globl _g_igiMainZoneTooltip5\n.set _g_igiMainZoneTooltip5, _g_igiTextEntries + 22*8\n"
    ".globl _g_igiMainZoneTooltip6\n.set _g_igiMainZoneTooltip6, _g_igiTextEntries + 23*8\n"
    ".globl _g_igiTooltipNoUpgrade\n.set _g_igiTooltipNoUpgrade, _g_igiTextEntries + 24*8\n"
    ".globl _g_igiTooltipUpgradeButton\n.set _g_igiTooltipUpgradeButton, _g_igiTextEntries + 25*8\n"
    ".globl _g_igiBuildStatusDeploying\n.set _g_igiBuildStatusDeploying, _g_igiTextEntries + 26*8\n"
    ".globl _g_igiBuildStatusConstructing\n.set _g_igiBuildStatusConstructing, _g_igiTextEntries + 27*8\n"
    ".globl _g_igiBuildStatusUpgrading\n.set _g_igiBuildStatusUpgrading, _g_igiTextEntries + 28*8\n"
    ".globl _g_igiBuildStatusRepairing\n.set _g_igiBuildStatusRepairing, _g_igiTextEntries + 29*8\n"
    ".globl _g_igiBuildStatusNoPower\n.set _g_igiBuildStatusNoPower, _g_igiTextEntries + 30*8\n"
    ".globl _g_igiBuildStatusSelling\n.set _g_igiBuildStatusSelling, _g_igiTextEntries + 31*8\n"
    ".globl _g_igiBuildStatusCharging\n.set _g_igiBuildStatusCharging, _g_igiTextEntries + 32*8\n"
    ".globl _g_igiBuildStatusInfiltrated\n.set _g_igiBuildStatusInfiltrated, _g_igiTextEntries + 33*8\n"
    ".globl _g_igiBuildStatusDisabled\n.set _g_igiBuildStatusDisabled, _g_igiTextEntries + 34*8\n"
    ".globl _g_igiBuildStatusMorphing\n.set _g_igiBuildStatusMorphing, _g_igiTextEntries + 35*8\n"
    ".globl _g_igiBuildTrackedCountFmt\n.set _g_igiBuildTrackedCountFmt, _g_igiTextEntries + 36*8\n"
    ".globl _g_igiBuildUpgradeCostFmt\n.set _g_igiBuildUpgradeCostFmt, _g_igiTextEntries + 37*8\n"
    ".globl _g_igiStatusBannerText\n.set _g_igiStatusBannerText, _g_igiTextEntries + 38*8\n"
    ".globl _g_igiMultiLineTitle\n.set _g_igiMultiLineTitle, _g_igiTextEntries + 45*8\n"
    ".globl _g_igiTwoLineBody\n.set _g_igiTwoLineBody, _g_igiTextEntries + 46*8\n"
    ".globl _g_igiThreeLineBody1\n.set _g_igiThreeLineBody1, _g_igiTextEntries + 47*8\n"
    ".globl _g_igiThreeLineBody2\n.set _g_igiThreeLineBody2, _g_igiTextEntries + 48*8\n"
    ".globl _g_igiNoBriefingText\n.set _g_igiNoBriefingText, _g_igiTextEntries + 49*8\n"
    ".globl _g_igiGlobalTrailNameFormat\n.set _g_igiGlobalTrailNameFormat, _g_igiTextEntries + 50*8\n"
    ".globl _g_igiDefaultTrailName\n.set _g_igiDefaultTrailName, _g_igiTextEntries + 51*8\n"
    ".globl _g_igiOutcomeVictoryText\n.set _g_igiOutcomeVictoryText, _g_igiTextEntries + 52*8\n"
    ".globl _g_igiOutcomeDefeatText\n.set _g_igiOutcomeDefeatText, _g_igiTextEntries + 53*8\n"
    ".globl _g_igiEndDialogPrimaryText\n.set _g_igiEndDialogPrimaryText, _g_igiTextEntries + 54*8\n"
    ".globl _g_igiEndDialogSecondaryText\n.set _g_igiEndDialogSecondaryText, _g_igiTextEntries + 55*8\n"
    ".globl _g_igiPromptSubtitle\n.set _g_igiPromptSubtitle, _g_igiTextEntries + 56*8\n"
    ".globl _p_343cd4\n.set _p_343cd4, _g_igiTextEntries + 57*8\n"
);

struct DrBitmapInput {
    const char *name;
    unsigned short width;
    unsigned short height;
    unsigned int flags;
};

extern const DrBitmapInput provisional_bitmapInputs[29] = {
    {"sbtns.bmp", 1308, 22, 0x1u},
    {"topbtns.bmp", 882, 32, 0x2u},
    {"topbits.bmp", 154, 32, 0x3u},
    {"mfdbtns.bmp", 576, 64, 0x4u},
    {"minimap.bmp", 140, 138, 0x5u},
    {"resobars.bmp", 104, 104, 0x6u},
    {"teampic.bmp", 208, 34, 0x7u},
    {"mfdbac1.bmp", 192, 278, 0x8u},
    {"pt.bmp", 171, 13, 0x9u},
    {"textbrdr.bmp", 24, 240, 0xau},
    {"basadv.bmp", 384, 32, 0xbu},
    {"mmleft.bmp", 10, 16, 0xcu},
    {"mmrigh.bmp", 10, 16, 0xdu},
    {"mmup.bmp", 15, 10, 0xeu},
    {"mmdown.bmp", 15, 10, 0xfu},
    {"bubldbit.bmp", 192, 28, 0x10u},
    {"buisobox.bmp", 192, 50, 0x11u},
    {"buscrlup.bmp", 66, 22, 0x12u},
    {"buscrldn.bmp", 66, 22, 0x13u},
    {"copyrnm1.bmp", 285, 18, 0x14u},
    {"copyrnm2.bmp", 285, 18, 0x15u},
    {"comsgbox.bmp", 44, 18, 0x16u},
    {"coalianc.bmp", 198, 18, 0x17u},
    {"cogivbox.bmp", 90, 95, 0x18u},
    {"cosidbit.bmp", 23, 217, 0x19u},
    {"orlmh.bmp", 270, 22, 0x1au},
    {"trailmde.bmp", 213, 22, 0x1bu},
    {"meslide.bmp", 309, 15, 0x1cu},
    {"meicon.bmp", 50, 90, 0x0u},
};

extern unsigned char g_paletteShadeBytes[];
extern unsigned char *g_paletteShadeTable = g_paletteShadeBytes;

alignas(8) unsigned char zones[98 * 136] = { 0 };

asm(
    ".globl _proposed_zones\n.set _proposed_zones, _zones + 8\n"
    ".globl _records\n.set _records, _zones + 48\n"
    ".globl _g_igiChatTargetListBox\n.set _g_igiChatTargetListBox, _zones + 4*136 + 48\n"
    ".globl _g_igiConfirmPopupZoneType\n.set _g_igiConfirmPopupZoneType, _zones + 17*136 + 8\n"
    ".globl _g_igiConfirmPopupZonePending\n.set _g_igiConfirmPopupZonePending, _zones + 17*136 + 48\n"
    ".globl _g_igiPowerGaugeX\n.set _g_igiPowerGaugeX, _zones + 39*136 + 12\n"
    ".globl _g_igiPowerGaugeY\n.set _g_igiPowerGaugeY, _zones + 39*136 + 14\n"
    ".globl _g_igiSpeedSlider\n.set _g_igiSpeedSlider, _zones + 82*136 + 52\n"
    ".globl _g_igiSpecialFormZoneType\n.set _g_igiSpecialFormZoneType, _zones + 94*136 + 8\n"
    ".globl _g_igiSpecialFormZoneEnabled\n.set _g_igiSpecialFormZoneEnabled, _zones + 94*136 + 88\n"
    ".globl _g_igiSpecialWaterZoneType\n.set _g_igiSpecialWaterZoneType, _zones + 95*136 + 8\n"
    ".globl _g_igiSpecialWaterZoneEnabled\n.set _g_igiSpecialWaterZoneEnabled, _zones + 95*136 + 88\n"
    ".globl _g_igiSpecialPackZoneType\n.set _g_igiSpecialPackZoneType, _zones + 96*136 + 8\n"
    ".globl _g_igiSpecialPackZoneEnabled\n.set _g_igiSpecialPackZoneEnabled, _zones + 96*136 + 88\n"
    ".globl _g_igiSpecialExitZoneType\n.set _g_igiSpecialExitZoneType, _zones + 97*136 + 8\n"
    ".globl _g_igiSpecialExitZoneEnabled\n.set _g_igiSpecialExitZoneEnabled, _zones + 97*136 + 88\n"
);

alignas(8) unsigned char g_igiInterfaceBitmaps[29 * 24] = { 0 };

asm(
    ".globl _g_igiSkinBitmaps\n.set _g_igiSkinBitmaps, _g_igiInterfaceBitmaps\n"
    ".globl _proposed_skin\n.set _proposed_skin, _g_igiInterfaceBitmaps\n"
    ".globl _provisional_bitmaps\n.set _provisional_bitmaps, _g_igiInterfaceBitmaps\n"
    ".globl _g_igiEdgeBackdrop\n.set _g_igiEdgeBackdrop, _g_igiInterfaceBitmaps + 2*24\n"
    ".globl _g_igiSideBackdrop\n.set _g_igiSideBackdrop, _g_igiInterfaceBitmaps + 4*24\n"
    ".globl _g_igiPowerGaugeBitmap\n.set _g_igiPowerGaugeBitmap, _g_igiInterfaceBitmaps + 5*24\n"
    ".globl _g_igidispPanelBackgroundBitmap\n.set _g_igidispPanelBackgroundBitmap, _g_igiInterfaceBitmaps + 7*24\n"
    ".globl _g_igidispPanelBorderBitmap\n.set _g_igidispPanelBorderBitmap, _g_igiInterfaceBitmaps + 9*24\n"
    ".globl _g_igiBasicAdvancedTabBitmap\n.set _g_igiBasicAdvancedTabBitmap, _g_igiInterfaceBitmaps + 10*24\n"
    ".globl _g_igiButtonFrameBitmap\n.set _g_igiButtonFrameBitmap, _g_igiInterfaceBitmaps + 16*24\n"
);

// Single-byte font slots (21 entries * 808 bytes on LP64: void* handle + 0x31c data + 4 pad).
alignas(8) unsigned char g_fontSlots[21 * 808] = { 0 };

// Unit part types array (LP64 UnitPartType = 128 bytes; parts_slots is at +16 = sprite field).
alignas(8) unsigned char provisional_parts[1000 * 128] = { 0 };
asm(
    ".globl _parts_slots\n.set _parts_slots, _provisional_parts + 16\n"
);

// 24x24 scratch tile bitmap used by MapView_RenderTile (LP64 GraphBitmap).
static unsigned char g_mapViewTileScratchPixels[24 * 24] = { 0 };
struct Lp64GraphBitmap {
    unsigned char *pixels;
    int externalPixels;
    int width;
    int height;
};
Lp64GraphBitmap g_mapViewTileBitmap = { g_mapViewTileScratchPixels, 1, 24, 24 };


// Retail RVA 0x1ed740: 154 SaveTypeDescriptor entries with LP64 64-bit name pointers.
struct Lp64SaveTypeDescriptor {
    const char *name;
    unsigned size;
    unsigned counts[2];
};
Lp64SaveTypeDescriptor g_saveTypeDescriptors[0x9a] = {
    { "NONE", 0x0u, { 0u, 0u } }, // 0x00
    { "VOID", 0x0u, { 0u, 0u } }, // 0x01
    { "NULL", 0x0u, { 0u, 0u } }, // 0x02
    { "ULONG", 0x4u, { 0u, 0u } }, // 0x03
    { "ANIMITERATOR", 0x20u, { 0u, 0u } }, // 0x04
    { "ANIMTYPE", 0x5cu, { 0u, 0u } }, // 0x05
    { "BITMAP", 0x18u, { 0u, 0u } }, // 0x06
    { "BUILDID", 0x8u, { 0u, 0u } }, // 0x07
    { "BUILDING", 0x290u, { 0u, 0u } }, // 0x08
    { "BUILDINGPACKAGE", 0x8u, { 0u, 0u } }, // 0x09
    { "BUILDINGTYPE", 0x2ccu, { 0u, 0u } }, // 0x0a
    { "DISPLAYELEMENT", 0x24u, { 0u, 0u } }, // 0x0b
    { "EXPL", 0x44u, { 0u, 0u } }, // 0x0c
    { "EXPLID", 0x8u, { 0u, 0u } }, // 0x0d
    { "EXPLTYPE", 0x4cu, { 0u, 0u } }, // 0x0e
    { "HEALTHEXPL", 0x10u, { 0u, 0u } }, // 0x0f
    { "MAPGRID", 0x75cu, { 0u, 0u } }, // 0x10
    { "MINIBUILDING", 0x2cu, { 0u, 0u } }, // 0x11
    { "OVERLAY", 0x94u, { 0u, 0u } }, // 0x12
    { "OVERLAYTYPE", 0x180u, { 0u, 0u } }, // 0x13
    { "PART", 0xc0u, { 0u, 0u } }, // 0x14
    { "PARTDISPLAYINFO", 0x10u, { 0u, 0u } }, // 0x15
    { "PARTSTATEINFO", 0x24u, { 0u, 0u } }, // 0x16
    { "PARTTYPE", 0x64u, { 0u, 0u } }, // 0x17
    { "PQELEMENT", 0x4u, { 0u, 0u } }, // 0x18
    { "PRIQUEUE", 0xcu, { 0u, 0u } }, // 0x19
    { "PROJECTILE", 0x98u, { 0u, 0u } }, // 0x1a
    { "PROJECTILEID", 0x8u, { 0u, 0u } }, // 0x1b
    { "SOUND_EFFECT", 0x10u, { 0u, 0u } }, // 0x1c
    { "STANDINGORDERINFO", 0x38u, { 0u, 0u } }, // 0x1d
    { "TARGET", 0x14u, { 0u, 0u } }, // 0x1e
    { "TRAIL", 0x8u, { 0u, 0u } }, // 0x1f
    { "UNIT", 0x2e8u, { 0u, 0u } }, // 0x20
    { "UNITID", 0x8u, { 0u, 0u } }, // 0x21
    { "UNITLIST", 0xcu, { 0u, 0u } }, // 0x22
    { "UNITLISTELEM", 0xcu, { 0u, 0u } }, // 0x23
    { "UNITTYPE", 0xfc8u, { 0u, 0u } }, // 0x24
    { "UNITTYPE_ABILITIES", 0x2acu, { 0u, 0u } }, // 0x25
    { "WAYPOINT", 0x18u, { 0u, 0u } }, // 0x26
    { "WEAPONTYPE", 0x104u, { 0u, 0u } }, // 0x27
    { "TEAM_DATA", 0x274u, { 0u, 0u } }, // 0x28
    { "squad", 0x4cu, { 0u, 0u } }, // 0x29
    { "PIXELARRAY", 0x3u, { 0u, 0u } }, // 0x2a
    { "PATHNODE", 0x28u, { 0u, 0u } }, // 0x2b
    { "EFFECTTYPE", 0x168u, { 0u, 0u } }, // 0x2c
    { "SPRITE", 0x150u, { 0u, 0u } }, // 0x2d
    { "BYTEMAP", 0x604u, { 0u, 0u } }, // 0x2e
    { "MAP_ELEMENT", 0xeu, { 0u, 0u } }, // 0x2f
    { "ANIMFRAME", 0x10u, { 0u, 0u } }, // 0x30
    { "EXPLANIMTYPE", 0x18u, { 0u, 0u } }, // 0x31
    { "EXPLANIM", 0x30u, { 0u, 0u } }, // 0x32
    { "PATHSRCH", 0x11a9cu, { 0u, 0u } }, // 0x33
    { "SHELLINFO", 0x3b8u, { 0u, 0u } }, // 0x34
    { "BUILDING_QUEUE", 0x54u, { 0u, 0u } }, // 0x35
    { "APUNITINFO", 0x1cu, { 0u, 0u } }, // 0x36
    { "APGLLHEADER", 0x14u, { 0u, 0u } }, // 0x37
    { "APGLLNODE", 0xcu, { 0u, 0u } }, // 0x38
    { "QUEUENODE", 0xcu, { 0u, 0u } }, // 0x39
    { "QUEUE_ITEM", 0xcu, { 0u, 0u } }, // 0x3a
    { "VORTEXGLLHEADER", 0x14u, { 0u, 0u } }, // 0x3b
    { "VORTEXGLLNODE", 0xcu, { 0u, 0u } }, // 0x3c
    { "VORTEX", 0x20u, { 0u, 0u } }, // 0x3d
    { "SWave", 0x38u, { 0u, 0u } }, // 0x3e
    { "SWaveNode", 0xcu, { 0u, 0u } }, // 0x3f
    { "CONDTREE", 0x14u, { 0u, 0u } }, // 0x40
    { "CONDSTATEGLLHEADER", 0x14u, { 0u, 0u } }, // 0x41
    { "CONDSTATEGLLNODE", 0xcu, { 0u, 0u } }, // 0x42
    { "CONDSTATE", 0x50u, { 0u, 0u } }, // 0x43
    { "CONDITIONGLLHEADER", 0x14u, { 0u, 0u } }, // 0x44
    { "CONDITIONGLLNODE", 0xcu, { 0u, 0u } }, // 0x45
    { "CONDITION", 0x50u, { 0u, 0u } }, // 0x46
    { "REGIONADJUSTGLLHEADER", 0x14u, { 0u, 0u } }, // 0x47
    { "REGIONADJUSTGLLNODE", 0xcu, { 0u, 0u } }, // 0x48
    { "REGIONADJUST", 0x14u, { 0u, 0u } }, // 0x49
    { "TRIGSFGLLHEADER", 0x14u, { 0u, 0u } }, // 0x4a
    { "TRIGSFGLLNODE", 0xcu, { 0u, 0u } }, // 0x4b
    { "TRIGSF", 0x8u, { 0u, 0u } }, // 0x4c
    { "GIVESFGLLHEADER", 0x14u, { 0u, 0u } }, // 0x4d
    { "GIVESFGLLNODE", 0xcu, { 0u, 0u } }, // 0x4e
    { "GIVESF", 0x8u, { 0u, 0u } }, // 0x4f
    { "GIVEBONUSCREDITSGLLHEADER", 0x14u, { 0u, 0u } }, // 0x50
    { "GIVEBONUSCREDITSGLLNODE", 0xcu, { 0u, 0u } }, // 0x51
    { "GIVEBONUSCREDITS", 0x8u, { 0u, 0u } }, // 0x52
    { "GAMEMSG_DATAGLLHEADER", 0x14u, { 0u, 0u } }, // 0x53
    { "GAMEMSG_DATAGLLNODE", 0xcu, { 0u, 0u } }, // 0x54
    { "GAMEMSG_DATA", 0x40u, { 0u, 0u } }, // 0x55
    { "AIP_struct", 0x1360u, { 0u, 0u } }, // 0x56
    { "ALLIANCESET", 0x20u, { 0u, 0u } }, // 0x57
    { "CRITERIA", 0x1cu, { 0u, 0u } }, // 0x58
    { "REGIONID", 0x8u, { 0u, 0u } }, // 0x59
    { "REGION", 0x3cu, { 0u, 0u } }, // 0x5a
    { "CRITNODE_BOOLEAN", 0x4u, { 0u, 0u } }, // 0x5b
    { "CRITNODE_UNARY", 0xcu, { 0u, 0u } }, // 0x5c
    { "CRITNODE_USEREGION", 0x18u, { 0u, 0u } }, // 0x5d
    { "CRITNODE_BUILDITEM", 0x18u, { 0u, 0u } }, // 0x5e
    { "CRITNODE_DESTROYITEM", 0x18u, { 0u, 0u } }, // 0x5f
    { "CRITNODE_COLLECTRESOURCE", 0x8u, { 0u, 0u } }, // 0x60
    { "CRITNODE_TIMER", 0x8u, { 0u, 0u } }, // 0x61
    { "CRITNODE_STEALPLAN", 0x8u, { 0u, 0u } }, // 0x62
    { "CRITNODE_HAVECREDITS", 0x8u, { 0u, 0u } }, // 0x63
    { "CRITNODE_KILLENEMY", 0x8u, { 0u, 0u } }, // 0x64
    { "CNBOOLGLLHEADER", 0x14u, { 0u, 0u } }, // 0x65
    { "CNBOOLGLLNODE", 0xcu, { 0u, 0u } }, // 0x66
    { "CNDESTITEMGLLHEADER", 0x14u, { 0u, 0u } }, // 0x67
    { "CNDESTITEMGLLNODE", 0xcu, { 0u, 0u } }, // 0x68
    { "RELEASESFGLLHEADER", 0x14u, { 0u, 0u } }, // 0x69
    { "RELEASESFGLLNODE", 0xcu, { 0u, 0u } }, // 0x6a
    { "IDLISTGLLHEADER", 0x14u, { 0u, 0u } }, // 0x6b
    { "IDLISTGLLNODE", 0xcu, { 0u, 0u } }, // 0x6c
    { "CONDTREEPTR", 0x4u, { 0u, 0u } }, // 0x6d
    { "UNITCLLNODE", 0xcu, { 0u, 0u } }, // 0x6e
    { "UNITCLLHEADER", 0x14u, { 0u, 0u } }, // 0x6f
    { "DATACLLNODE", 0xcu, { 0u, 0u } }, // 0x70
    { "DATACLLHEADER", 0x14u, { 0u, 0u } }, // 0x71
    { "TEAM_MAPGRIDSORTLISTHEADER", 0xcu, { 0u, 0u } }, // 0x72
    { "TEAM_MAPGRIDSORTLISTELEMENT", 0x10u, { 0u, 0u } }, // 0x73
    { "SQUAD_MATCHINGSORTLISTHEADER", 0xcu, { 0u, 0u } }, // 0x74
    { "SQUAD_MATCHINGSORTLISTELEMENT", 0x10u, { 0u, 0u } }, // 0x75
    { "TEAM_MAPGRID", 0x74u, { 0u, 0u } }, // 0x76
    { "VALIDGOALSCLLNODE", 0xcu, { 0u, 0u } }, // 0x77
    { "VALIDGOALSCLLHEADER", 0x14u, { 0u, 0u } }, // 0x78
    { "GOODMATCHESCLLNODE", 0xcu, { 0u, 0u } }, // 0x79
    { "GOODMATCHESCLLHEADER", 0x14u, { 0u, 0u } }, // 0x7a
    { "SQUADCLLNODE", 0xcu, { 0u, 0u } }, // 0x7b
    { "SQUADCLLHEADER", 0x14u, { 0u, 0u } }, // 0x7c
    { "CP_PRIORITY_LEVEL", 0x10u, { 0u, 0u } }, // 0x7d
    { "CP_ACCOUNT", 0x8u, { 0u, 0u } }, // 0x7e
    { "CONSTRUCTION_PROGRAM", 0x80u, { 0u, 0u } }, // 0x7f
    { "AIPCLLHEADER", 0x14u, { 0u, 0u } }, // 0x80
    { "AIPCLLNODE", 0xcu, { 0u, 0u } }, // 0x81
    { "SPECIAL_FORCESGROUPSCLLHEADER", 0x14u, { 0u, 0u } }, // 0x82
    { "SPECIAL_FORCESGROUPSCLLNODE", 0xcu, { 0u, 0u } }, // 0x83
    { "SPECIAL_FORCES_BODY", 0x2cu, { 0u, 0u } }, // 0x84
    { "FSM_ENTRY", 0x10u, { 0u, 0u } }, // 0x85
    { "squad_matching", 0x24u, { 0u, 0u } }, // 0x86
    { "CP_NODE", 0xcu, { 0u, 0u } }, // 0x87
    { "SPECIAL_FORCES", 0x4u, { 0u, 0u } }, // 0x88
    { "team", 0x1028u, { 0u, 0u } }, // 0x89
    { "strategy_map_ptr", 0x4u, { 0u, 0u } }, // 0x8a
    { "strategy_map", 0x38u, { 0u, 0u } }, // 0x8b
    { "RESOURCE_DATACLLHEADER", 0x14u, { 0u, 0u } }, // 0x8c
    { "RESOURCE_DATACLLNODE", 0xcu, { 0u, 0u } }, // 0x8d
    { "RESOURCE_DATA", 0x78u, { 0u, 0u } }, // 0x8e
    { "TARGETS", 0xa0u, { 0u, 0u } }, // 0x8f
    { "AIBUILD", 0xf30u, { 0u, 0u } }, // 0x90
    { "char", 0x1u, { 0u, 0u } }, // 0x91
    { "REGIONGLLHEADER", 0x14u, { 0u, 0u } }, // 0x92
    { "REGIONGLLNODE", 0xcu, { 0u, 0u } }, // 0x93
    { "HAVESFGLLHEADER", 0x14u, { 0u, 0u } }, // 0x94
    { "HAVESFGLLNODE", 0xcu, { 0u, 0u } }, // 0x95
    { "HAVESF", 0x4cu, { 0u, 0u } }, // 0x96
    { "SETFLAGGLLHEADER", 0x14u, { 0u, 0u } }, // 0x97
    { "SETFLAGGLLNODE", 0xcu, { 0u, 0u } }, // 0x98
    { "SETFLAG", 0x8u, { 0u, 0u } }, // 0x99
};

}  // extern "C"
