#include <string.h>

extern "C" {

extern int g_igiOrderMode;           /* 0x343ce0 */
extern int g_igiActionMode;            /* 0x343ce4 */
extern unsigned char g_igiTrailCreateFlag; /* 0x347294 */
extern void *g_igiSelectedUnit;    /* 0x343d80 */
extern void *g_igiTrailListBox;        /* 0x34716c */
extern int g_igiSelectedGlobalTrailNum;/* 0x34727c */
extern int g_igiSelectedTrailIndex;    /* 0x347280 */
extern const char *g_igiDefaultTrailName; /* 0x343cbc */
extern char g_igiTrailNameBuf[];       /* 0x347170 */
extern int g_igiInputEventType;        /* 0x346fc0 */
extern int g_igiTrailSavedMfdMode;     /* 0x347298 */
extern void *g_msgSfxMenuToggle;         /* 0x31844c */

int __fastcall Input_IsScanCodeDown(int scanCode);
void __fastcall IgiZone_Invalidate(int zoneId);
void __fastcall Igidisp_DrawMainPanelButton(int buttonId);
int __fastcall ListBox_GetSelectedItem(void *listBox, const char **outText, int arg2, int *outData);
void __fastcall ListBox_SetSelectedIndex(void *listBox, int index);
void __fastcall Gamemsg_Play(void *msgId);
unsigned char __fastcall IgiZone_IsActive(int zoneId);
void __fastcall IgiZone_DispatchEvent(int zoneId, int eventType);
void __fastcall IgiEvnt_SetMfdMode(int mode);

/* 0xb5360 (340 bytes) */
void __fastcall IgiEvnt_OnModeTab4Button(int eventType)
{
    const char *trailName;

    switch (eventType) {
    case 0:
        Igidisp_DrawMainPanelButton(0x20);
        break;
    case 1:
        if (g_igiOrderMode == 3 &&
            g_igiActionMode == 6 &&
            g_igiTrailCreateFlag == 1 &&
            !Input_IsScanCodeDown(0x0f) &&
            g_igiSelectedUnit != 0)
        {
            ListBox_SetSelectedIndex(g_igiTrailListBox, -1);
            g_igiSelectedTrailIndex = ListBox_GetSelectedItem(
                g_igiTrailListBox, 0, 0, &g_igiSelectedGlobalTrailNum);
            if (g_igiSelectedTrailIndex == -1) {
                strcpy(g_igiTrailNameBuf, g_igiDefaultTrailName);
            } else {
                if (ListBox_GetSelectedItem(g_igiTrailListBox, &trailName, 0, 0) != -1) {
                    strcpy(g_igiTrailNameBuf, trailName);
                }
            }
            IgiZone_Invalidate(0x42);
            if (IgiZone_IsActive(0x3e)) {
                g_igiInputEventType = 0x200;
                IgiZone_DispatchEvent(0x3e, 2);
            }
            IgiEvnt_SetMfdMode(g_igiTrailSavedMfdMode);
        }
        break;
    case 2:
        if (g_igiInputEventType == 0x200) {
            Gamemsg_Play(g_msgSfxMenuToggle);
            IgiEvnt_SetMfdMode(3);
        }
        break;
    }
}

}
