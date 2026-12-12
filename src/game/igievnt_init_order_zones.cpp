// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xbec20, 0xbee20) (512 bytes).
// Provisional Igievnt.c orders-panel zone initialization routine (provisional_sub_bec20).
// Original function name, callback names, and unclassified zone fields remain provisional.
#include "retail_strings.h"

struct ZoneButtonData {
    int state;
    int selector;
    char name[32];
    int active;
};

struct ZoneView {
    int id;
    int secondId;
    int type;
    unsigned char unknown0c[24];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_0[12];
    union {
        int listValue;
        ZoneButtonData btn;
        unsigned char raw[88];
    } u;
#else
    union {
        int listValue;
        ZoneButtonData btn;
        unsigned char raw[80];
    } u;
#endif
};

extern "C" {
extern ZoneView zones[98];

extern char g_igiLabelOrder1[];
extern char g_igiLabelOrder2[];
extern char g_igiLabelOrder3[];
extern char g_igiLabelOrderPreset1[];
extern char g_igiLabelOrderPreset2[];
extern char g_igiLabelOrderPreset3[];
extern char g_igiLabelOrderSetDefault[];

void __fastcall IgiZone_Init(int, int, unsigned short, unsigned short,
                             unsigned short, unsigned short, unsigned short, void *);
void __fastcall IgiEvnt_InitMenuButton(int, void *, const char *, int,
                                       unsigned short, unsigned short, unsigned short);

void __fastcall IgiEvnt_OnOrdersTabLeft(int);
void __fastcall IgiEvnt_OnOrdersTabRight(int);
void __fastcall IgiEvnt_OnOrder1Button(int);
void __fastcall IgiEvnt_OnOrder2Button(int);
void __fastcall IgiEvnt_OnOrder3Button(int);
void __fastcall IgiEvnt_OnOrderPreset1Button(int);
void __fastcall IgiEvnt_OnOrderPreset2Button(int);
void __fastcall IgiEvnt_OnOrderPreset3Button(int);
void __fastcall IgiEvnt_OnOrderBehaviorCZone(int);
void __fastcall IgiEvnt_OnOrderBehaviorBZone(int);
void __fastcall IgiEvnt_OnOrderBehaviorAZone(int);
void __fastcall IgiEvnt_OnOrderSetDefaultButton(int);
}

extern "C" void __fastcall IgiEvnt_InitOrderZones(void)
{
    // Orders panel top mode/tab zones (zones 0x2d..0x2e)
    IgiZone_Init(0x2d, 5, 0x1c0, 0x40, 0x21f, 0x5f, 0xc, (void *)IgiEvnt_OnOrdersTabLeft);
    zones[0x2d].u.listValue = 0;

    IgiZone_Init(0x2e, 5, 0x220, 0x40, 0x27f, 0x5f, 0xc, (void *)IgiEvnt_OnOrdersTabRight);
    zones[0x2e].u.listValue = 0;

    // Order command buttons (zones 0x2f..0x31)
    IgiEvnt_InitMenuButton(0x2f, (void *)IgiEvnt_OnOrder1Button,
                           DR_STR(g_igiLabelOrder1, "IGI_ORORD1"), 0, 0x1de, 0x76, 0xc);
    IgiEvnt_InitMenuButton(0x30, (void *)IgiEvnt_OnOrder2Button,
                           DR_STR(g_igiLabelOrder2, "IGI_ORORD2"), 0, 0x22f, 0x76, 0xc);
    IgiEvnt_InitMenuButton(0x31, (void *)IgiEvnt_OnOrder3Button,
                           DR_STR(g_igiLabelOrder3, "IGI_ORORD3"), 1, 0x1f6, 0x8f, 0xc);

    // Order behavior preset buttons (zones 0x32..0x34)
    IgiEvnt_InitMenuButton(0x32, (void *)IgiEvnt_OnOrderPreset1Button,
                           DR_STR(g_igiLabelOrderPreset1, "IGI_ORPRE1"), 0, 0x1de, 0xbe, 0xc);
    IgiEvnt_InitMenuButton(0x33, (void *)IgiEvnt_OnOrderPreset2Button,
                           DR_STR(g_igiLabelOrderPreset2, "IGI_ORPRE2"), 0, 0x22f, 0xbe, 0xc);
    IgiEvnt_InitMenuButton(0x34, (void *)IgiEvnt_OnOrderPreset3Button,
                           DR_STR(g_igiLabelOrderPreset3, "IGI_ORPRE3"), 1, 0x1f6, 0xd7, 0xc);

    // Behavior selector buttons (zones 0x37, 0x35, 0x36)
    IgiZone_Init(0x37, 0, 0x224, 0xf0, 0x27d, 0x105, 8, (void *)IgiEvnt_OnOrderBehaviorCZone);
    zones[0x37].u.btn.state = 0;
    zones[0x37].u.btn.selector = 3;
    zones[0x37].u.btn.active = 1;

    IgiZone_Init(0x35, 0, 0x224, 0x10a, 0x27d, 0x11f, 8, (void *)IgiEvnt_OnOrderBehaviorBZone);
    zones[0x35].u.btn.state = 0;
    zones[0x35].u.btn.selector = 3;
    zones[0x35].u.btn.active = 1;

    IgiZone_Init(0x36, 0, 0x224, 0x124, 0x27d, 0x139, 8, (void *)IgiEvnt_OnOrderBehaviorAZone);
    zones[0x36].u.btn.state = 0;
    zones[0x36].u.btn.selector = 3;
    zones[0x36].u.btn.active = 1;

    // Set default behavior button (zone 0x38)
    IgiEvnt_InitMenuButton(0x38, (void *)IgiEvnt_OnOrderSetDefaultButton,
                           DR_STR(g_igiLabelOrderSetDefault, "IGI_ORSETD"), 1, 0x1f6, 0x13d, 8);
}
