// GOG 2.1.0.46 DKREIGN.EXE (Igievnt.c) save/build list scroll and save filename
// edit-box zone callbacks:
// - 0xba440..0xba48d (77 B): @IgiEvnt_OnSaveScrollUp@4
// - 0xba490..0xba4dd (77 B): @IgiEvnt_OnSaveScrollDown@4
// - 0xb5540..0xb5579 (57 B): @IgiEvnt_OnBuildScrollUp@4
// - 0xb5580..0xb55b9 (57 B): @IgiEvnt_OnBuildScrollDown@4
// - 0xba120..0xba150 (48 B): @IgiEvnt_OnSaveFilenameEdit@4
// Compiler profile: vc42-squad.

#include "igizone.h"

struct Slist;

extern "C" {
extern int g_igiInputEventType;           // RVA 0x346fc0 (_g_igiInputEventType)
extern int g_igiActiveBuildTab;           // RVA 0x347144 (_g_igiActiveBuildTab)
extern Slist *g_igiBuildListBoxes[4];     // RVA 0x34714c (_g_igiBuildListBoxes)
extern Slist *g_igiSaveListBox;           // RVA 0x3474fc (_g_igiSaveListBox)

int __fastcall Slist_Scroll(Slist *list, int dx, int dy);               // RVA 0x35510
void __fastcall IgiDisp_DrawEditBoxZone(int zoneId);                    // RVA 0x2e690
// Unbound callee (proposed binding): RVA 0xb25b0 (provisional_sub_b25b0).
unsigned char __fastcall IgiEvnt_HandleEditBoxEvent(int zoneId);        // RVA 0xb25b0
}

extern "C" void __fastcall IgiEvnt_OnSaveScrollUp(int event)
{
    switch (event) {
    case 0:
        IgiZone_Invalidate(10);
        Igidisp_DrawZone(10);
        break;
    case 2:
        if (g_igiInputEventType == 0x200) {
            Slist_Scroll(g_igiSaveListBox, 0,
                         (int)zones[9].ly - (int)zones[9].ry - 1);
        }
        break;
    }
}

extern "C" void __fastcall IgiEvnt_OnSaveScrollDown(int event)
{
    switch (event) {
    case 0:
        IgiZone_Invalidate(11);
        Igidisp_DrawZone(11);
        break;
    case 2:
        if (g_igiInputEventType == 0x200) {
            Slist_Scroll(g_igiSaveListBox, 0,
                         (int)zones[9].ry - (int)zones[9].ly + 1);
        }
        break;
    }
}

extern "C" void __fastcall IgiEvnt_OnBuildScrollUp(int event)
{
    switch (event) {
    case 0:
        Igidisp_DrawZone(0x28);
        break;
    case 2:
        if (g_igiInputEventType == 0x200) {
            Slist_Scroll(g_igiBuildListBoxes[g_igiActiveBuildTab], 0, -250);
        }
        break;
    }
}

extern "C" void __fastcall IgiEvnt_OnBuildScrollDown(int event)
{
    switch (event) {
    case 0:
        Igidisp_DrawZone(0x29);
        break;
    case 2:
        if (g_igiInputEventType == 0x200) {
            Slist_Scroll(g_igiBuildListBoxes[g_igiActiveBuildTab], 0, 250);
        }
        break;
    }
}

extern "C" void __fastcall IgiEvnt_OnSaveFilenameEdit(int event)
{
    IgiZone_Invalidate(8);
    switch (event) {
    case 0:
        IgiDisp_DrawEditBoxZone(8);
        break;
    case 2:
        IgiEvnt_HandleEditBoxEvent(8);
        break;
    }
}
