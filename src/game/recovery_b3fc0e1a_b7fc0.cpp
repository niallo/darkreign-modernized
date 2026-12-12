// GOG 2.1.0.46 DKREIGN.EXE RVA [0xb7fc0, 0xb8365) (933 bytes).
// Source unit: Igievnt.c
// Symbol: @IgiEvnt_OnCommAllyFlagZone@4
// Handles draw, update, and click events for the alliance/comm flag zone (0x45).

#include "igizone.h"
#include "retail_strings.h"

struct IgiAllianceSlot {
    int active;
    int team;
    int state;
};

enum {
    ZT_STDBTN = 0
};

extern "C" {
extern int g_igiInputMouseY;                   // RVA 0x346fbc (_g_igiInputMouseY)
extern int g_igiInputEventType;                // RVA 0x346fc0 (_g_igiInputEventType)
extern int igi_3472a0;                         // RVA 0x3472a0 (_igi_3472a0)
extern IgiAllianceSlot g_igiAllianceSlots[7];  // RVA 0x3474a8 (_g_igiAllianceSlots)
extern int g_viewTeam;                         // RVA 0x34d664 (_g_viewTeam)

extern const char retail_source_path_001f8f00[];     // RVA 0x1f8f00: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertReleaseStdButtonType[]; // RVA 0x1f8ed8: "igi_nfo.zone.data[zd].type == ZT_STDBTN"

int __fastcall Team_GetRelationship(int teamA, int teamB); // RVA 0x1a20
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
void __fastcall IgiDisp_DrawAllianceZones(int zoneId);     // RVA 0x2e2d0
void __fastcall IgiEvnt_PressStdButton(int zoneId);        // RVA 0xadbf0
void __fastcall IgiEvnt_ReleaseStdButton(int zoneId);      // RVA 0xadc70
void __fastcall Igi_SetAllianceSlotState(int slotIndex, int state); // RVA 0xae700
int __fastcall NetSession_IsActive(void);                  // RVA 0x18d400
int __fastcall NetSlot_IsPlayer(int netSlot);              // RVA 0x18ff00
int __fastcall NetSlot_ForTeam(int teamId);                // RVA 0x1901f0
}

static __inline void Igi_SetAllianceSlotStateInline(unsigned char slotIndex, int state)
{
    if (slotIndex >= 6) {
        slotIndex = 6;
    }
    if (g_igiAllianceSlots[slotIndex].active) {
        if (!NetSession_IsActive() ||
            !NetSlot_IsPlayer(NetSlot_ForTeam(g_igiAllianceSlots[slotIndex].team))) {
            state = 0;
        }
        if (g_igiAllianceSlots[slotIndex].state != state) {
            g_igiAllianceSlots[slotIndex].state = state;
            IgiZone_Invalidate(0x45);
        }
    }
}

static __inline void IgiEvnt_ReleaseStdButtonInline(int zd)
{
    if (zones[zd].type != ZT_STDBTN) {
        DR_ASSERT_AT(1479, retail_source_path_001f8f00,
                     g_igiAssertReleaseStdButtonType,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (zones[zd].button.state != 0) {
        zones[zd].button.state = 0;
        IgiZone_Invalidate(zd);
    }
}

extern "C" void __fastcall IgiEvnt_OnCommAllyFlagZone(int eventCode)
{
    switch (eventCode) {
    case 0:
        IgiDisp_DrawAllianceZones(0x45);
        break;
    case 1:
        switch (igi_3472a0) {
        case 0: {
            for (unsigned char i = 0; i < 7; ++i) {
                Igi_SetAllianceSlotStateInline(i, 1);
            }
            break;
        }
        case 1: {
            for (unsigned char i = 0; i < 7; ++i) {
                Igi_SetAllianceSlotStateInline(i, 0);
            }
            break;
        }
        case 2: {
            for (unsigned char i = 0; i < 7; ++i) {
                Igi_SetAllianceSlotState(
                    i, Team_GetRelationship(g_viewTeam, g_igiAllianceSlots[i].team) == 4);
            }
            break;
        }
        case 3: {
            for (unsigned char i = 0; i < 7; ++i) {
                Igi_SetAllianceSlotState(
                    i, Team_GetRelationship(g_viewTeam, g_igiAllianceSlots[i].team) == 2);
            }
            break;
        }
        case 4: {
            for (unsigned char i = 0; i < 7; ++i) {
                Igi_SetAllianceSlotStateInline(
                    i, Team_GetRelationship(g_viewTeam, g_igiAllianceSlots[i].team) == 1);
            }
            break;
        }
        case 5: {
            for (unsigned char i = 0; i < 7; ++i) {
                Igi_SetAllianceSlotStateInline(i, g_igiAllianceSlots[i].state);
            }
            break;
        }
        }
        break;
    case 2:
        if (g_igiInputEventType == 0x200) {
            IgiEvnt_ReleaseStdButtonInline(0x4a);
            IgiEvnt_ReleaseStdButton(0x4b);
            IgiEvnt_ReleaseStdButton(0x4c);
            IgiEvnt_ReleaseStdButton(0x4d);
            IgiEvnt_ReleaseStdButton(0x4e);
            igi_3472a0 = 5;

            unsigned char row = (unsigned char)((g_igiInputMouseY - zones[0x45].ly) / 18);
            Igi_SetAllianceSlotState(row, g_igiAllianceSlots[row].state == 0);
        }
        break;
    }
}
