// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0xbb0f0, 0xbb3e4) (756 bytes).
// Queue symbol: @IgiEvnt_HandleNumpadKey@0 (Igievnt.c numpad key handler).
// Descriptive names; original spelling of internal helpers/globals is unverified.

#include "unitlist_layout.h"

struct GameMessage;
struct SquadMember;

struct MinimapBounds {
    unsigned short x;
    unsigned short y;
    unsigned short width;
    unsigned short height;
};

struct SavedViewPosition {
    int x;
    int y;
};

extern "C" {
void __fastcall provisional_Orders_c_routine_at_0xd3210(int owner, UnitList *selection, int value);
void __fastcall provisional_Orders_c_routine_at_0xd33d0(int owner, UnitList *selection, int value);
void __fastcall provisional_Orders_c_routine_at_0xd3590(int owner, UnitList *selection, int value);
void __fastcall Gamemsg_Play(GameMessage *message);
void __fastcall MapView_JumpToPosition(int x, int y);

extern int g_viewTeam;                               // RVA 0x34d664
extern UnitList g_igiSelectedUnits;                  // RVA 0x343cfc
extern SquadMember *g_igiSelectedUnit;           // RVA 0x343d80
GameMessage *g_igiTrailErrorEffect = {};           // RVA 0x318320
extern int g_igiEventKeyCode;                        // RVA 0x346fc8
extern int igi_346fcc;                               // RVA 0x346fcc (modifier flags: bits 0..1 Shift, bit 2 Ctrl)
extern int g_mapViewX;                               // RVA 0x1d3df0
extern int g_mapViewY;                               // RVA 0x1d3df4
extern int g_mapViewTileX;                           // RVA 0x1d3df8
extern int g_mapViewTileY;                           // RVA 0x1d3dfc
extern int minimapOffsetX;                           // RVA 0x347134
extern int minimapOffsetY;                           // RVA 0x347138
extern MinimapBounds minimapBounds;                  // RVA 0x34713c
SavedViewPosition g_igiSavedViewPositions[9] = {}; // RVA 0x347934
}

extern "C" void __fastcall IgiEvnt_HandleNumpadKey(void) {
    if (!(igi_346fcc & 7)) {
        switch (g_igiEventKeyCode) {
        case 0x47:
            if (g_igiSelectedUnit) {
                provisional_Orders_c_routine_at_0xd3590(g_viewTeam, &g_igiSelectedUnits, 0);
            } else {
                Gamemsg_Play(g_igiTrailErrorEffect);
            }
            break;
        case 0x48:
            if (g_igiSelectedUnit) {
                provisional_Orders_c_routine_at_0xd3590(g_viewTeam, &g_igiSelectedUnits, 1);
            } else {
                Gamemsg_Play(g_igiTrailErrorEffect);
            }
            break;
        case 0x49:
            if (g_igiSelectedUnit) {
                provisional_Orders_c_routine_at_0xd3590(g_viewTeam, &g_igiSelectedUnits, 2);
            } else {
                Gamemsg_Play(g_igiTrailErrorEffect);
            }
            break;
        case 0x4b:
            if (g_igiSelectedUnit) {
                provisional_Orders_c_routine_at_0xd33d0(g_viewTeam, &g_igiSelectedUnits, 2);
            } else {
                Gamemsg_Play(g_igiTrailErrorEffect);
            }
            break;
        case 0x4c:
            if (g_igiSelectedUnit) {
                provisional_Orders_c_routine_at_0xd33d0(g_viewTeam, &g_igiSelectedUnits, 1);
            } else {
                Gamemsg_Play(g_igiTrailErrorEffect);
            }
            break;
        case 0x4d:
            if (g_igiSelectedUnit) {
                provisional_Orders_c_routine_at_0xd33d0(g_viewTeam, &g_igiSelectedUnits, 0);
            } else {
                Gamemsg_Play(g_igiTrailErrorEffect);
            }
            break;
        case 0x4f:
            if (g_igiSelectedUnit) {
                provisional_Orders_c_routine_at_0xd3210(g_viewTeam, &g_igiSelectedUnits, 0);
            } else {
                Gamemsg_Play(g_igiTrailErrorEffect);
            }
            break;
        case 0x50:
            if (g_igiSelectedUnit) {
                provisional_Orders_c_routine_at_0xd3210(g_viewTeam, &g_igiSelectedUnits, 1);
            } else {
                Gamemsg_Play(g_igiTrailErrorEffect);
            }
            break;
        case 0x51:
            if (g_igiSelectedUnit) {
                provisional_Orders_c_routine_at_0xd3210(g_viewTeam, &g_igiSelectedUnits, 2);
            } else {
                Gamemsg_Play(g_igiTrailErrorEffect);
            }
            break;
        }
        return;
    }

    int slot = -1;
    switch (g_igiEventKeyCode) {
    case 0x47: slot = 6; break;
    case 0x48: slot = 7; break;
    case 0x49: slot = 8; break;
    case 0x4b: slot = 3; break;
    case 0x4c: slot = 4; break;
    case 0x4d: slot = 5; break;
    case 0x4f: slot = 0; break;
    case 0x50: slot = 1; break;
    case 0x51: slot = 2; break;
    }

    if (slot != -1 && slot >= 0 && slot < 9) {
        if (igi_346fcc & 4) {
            g_igiSavedViewPositions[slot].x = g_mapViewX;
            g_igiSavedViewPositions[slot].y = g_mapViewY;
        } else {
            int savedX = g_igiSavedViewPositions[slot].x;
            if (savedX != -1) {
                int savedY = g_igiSavedViewPositions[slot].y;
                if (savedY != -1) {
                    MapView_JumpToPosition(savedX, savedY);
                    if (g_mapViewTileX < minimapOffsetX) {
                        minimapOffsetX = g_mapViewTileX;
                    } else if (g_mapViewTileX > minimapOffsetX + minimapBounds.width - 19) {
                        minimapOffsetX = g_mapViewTileX - minimapBounds.width + 19;
                    }
                    if (g_mapViewTileY < minimapOffsetY) {
                        minimapOffsetY = g_mapViewTileY;
                    } else if (g_mapViewTileY > minimapOffsetY + minimapBounds.height - 19) {
                        minimapOffsetY = g_mapViewTileY - minimapBounds.height + 19;
                    }
                }
            }
        }
    }
}
