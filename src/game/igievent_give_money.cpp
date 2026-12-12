// GOG 2.1.0.46 DKREIGN.EXE RVA [0xb8670, 0xb88cf) (607 bytes).
// Provisional queue symbol: provisional_sub_b8670 (Igievnt.c routine at 0xb8670).
// Semantic name: IgiEvent_GiveMoney (@IgiEvent_GiveMoney@4).
// Source unit: Igievnt.c (anchored by assertion path strings at 0x1f8b38 and 0x1f8ab0).

#include <stdio.h>
#include <stdlib.h>
#include "retail_strings.h"
#include "team_data.h"

enum {
    IGI_ZONE_POPUP_CONFIRM = 0x11,
    IGI_ZONE_GIVE_MONEY_BTN = 0x48,
    ZT_POPUP = 3,
    TEAM_REL_ALLY = 4
};

struct ProvisionalZone {
    int id;
    int state;
    int type;
    unsigned short lx;
    unsigned short ly;
    unsigned short rx;
    unsigned short ry;
    unsigned short value;
    unsigned char dirty;
    unsigned char flag17;
    unsigned long argument;
    ProvisionalZone *nextactive;
    ProvisionalZone *prevactive;
    int popupPending;
    unsigned char btnSize;
    unsigned char pad29[3];
    char label[32];
    int enabled;
    #ifdef DR_PORT_LP64
    unsigned char unknown50[44];
#else
    unsigned char unknown50[36];
#endif
};

struct IgiAllianceSlot {
    int active;
    int team;
    int field08;
};

extern "C" {
// Bound / claimed functions
int __fastcall IgiEvnt_HandleButtonEvent(int zoneId, int event, int arg);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
const char *__fastcall Text_LookUp(const char *key, int flags, const char *fallback);
const char *__fastcall provisional_sub_23d0(int team);
void __fastcall Gamemsg_Play(void *effect);
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity);
unsigned char __fastcall provisional_Igizone_066b80(int zd);
void __fastcall IgiZone_SetStatus(int zd, int status);

// Unbound functions (pending binding review)
// 0xd4160: allocates and queues a 0x14-byte GiveMoney order packet (opcode 0x16)
void __fastcall Orders_GiveMoney(int fromTeam, int toTeam, int amount);
// 0xb85f0: popup confirmation callback for giving money
void __fastcall IgiEvent_ConfirmGiveMoney(int confirmed);

// Bound globals
extern unsigned char g_mpCratesDisabled;
extern int g_viewTeam;
extern void (__fastcall *g_igiConfirmDialogCallback)(int);
extern char g_igiPromptPrimaryText[];
extern ProvisionalZone zones[98];
extern int g_igiMapDragMode;
extern int g_igiListDragMode;
extern char s_1f8b10[];
extern char g_igiPopupToggleFile[];
extern char s_1f8a88[];
extern char g_igiPopupSetPendingFile[];

// Unbound globals (pending binding review)
extern char g_igiGiveMoneyFallback[];       // 0x1f9cf8: "Give %dc to %s"
extern char g_igiGiveMoneyKey[];            // 0x1f9d08: "IGI_GIVEMONEY"
extern void *g_igiInsufficientFundsEffect;  // 0x31833c
extern int g_igiAllianceSelectedRow;        // 0x34729c
extern char g_igiGiveMoneyText[];           // 0x3472a4
extern IgiAllianceSlot g_igiAllianceSlots[]; // 0x3474a8 (team field at 0x3474ac = +4)
}

static inline void __fastcall IgiPopup_SetPending(int zd, int pending)
{
    if (zones[zd].type != ZT_POPUP) {
        DR_ASSERT_AT(1000, g_igiPopupSetPendingFile, s_1f8a88, "igi_nfo.zone.data[zd].type == ZT_POPUP");
    }
    zones[zd].popupPending = pending;
}

static inline unsigned char __fastcall IgiPopup_Toggle(int zd)
{
    if (zones[zd].type != ZT_POPUP) {
        DR_ASSERT_AT(1012, g_igiPopupToggleFile, s_1f8b10, "igi_nfo.zone.data[zd].type == ZT_POPUP");
    }

    if (provisional_Igizone_066b80(zd)) {
        IgiZone_SetStatus(zd, 0);
    } else if (!g_igiMapDragMode && !g_igiListDragMode) {
        IgiPopup_SetPending(zd, 0);
        IgiZone_SetStatus(zd, 1);
    } else {
        IgiPopup_SetPending(zd, 1);
    }

    return provisional_Igizone_066b80(zd);
}

static inline void __fastcall IgiEvent_ExecuteGiveMoney(void)
{
    int amount = atoi(g_igiGiveMoneyText);
    if (amount > 0 &&
        g_igiAllianceSelectedRow != -1 &&
        g_igiAllianceSlots[g_igiAllianceSelectedRow].active) {
        if (g_teamData[g_viewTeam].funds >= amount) {
            Orders_GiveMoney(g_viewTeam, g_igiAllianceSlots[g_igiAllianceSelectedRow].team, amount);
        } else {
            Gamemsg_Play(g_igiInsufficientFundsEffect);
        }
    }
}

extern "C" void __fastcall IgiEvent_GiveMoney(int event)
{
    char promptBuffer[256];

    if (IgiEvnt_HandleButtonEvent(IGI_ZONE_GIVE_MONEY_BTN, event, 0) != 1) {
        return;
    }

    if (g_mpCratesDisabled) {
        return;
    }

    int amount = atoi(g_igiGiveMoneyText);
    if (amount > 0 &&
        g_igiAllianceSelectedRow != -1 &&
        g_igiAllianceSlots[g_igiAllianceSelectedRow].active) {
        if (g_teamData[g_viewTeam].funds >= amount) {
            const char *fmt = Text_LookUp(
                DR_STR(g_igiGiveMoneyKey, "IGI_GIVEMONEY"),
                1,
                DR_STR(g_igiGiveMoneyFallback, "Give %dc to %s"));

            sprintf(
                promptBuffer,
                fmt,
                amount,
                provisional_sub_23d0(g_igiAllianceSlots[g_igiAllianceSelectedRow].team));

            if (Team_HasMutualRelationship(
                    g_viewTeam,
                    g_igiAllianceSlots[g_igiAllianceSelectedRow].team,
                    TEAM_REL_ALLY)) {
                IgiEvent_ExecuteGiveMoney();
                return;
            }

            g_igiConfirmDialogCallback = IgiEvent_ConfirmGiveMoney;
            String_CopyBounded(g_igiPromptPrimaryText, promptBuffer, 255);

            if (!provisional_Igizone_066b80(IGI_ZONE_POPUP_CONFIRM)) {
                IgiPopup_Toggle(IGI_ZONE_POPUP_CONFIRM);
            }
        } else {
            Gamemsg_Play(g_igiInsufficientFundsEffect);
        }
    }
}
