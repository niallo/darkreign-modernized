#include "battle_camera.h"
// GOG 2.1.0.46 DKREIGN.EXE. Names describe observed operations; original
// function names and the complete parser entry declaration remain unknown.
#include "genllist_types.h"
#include "igizone.h"
#include "key_event.h"
#include "game_report.h"
#include "retail_strings.h"
#include "debug_allocation_layout.h"
#include <string.h>

struct KeyInputDevice;
struct KeyInputDeviceMethods {
    void *methodsThroughSetProperty[7];
    long (__stdcall *acquire)(KeyInputDevice *);
    long (__stdcall *unacquire)(KeyInputDevice *);
    long (__stdcall *getDeviceState)(KeyInputDevice *, unsigned long, void *);
};
struct KeyInputDevice { const KeyInputDeviceMethods *methods; };

// Only fields read by RVA 0x22420 are identified. This is not ParseItRecord
// (the latter has a 16-byte layout); next is independently observed at +0x24.
struct ParseItNamedValue {
    unsigned unknownTag;
    const char *name;
    unsigned unknownValueKind;
    unsigned char value;
    unsigned char unknownMetadata[23];
    ParseItNamedValue *next;
};
struct ParseItValueList { unsigned unknownTag; ParseItNamedValue *head; };
typedef void (__fastcall *AllocationRowCallback)(const char *, const AllocationTotals *);
extern "C" {
extern GenList *g_buildEffectList;
void __fastcall provisional_sub_6ac30(GenList *);
void *__fastcall provisional_sub_6a7a0(GenList *);
void __fastcall Game_FreeSlot(void *);
KeyInputDevice *g_keyInputDevice = {};
extern unsigned char g_keyRawState[256];
extern KeyEvent g_keyHeldEvent;
extern signed char g_debugAllocationLevel;
extern AllocationTreeNode *g_debugAllocationTree;
extern const char g_debugTotalAllocHeaderFile[], g_debugTotalAllocRuleFile[];
extern char g_debugTotalAllocHeader[], g_debugTotalAllocFmt[], g_debugTotalAllocRule[];
void __fastcall Debug_WalkAllocationTree(const AllocationTreeNode *, AllocationRowCallback);
void __fastcall Debug_ReportAllocationTotals(const char *, const AllocationTotals *);
extern int g_mapViewX, g_mapViewY, g_mapWidth, g_mapHeight;
void __fastcall IgiDisp_DrawSelectionMarker(int, int, int, int, int);

// RVA 0x166f0, formerly provisional_sub_166f0. FreeSlot first frees the
// pointer in the record's first slot, then frees and clears the local record.
void __fastcall Effects_ClearBuildEffects()
{
    if (g_buildEffectList) {
        provisional_sub_6ac30(g_buildEffectList);
        while (g_buildEffectList->count) {
            void *effect = provisional_sub_6a7a0(g_buildEffectList);
            Game_FreeSlot(effect);
            Game_FreeSlot(&effect);
        }
    }
}

// RVA 0x22420, formerly provisional_sub_22420. Return width is AL;
// status is a full dword, and exactly one stack argument is popped.
unsigned char __fastcall ParseIt_FindNamedByte(ParseItValueList *list,
    const char *name, int *status)
{
    ParseItNamedValue *entry = list->head;
    while (entry && strcmp(name, entry->name) != 0)
        entry = entry->next;
    if (!entry) { *status = -1; return 255; }
    *status = 0;
    return entry->value;
}

// RVA 0x251e0, formerly provisional_sub_251e0. DirectInput slots 9 and 7
// use stdcall. Only DIERR_INPUTLOST (0x8007001e) triggers reacquisition.
int __fastcall Key_ReadRawState()
{
    if (!g_keyInputDevice) return 0;
    long result = g_keyInputDevice->methods->getDeviceState(
        g_keyInputDevice, 256, g_keyRawState);
    if (!result) return 1;
    if (result == (long)0x8007001e && g_keyInputDevice) {
        g_keyInputDevice->methods->acquire(g_keyInputDevice);
        memset(g_keyRawState, 0, sizeof(g_keyRawState));
        g_keyHeldEvent.scanCode = 0;
    }
    return 0;
}

// RVA 0x27110, formerly provisional_sub_27110, Debug.c lines 1148-1149.
void __fastcall Debug_DumpAllocationTotals()
{
    if (g_debugAllocationLevel >= 2) {
        g_reportFile = DR_STR(g_debugTotalAllocHeaderFile, "D:\\Dev\\Projects\\DarkReign\\Debug.c");
        g_reportLine = 1148;
        Game_Report(4, DR_STR(g_debugTotalAllocFmt, "%s"),
            DR_STR(g_debugTotalAllocHeader, "      Module SAlocs  SSize  TAlocs   TSize"));
        g_reportFile = DR_STR(g_debugTotalAllocRuleFile, "D:\\Dev\\Projects\\DarkReign\\Debug.c");
        g_reportLine = 1149;
        Game_Report(4, DR_STR(g_debugTotalAllocRule, "------------------------------------------"));
        const AllocationTreeNode *node = g_debugAllocationTree;
        while (node) {
            Debug_WalkAllocationTree(node->left, Debug_ReportAllocationTotals);
            Debug_ReportAllocationTotals(node->name, node->totals);
            node = node->right;
        }
    }
}

// RVA 0x28b20, formerly provisional_sub_28b20. Pixel additions wrap to
// unsigned 16 bits before signed dimension comparison; there is no lower clamp.
// Division uses unsigned 16-bit coordinates and truncates toward zero.
void __fastcall MapView_ScreenToTile(unsigned short screenX, int screenY,
    unsigned short *tileX, unsigned short *tileY)
{
    unsigned short x = (unsigned short)(g_mapViewX + BattleNativeX(screenX));
    if ((int)x >= g_mapWidth * 24) x = (unsigned short)(g_mapWidth * 24 - 1);
    *tileX = x / 24;
    unsigned short y = (unsigned short)(g_mapViewY + BattleNativeY(screenY) - 32);
    if ((int)y >= g_mapHeight * 24) y = (unsigned short)(g_mapHeight * 24 - 1);
    *tileY = y / 24;
}

// RVA 0x2c590, formerly provisional_sub_2c590. Shared _zones owner at
// RVA 0x343dac accounts for all five interior operand targets without aliases.
void __fastcall IgiZone_DrawDirtySelection(int zoneId)
{
    if (zones[zoneId].flag16) {
        IgiDisp_DrawSelectionMarker(zones[zoneId].lx, zones[zoneId].ly,
            zones[zoneId].rx - zones[zoneId].lx + 1,
            zones[zoneId].ry - zones[zoneId].ly + 1, 0);
        zones[zoneId].flag16 = 0;
    }
}
}
