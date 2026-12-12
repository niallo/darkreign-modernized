// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xbe510, 0xbe70c) (508 bytes).
// Queue symbol: @IgiEvnt_InitCommZones@0.
// Igievnt.c communications / diplomacy panel and chat edit-box zone initialization.
// Original callback spellings and data symbol names remain provisional unless claimed.
#include "igizone.h"
#include "retail_strings.h"

extern "C" {
extern char g_igiLabelCommUnit[];       // .data RVA 0x1fa0dc ("IGI_COUNIT")
extern char g_igiLabelCommCash[];       // .data RVA 0x1fa0e8 ("IGI_COCASH")
extern char g_igiLabelCommAllPlayers[]; // .data RVA 0x1fa0f4 ("IGI_COALLP")
extern char g_igiLabelCommNoPlayers[];  // .data RVA 0x1fa100 ("IGI_CONONE")
extern char g_igiLabelCommAllies[];     // .data RVA 0x1fa10c ("IGI_COALLI")
extern char g_igiLabelCommNeutrals[];   // .data RVA 0x1fa118 ("IGI_CONEUT")
extern char g_igiLabelCommEnemies[];    // .data RVA 0x1fa124 ("IGI_COENEM")
extern char g_igiDefaultGiveMoneyStr[]; // .data RVA 0x1fa130 ("1000")
extern char g_igiEmptyEditTextStr[];    // .data RVA 0x1fa138 ("")

extern char g_igiGiveMoneyText[];       // .data RVA 0x3472a4 (_g_igiGiveMoneyText)
extern char g_igiChatEditText[];        // .data RVA 0x3473a3

void __fastcall IgiEvnt_InitMenuButton(int zoneId, void *callback, const char *label,
                                       int style, unsigned short x, unsigned short y,
                                       unsigned short value); // RVA 0xbda60
void __fastcall IgiEvnt_InitEditBox(int zoneId, void *callback,
                                    unsigned short x, unsigned short y,
                                    unsigned short width, unsigned short height,
                                    unsigned short marginX, unsigned short marginY,
                                    char *textBuf, int maxLen, const char *initialText,
                                    unsigned short flags, int fontIndex,
                                    unsigned short value); // RVA 0xbdc50
void __fastcall IgiZone_SetVisible(int zoneId, int visible); // RVA 0x66a70

void __fastcall IgiEvent_GiveUnits(int);  // RVA 0xb84c0
void __fastcall IgiEvent_GiveMoney(int);             // RVA 0xb8670 (claimed)
void __fastcall IgiEvnt_OnCommAllPlayersButton(int); // RVA 0xb8c80
void __fastcall IgiEvnt_OnCommNoPlayersButton(int);  // RVA 0xb8ed0
void __fastcall IgiEvnt_OnCommAlliesButton(int);     // RVA 0xb9120
void __fastcall IgiEvnt_OnCommNeutralsButton(int);   // RVA 0xb9370
void __fastcall IgiEvnt_OnCommEnemiesButton(int);    // RVA 0xb95c0
void __fastcall IgiEvnt_OnCommPlayerListZone(int);   // RVA 0xb7ef0
void __fastcall IgiEvnt_OnCommAllyFlagZone(int);     // RVA 0xb7fc0
void __fastcall IgiEvnt_OnCommStatusZone(int);       // RVA 0xb83a0
void __fastcall IgiEvnt_OnCommMoneyEditBox(int);     // RVA 0xb88d0
void __fastcall IgiEvnt_OnChatEditBox(int);          // RVA 0xb8c60
}

extern "C" void __fastcall IgiEvnt_InitCommZones(void)
{
    IgiEvnt_InitMenuButton(0x47, (void *)IgiEvent_GiveUnits,
                           DR_STR(g_igiLabelCommUnit, "IGI_COUNIT"), 0, 0x1e0, 0xf2, 0x40);
    IgiEvnt_InitMenuButton(0x48, (void *)IgiEvent_GiveMoney,
                           DR_STR(g_igiLabelCommCash, "IGI_COCASH"), 0, 0x1e0, 0x108, 0x40);
    IgiEvnt_InitMenuButton(0x4a, (void *)IgiEvnt_OnCommAllPlayersButton,
                           DR_STR(g_igiLabelCommAllPlayers, "IGI_COALLP"), 0, 0x236, 0xde, 0x40);
    IgiEvnt_InitMenuButton(0x4b, (void *)IgiEvnt_OnCommNoPlayersButton,
                           DR_STR(g_igiLabelCommNoPlayers, "IGI_CONONE"), 0, 0x236, 0xf4, 0x40);
    IgiEvnt_InitMenuButton(0x4c, (void *)IgiEvnt_OnCommAlliesButton,
                           DR_STR(g_igiLabelCommAllies, "IGI_COALLI"), 0, 0x236, 0x10a, 0x40);
    IgiEvnt_InitMenuButton(0x4d, (void *)IgiEvnt_OnCommNeutralsButton,
                           DR_STR(g_igiLabelCommNeutrals, "IGI_CONEUT"), 0, 0x236, 0x120, 0x40);
    IgiEvnt_InitMenuButton(0x4e, (void *)IgiEvnt_OnCommEnemiesButton,
                           DR_STR(g_igiLabelCommEnemies, "IGI_COENEM"), 0, 0x236, 0x136, 0x40);

    IgiZone_Init(0x44, 5, 0x1d1, 0x5f, 0x22f, 0xdc, 0x40, (unsigned long)IgiEvnt_OnCommPlayerListZone);
    zones[0x44].listBox = 0;

    IgiZone_Init(0x45, 5, 0x230, 0x5f, 0x23a, 0xdc, 0x40, (unsigned long)IgiEvnt_OnCommAllyFlagZone);
    zones[0x45].listBox = 0;

    IgiZone_Init(0x46, 5, 0x23b, 0x5f, 0x27c, 0xdc, 0x40, (unsigned long)IgiEvnt_OnCommStatusZone);
    zones[0x46].listBox = 0;

    IgiEvnt_InitEditBox(0x49, (void *)IgiEvnt_OnCommMoneyEditBox,
                        0x1e1, 0x128, 0x43, 0x10, 2, 2,
                        g_igiGiveMoneyText, 0xff,
                        DR_STR(g_igiDefaultGiveMoneyStr, "1000"),
                        2, 1, 0x40);

    IgiEvnt_InitEditBox(1, (void *)IgiEvnt_OnChatEditBox,
                        0x0f, 0x190, 0x1a2, 0x21, 10, 10,
                        g_igiChatEditText, 0xff,
                        DR_STR(g_igiEmptyEditTextStr, ""),
                        0xffff, 0, 0x40);

    IgiZone_SetVisible(1, 0);
}
