// GOG 2.1.0.46 DKREIGN.EXE RVA 0xbe410..0xbe510.
// Queue provenance: provisional_sub_be410. Standalone build-zone initializer;
// equivalent initialization is also inlined in IgiEvnt_CreateListBoxes.
#include "igizone.h"
#include "retail_strings.h"
extern "C" {
void __fastcall IgiEvnt_OnBuildScrollUp(int);
void __fastcall IgiEvnt_OnBuildScrollDown(int);
void __fastcall IgiEvnt_OnBuildListZone(int);
void __fastcall IgiEvnt_OnBuildUpgradeButton(int);
void __fastcall IgiEvnt_OnBuildDeconstructButton(int);
extern const char g_igiLabelBuildUpgrade[];
extern const char g_igiLabelBuildDeconstruct[];
void __fastcall IgiEvnt_InitMenuButton(int, void *, const char *, int,
    unsigned short, unsigned short, unsigned short);
void __fastcall IgiEvnt_InitBuildZones(void)
{
    IgiZone_Init(0x28, 0, 0x1c4, 0x13f, 0x1d9, 0x154, 2,
        (unsigned long)IgiEvnt_OnBuildScrollUp);
    zones[0x28].button.state = 0;
    zones[0x28].button.selector = 3;
    zones[0x28].button.active = 1;
    IgiZone_Init(0x29, 0, 0x1da, 0x13f, 0x1ef, 0x154, 2,
        (unsigned long)IgiEvnt_OnBuildScrollDown);
    zones[0x29].button.state = 0;
    zones[0x29].button.selector = 3;
    zones[0x29].button.active = 1;
    IgiZone_Init(0x2c, 5, 0x1c0, 0x40, 0x27f, 0x139, 2,
        (unsigned long)IgiEvnt_OnBuildListZone);
    zones[0x2c].listBox = 0;
    IgiEvnt_InitMenuButton(0x2b, (void *)IgiEvnt_OnBuildUpgradeButton,
        DR_STR(g_igiLabelBuildUpgrade, "IGI_BUUPGR"), 0, 0x1f0, 0x13e, 2);
    IgiEvnt_InitMenuButton(0x2a, (void *)IgiEvnt_OnBuildDeconstructButton,
        DR_STR(g_igiLabelBuildDeconstruct, "IGI_BUDECO"), 0, 0x238, 0x13e, 2);
}
}
