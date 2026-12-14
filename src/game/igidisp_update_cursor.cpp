#include "battle_camera.h"
#include "retail_strings.h"

extern "C" {
extern int g_igiActiveZone;
extern int g_igiMouseButtonMask;
extern int g_igiMapDragMode;
extern unsigned char g_igiDragActive;
extern void* g_igiSelectedUnit;
extern int g_igiActionMode;
extern short g_igiMouseTileX;
extern short g_igiMouseTileY;
extern void* provisional_mouse_unit_346f70;
extern void* provisional_mouse_building_346f74;
extern void *g_igiMode3HoverTarget;
extern int g_igiMouseX;
extern int g_igiMouseY;
extern int g_mapViewX;
extern int g_mapViewY;
extern int g_mapWidth;
extern int g_mapHeight;
extern const char* g_reportFile;
extern int g_reportLine;
extern char retail_source_path_001d13d4[];
extern char g_igidispUnknownActionModeFmt[];

int __fastcall Key_GetModifiers(void);
int __fastcall IgiEvent_ResolveAction(
    void* mouseUnit,
    void* mouseBuilding,
    int hoverTarget,
    short tileX,
    short tileY,
    int modifiers);
void __cdecl Game_Report(int level, const char* fmt, ...);
int __fastcall Mouse_IsCursorVisible(void);
void __fastcall provisional_sub_67270(int cursorType);
void __fastcall provisional_sub_672d0(void);
}

/*
 * Retail RVA 0x313d0 (861 bytes), D:\Dev\Projects\DarkReign\Igidisp.c
 * Queue symbol: provisional_sub_313d0
 */
extern "C" void __fastcall Igidisp_UpdateCursor(void)
{
    int cursor = 0;

    switch (g_igiActiveZone) {
    case 0x24:
        if ((g_igiMouseButtonMask & 3) != 0 ||
            (g_igiMapDragMode == 4 && g_igiDragActive != 0) ||
            (g_igiSelectedUnit == 0 && g_igiActionMode == 0)) {
            cursor = 0;
        } else if (g_igiActionMode == 6) {
            cursor = 0x22;
        } else if (g_igiActionMode == 7) {
            cursor = 0x23;
        } else if (g_igiSelectedUnit != 0) {
            if (g_igiActionMode == 3 || g_igiActionMode == 4) {
                cursor = 4;
            } else {
                cursor = 1;
            }
        } else {
            cursor = 0;
        }
        break;
    case 0x25: {
        int modifiers = Key_GetModifiers();
        int actionMode = IgiEvent_ResolveAction(
            provisional_mouse_unit_346f70,
            provisional_mouse_building_346f74,
            g_igiMode3HoverTarget != nullptr,
            g_igiMouseTileX,
            g_igiMouseTileY,
            modifiers);

        switch (actionMode) {
        case 0:
            cursor = 0;
            break;
        case 1:
            cursor = 1;
            break;
        case 2:
            cursor = 2;
            break;
        case 3:
            cursor = 3;
            break;
        case 4:
            cursor = 4;
            break;
        case 5:
            cursor = 5;
            break;
        case 6:
            cursor = 6;
            break;
        case 7:
            cursor = 7;
            break;
        case 8:
            cursor = 8;
            break;
        case 9:
            cursor = 9;
            break;
        case 10:
            cursor = 10;
            break;
        case 11:
            cursor = 11;
            break;
        case 12:
            cursor = 0x38;
            break;
        case 13:
            cursor = 0x39;
            break;
        case 14:
            cursor = 12;
            break;
        case 15:
            cursor = 13;
            break;
        case 16:
            cursor = 14;
            break;
        case 17:
            cursor = 15;
            break;
        case 18:
            cursor = 16;
            break;
        case 19:
            cursor = 17;
            break;
        case 20:
            cursor = 18;
            break;
        case 21:
            cursor = 19;
            break;
        case 22:
            cursor = 20;
            break;
        case 23:
            cursor = 21;
            break;
        case 24:
            cursor = 22;
            break;
        case 25:
            cursor = 23;
            break;
        case 26:
            cursor = 24;
            break;
        case 27:
            cursor = 25;
            break;
        case 28:
            cursor = 26;
            break;
        case 29:
            cursor = 27;
            break;
        case 30:
            cursor = 28;
            break;
        case 31:
            cursor = 29;
            break;
        case 32:
            cursor = 30;
            break;
        case 33:
            cursor = 31;
            break;
        case 34:
            cursor = 31;
            break;
        case 35:
            cursor = 31;
            break;
        case 36:
            cursor = 32;
            break;
        case 37:
            cursor = 33;
            break;
        case 38:
            cursor = 1;
            break;
        case 39:
            cursor = 1;
            break;
        case 40:
            cursor = 0;
            break;
        case 41:
            cursor = 0x22;
            break;
        case 42:
            cursor = 0x23;
            break;
        case 43:
            cursor = 0x24;
            break;
        case 44:
            cursor = 0x25;
            break;
        case 45:
            cursor = 0x22;
            break;
        default:
            g_reportFile = DR_STR(retail_source_path_001d13d4, "D:\\Dev\\Projects\\DarkReign\\Igidisp.c");
            g_reportLine = 5478;
            Game_Report(2, DR_STR(g_igidispUnknownActionModeFmt, "Unknown action mode [%d]"), actionMode);
            break;
        }
        break;
    }
    }

    if (Mouse_IsCursorVisible() != 0) {
        if (g_igiMouseX <= 0) {
            cursor = (g_mapViewX > 0) ? 0x29 : 0x31;
        } else if (g_igiMouseX >= 639 && g_igiActiveZone != 0x25) {
            cursor = (g_mapViewX + BattleSpanX() < g_mapWidth * 24) ? 0x2a : 0x32;
        }

        if (g_igiMouseY <= 0) {
            if (g_mapViewY <= 0) {
                cursor = 0x33;
            } else if (cursor == 0x29) {
                cursor = 0x2d;
            } else if (cursor == 0x2a) {
                cursor = 0x2e;
            } else {
                cursor = 0x2b;
            }
        } else if (g_igiMouseY >= 479) {
            if (g_mapViewY + BattleSpan() >= g_mapHeight * 24) {
                cursor = 0x34;
            } else if (cursor == 0x29) {
                cursor = 0x2f;
            } else if (cursor == 0x2a) {
                cursor = 0x30;
            } else {
                cursor = 0x2c;
            }
        }
    }

    provisional_sub_67270(cursor);
    provisional_sub_672d0();
}
