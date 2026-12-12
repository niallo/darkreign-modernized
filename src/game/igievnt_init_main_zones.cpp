// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xbde70, 0xbe405) (1429 bytes).
// Entry symbol: @IgiEvnt_InitMainZones@0.
// Igievnt.c main UI zone initialization routine: sets up the map viewport,
// minimap, chat/network overlay zones, top-bar action and mode-tab buttons,
// funds/alliance/power HUD zones, and kick/side/ok/confirm popup dialogs.
// Unbound callback and string symbol spellings remain provisional.

#include "igizone.h"
#include "retail_strings.h"

struct MinimapBounds {
    unsigned short x;
    unsigned short y;
    unsigned short width;
    unsigned short height;
};

extern "C" {
extern MinimapBounds minimapBounds; // RVA 0x34713c (_minimapBounds)

// Retail .data UI button label strings (unbound; proposed bindings)
extern const char g_igiLabelKickDoIt[];   // RVA 0x1fa088 ("IGI_KIDOIT")
extern const char g_igiLabelSideDoIt[];   // RVA 0x1fa094 ("IGI_SIDOIT")
extern const char g_igiLabelOkButton[];   // RVA 0x1fa0a0 ("IGI_OKBUTT")
extern const char g_igiLabelConfirmYes[]; // RVA 0x1fa0ac ("IGI_CFBUTY")
extern const char g_igiLabelConfirmNo[];  // RVA 0x1fa0b8 ("IGI_CFBUTN")

// Claimed IGI zone helpers
void __fastcall IgiZone_SetVisible(int zoneId, int visible);     // RVA 0x66a70
void __fastcall IgiZone_AttachToPopup(int zoneId, int popupId);  // RVA 0x66bc0
void __fastcall IgiEvnt_InitMenuButton(int zoneId, void *callback,
    const char *label, int style, unsigned short x, unsigned short y,
    unsigned short value);                                       // RVA 0xbda60

// Unbound IGI standard button zone initializer (proposed binding)
void __fastcall IgiEvnt_InitButton(int zoneId, void *callback,
    unsigned short x, unsigned short y, unsigned short width,
    unsigned short height, unsigned short value);                // RVA 0xbdb20

// Zone event callbacks (RVA 0xb2a90 is claimed as @provisional_Igievnt_c_routine_at_0xb2a90@4;
// remaining callbacks are unbound and listed in proposed_bindings)
void __fastcall provisional_Igievnt_c_routine_at_0xb2a90(int);   // RVA 0xb2a90
void __fastcall IgiEvnt_OnMinimapZone(int);       // RVA 0xb33f0
void __fastcall IgiEvnt_OnAlliancePanelZone(int); // RVA 0xb3c90
void __fastcall IgiEvnt_OnPowerGaugeZone(int);    // RVA 0xb3d90
void __fastcall IgiEvnt_OnChatListZone(int);      // RVA 0xb3dc0
void __fastcall IgiEvnt_OnChatTargetListZone(int);// RVA 0xb44a0
void __fastcall IgiEvnt_OnNetStatusZone(int);     // RVA 0xb47b0
void __fastcall IgiEvnt_OnOkPopupZone(int);       // RVA 0xb48e0
void __fastcall IgiEvnt_OnOkButton(int);          // RVA 0xb4a00
void __fastcall IgiEvnt_OnConfirmPopupZone(int);  // RVA 0xb4a40
void __fastcall IgiEvnt_OnConfirmYesButton(int);  // RVA 0xb4ba0
void __fastcall IgiEvnt_OnConfirmNoButton(int);   // RVA 0xb4be0
void __fastcall IgiEvnt_OnKickPopupZone(int);     // RVA 0xb4c20
void __fastcall IgiEvnt_OnKickListZone(int);      // RVA 0xb4d40
void __fastcall IgiEvnt_OnKickDoItButton(int);    // RVA 0xb4d60
void __fastcall IgiEvnt_OnSidePopupZone(int);     // RVA 0xb4e50
void __fastcall IgiEvnt_OnSideDoItButton(int);    // RVA 0xb4f70
void __fastcall IgiEvnt_OnTopBarButton0(int);     // RVA 0xb5060
void __fastcall IgiEvnt_OnTopBarButton1(int);     // RVA 0xb5090
void __fastcall IgiEvnt_OnTopBarButton2(int);     // RVA 0xb50c0
void __fastcall IgiEvnt_OnFundsZone(int);         // RVA 0xb50f0
void __fastcall IgiEvnt_OnTopBarButton4(int);     // RVA 0xb5160
void __fastcall IgiEvnt_OnTopBarButton5(int);     // RVA 0xb51a0
void __fastcall IgiEvnt_OnTopBarButton6(int);     // RVA 0xb51e0
void __fastcall IgiEvnt_OnModeTab0Button(int);    // RVA 0xb52a0
void __fastcall IgiEvnt_OnModeTab1Button(int);    // RVA 0xb52e0
void __fastcall IgiEvnt_OnModeTab2Button(int);    // RVA 0xb5320
void __fastcall IgiEvnt_OnModeTab4Button(int);    // RVA 0xb5360
void __fastcall IgiEvnt_OnModeTab3Button(int);    // RVA 0xb54c0
void __fastcall IgiEvnt_OnModeTab5Button(int);    // RVA 0xb5500
}

static inline void IgiEvnt_InitArea(int zoneId, void *callback,
    unsigned short x, unsigned short y, unsigned short width, unsigned short height,
    unsigned short value)
{
    IgiZone_Init(zoneId, 5, x, y,
                 (unsigned short)(x + width - 1),
                 (unsigned short)(y + height - 1),
                 value, (unsigned long)callback);
    zones[zoneId].popupValue = 0;
}

extern "C" void __fastcall IgiEvnt_InitMainZones(void)
{
    // Main map viewport (zone 0x25) and minimap (zone 0x24)
    IgiZone_Init(0x25, 5, 0, 0x20, 0x1bf, 0x1df, 0x1fe,
                 (unsigned long)provisional_Igievnt_c_routine_at_0xb2a90);
    zones[0x25].popupValue = 0;

    IgiEvnt_InitArea(0x24, (void *)IgiEvnt_OnMinimapZone,
                     minimapBounds.x, minimapBounds.y,
                     minimapBounds.width, minimapBounds.height, 0x1fe);

    // Chat and network overlay zones (zones 3, 4, 2)
    IgiZone_Init(3, 5, 0x31, 0x60, 0x18e, 0x19f, 0x1fe,
                 (unsigned long)IgiEvnt_OnChatListZone);
    zones[3].listBox = 0;
    IgiZone_SetVisible(3, 0);

    IgiZone_Init(4, 5, 0x31, 0x60, 0x18e, 0x19f, 0x1fe,
                 (unsigned long)IgiEvnt_OnChatTargetListZone);
    zones[4].listBox = 0;
    IgiZone_SetVisible(4, 0);

    IgiZone_Init(2, 5, 0xa4, 0xc4, 0x11b, 0xeb, 0x1fe,
                 (unsigned long)IgiEvnt_OnNetStatusZone);
    zones[2].popupValue = 0;
    IgiZone_SetVisible(2, 0);

    // Top-bar standard buttons (zones 0x17..0x19, 0x1b..0x1d) and mode tabs (zones 0x1e..0x23)
    IgiZone_Init(0x17, 0, 0x06, 0, 0x36, 0x1f, 0x1fe,
                 (unsigned long)IgiEvnt_OnTopBarButton0);
    zones[0x17].button.state = 0;
    zones[0x17].button.selector = 3;
    zones[0x17].button.active = 1;

    IgiZone_Init(0x18, 0, 0x37, 0, 0x67, 0x1f, 0x1fe,
                 (unsigned long)IgiEvnt_OnTopBarButton1);
    zones[0x18].button.state = 0;
    zones[0x18].button.selector = 3;
    zones[0x18].button.active = 1;

    IgiEvnt_InitButton(0x19, (void *)IgiEvnt_OnTopBarButton2, 0x68, 0, 0x31, 0x20, 0x1fe);
    IgiEvnt_InitButton(0x1b, (void *)IgiEvnt_OnTopBarButton4, 0x126, 0, 0x31, 0x20, 0x1fe);
    IgiEvnt_InitButton(0x1c, (void *)IgiEvnt_OnTopBarButton5, 0x157, 0, 0x31, 0x20, 0x1fe);
    IgiEvnt_InitButton(0x1d, (void *)IgiEvnt_OnTopBarButton6, 0x188, 0, 0x31, 0x20, 0x1fe);

    IgiEvnt_InitButton(0x1e, (void *)IgiEvnt_OnModeTab0Button, 0x1c0, 0, 0x40, 0x20, 0x1fe);
    IgiEvnt_InitButton(0x21, (void *)IgiEvnt_OnModeTab1Button, 0x200, 0, 0x40, 0x20, 0x1fe);
    IgiEvnt_InitButton(0x22, (void *)IgiEvnt_OnModeTab2Button, 0x240, 0, 0x40, 0x20, 0x1fe);
    IgiEvnt_InitButton(0x1f, (void *)IgiEvnt_OnModeTab3Button, 0x1c0, 0x20, 0x40, 0x20, 0x1fe);
    IgiEvnt_InitButton(0x20, (void *)IgiEvnt_OnModeTab4Button, 0x200, 0x20, 0x40, 0x20, 0x1fe);
    IgiEvnt_InitButton(0x23, (void *)IgiEvnt_OnModeTab5Button, 0x240, 0x20, 0x40, 0x20, 0x1fe);

    // Top-bar funds display (zone 0x1a) and side-panel alliance/power gauges (zones 0x26, 0x27)
    IgiZone_Init(0x1a, 5, 0x99, 0, 0x125, 0x1f, 0x1fe,
                 (unsigned long)IgiEvnt_OnFundsZone);
    zones[0x1a].fundsValue = 0;

    IgiZone_Init(0x26, 5, 0x24c, 0x156, 0x27f, 0x177, 0x1fe,
                 (unsigned long)IgiEvnt_OnAlliancePanelZone);
    zones[0x26].popupValue = 0;

    IgiZone_Init(0x27, 5, 0x24c, 0x178, 0x27f, 0x1df, 0x1fe,
                 (unsigned long)IgiEvnt_OnPowerGaugeZone);
    zones[0x27].popupValue = 0;

    // Kick player popup dialog (zone 0x14) and child zones (0x12, 0x13)
    IgiZone_Init(0x14, 3, 0xdc, 0xb4, 0x171, 0x171, 0x1fe,
                 (unsigned long)IgiEvnt_OnKickPopupZone);
    zones[0x14].popupValue = 0;
    IgiZone_SetVisible(0x14, 0);

    IgiZone_Init(0x12, 5, 0xe6, 0xdc, 0x167, 0x149, 0x1fe,
                 (unsigned long)IgiEvnt_OnKickListZone);
    zones[0x12].popupValue = 0;

    IgiEvnt_InitMenuButton(0x13, (void *)IgiEvnt_OnKickDoItButton,
                           DR_STR(g_igiLabelKickDoIt, "IGI_KIDOIT"),
                           1, 0xf4, 0x154, 0x1fe);
    IgiZone_AttachToPopup(0x12, 0x14);
    IgiZone_AttachToPopup(0x13, 0x14);

    // Side/surrender popup dialog (zone 0x16) and child button (0x15)
    IgiZone_Init(0x16, 3, 0xdc, 0xb4, 0x19b, 0x117, 0x1fe,
                 (unsigned long)IgiEvnt_OnSidePopupZone);
    zones[0x16].popupValue = 0;
    IgiZone_SetVisible(0x16, 0);

    IgiEvnt_InitMenuButton(0x15, (void *)IgiEvnt_OnSideDoItButton,
                           DR_STR(g_igiLabelSideDoIt, "IGI_SIDOIT"),
                           1, 0xf4, 0xfa, 0x1fe);
    IgiZone_AttachToPopup(0x15, 0x16);

    // OK message popup dialog (zone 0x0e) and OK button (0x0d)
    IgiZone_Init(0x0e, 3, 0x86, 0x82, 0x139, 0xe5, 0x1fe,
                 (unsigned long)IgiEvnt_OnOkPopupZone);
    zones[0x0e].popupValue = 0;
    IgiZone_SetVisible(0x0e, 0);

    IgiEvnt_InitMenuButton(0x0d, (void *)IgiEvnt_OnOkButton,
                           DR_STR(g_igiLabelOkButton, "IGI_OKBUTT"),
                           1, 0xae, 0xc8, 0x1fe);
    IgiZone_AttachToPopup(0x0d, 0x0e);

    // Confirmation popup dialog (zone 0x11) and Yes/No buttons (0x0f, 0x10)
    IgiZone_Init(0x11, 3, 0x86, 0x82, 0x139, 0xe5, 0x1fe,
                 (unsigned long)IgiEvnt_OnConfirmPopupZone);
    zones[0x11].popupValue = 0;
    IgiZone_SetVisible(0x11, 0);

    IgiEvnt_InitMenuButton(0x0f, (void *)IgiEvnt_OnConfirmYesButton,
                           DR_STR(g_igiLabelConfirmYes, "IGI_CFBUTY"),
                           0, 0x90, 0xc8, 0x1fe);
    IgiEvnt_InitMenuButton(0x10, (void *)IgiEvnt_OnConfirmNoButton,
                           DR_STR(g_igiLabelConfirmNo, "IGI_CFBUTN"),
                           0, 0xea, 0xc8, 0x1fe);
    IgiZone_AttachToPopup(0x0f, 0x11);
    IgiZone_AttachToPopup(0x10, 0x11);
}
