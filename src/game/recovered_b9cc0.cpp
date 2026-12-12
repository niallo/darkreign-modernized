// GOG 2.1.0.46 DKREIGN.EXE RVA [0xb9cc0,0xba045).
// Independent reconstruction; names and unused field meanings are provisional.
// Zone stride/type/value offsets follow the retail popup setter at 0xacd80.
struct ZoneView {
    int first, second, type;
    char unknown0c[24];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_0[12];
    int popupValue;
    char unknown28[84];
#else
    int popupValue;
    char unknown28[76];
#endif
};
extern "C" {
extern ZoneView zones[98];
extern char g_igiSelectedUnits[], g_igiSelectedBuildingId[], g_igiSaveFilenameBuf[], p_30e4f8[], g_saveDirectory[];
extern char g_igiPromptPrimaryText[], g_igiDialogPrimaryText[], g_igiDialogSecondaryText[];
extern char s_1f9dec[], s_1f9df4[], s_1f9df8[];
extern char g_igiEvntEmptyString[], s_1f8b5c[], s_1f8b60[];
extern char s_1f8b10[], g_igiPopupToggleFile[], s_1f8a88[], g_igiPopupSetPendingFile[];
extern void *g_msgIgiSavingGame;
extern void *g_igiQuickSaveConfirmSound;
extern void *g_igiSelectedUnit, *g_igiSelectedBuilding;
extern int g_igiDialogConfirmCallback, g_igiMapDragMode, g_igiListDragMode;
extern char *p_343bf4, *p_343cd4;
extern void (__fastcall *g_igiConfirmDialogCallback)(int);
void __fastcall IgiZone_Invalidate(int);
int __fastcall IgiEvnt_HandleButtonEvent(int,int,int);
void __fastcall UnitList_Reset(void *);
void *__fastcall UnitList_GetFirst(void *);
void __fastcall provisional_Buildid_064040(void *);
void __cdecl GameMsg_PostFormatted(void *,...);
void __fastcall IgiDisp_UpdateDisplay();
void __fastcall Path_JoinParts(char *,const char *,const char *,const char *,const char *,const char *);
__declspec(dllimport) int __cdecl _access(const char *,int);
void __fastcall Igievnt_ConfirmSaveOverwrite(int);
void __fastcall String_CopyBounded(char *,const char *,int);
unsigned char __fastcall provisional_Igizone_066b80(int);
void __fastcall IgiZone_SetStatus(int,int);
void __fastcall Game_Assert(int,const char *,const char *);
int __fastcall provisional_Save_c_routine_at_0x8f6b0(const char *,int);
void __fastcall IgiPopup_SetPending(int,int);
void __fastcall Gamemsg_Play(void *);
}
static inline void SetPopupValue(int id,int value)
{
    if (zones[id].type != 3)
        Game_Assert(1000,g_igiPopupSetPendingFile,s_1f8a88);
    zones[id].popupValue = value;
}
static inline void CheckPopup(int id)
{
    if (zones[id].type != 3)
        Game_Assert(1012,g_igiPopupToggleFile,s_1f8b10);
}
static inline void TogglePopup(int id)
{
    CheckPopup(id);
    if (provisional_Igizone_066b80(id))
        IgiZone_SetStatus(id,0);
    else if (!g_igiMapDragMode && !g_igiListDragMode) {
        SetPopupValue(id,0);
        IgiZone_SetStatus(id,1);
    } else
        SetPopupValue(id,1);
    provisional_Igizone_066b80(id);
}
extern "C" void __fastcall IgiEvnt_OnSaveButton(int event)
{
    int done=0;
    IgiZone_Invalidate(6);
    if (IgiEvnt_HandleButtonEvent(6,event,0) != 1)
        return;
    UnitList_Reset(g_igiSelectedUnits);
    g_igiSelectedUnit=UnitList_GetFirst(g_igiSelectedUnits);
    provisional_Buildid_064040(g_igiSelectedBuildingId);
    g_igiSelectedBuilding=0;
    GameMsg_PostFormatted(g_msgIgiSavingGame,g_igiSaveFilenameBuf);
    IgiDisp_UpdateDisplay();
    char *name=g_igiSaveFilenameBuf;
    do {
        if (*name == '.') {
            done=1;
            *name=0;
        } else if (!*name)
            done=1;
        else
            ++name;
    } while (!done);
    Path_JoinParts(p_30e4f8,g_saveDirectory,s_1f9df8,s_1f9df4,g_igiSaveFilenameBuf,s_1f9dec);
    if (!_access(p_30e4f8,0)) {
        g_igiConfirmDialogCallback=Igievnt_ConfirmSaveOverwrite;
        String_CopyBounded(g_igiPromptPrimaryText,p_343bf4 ? p_343bf4 : g_igiEvntEmptyString,255);
        if (provisional_Igizone_066b80(17))
            return;
        TogglePopup(17);
        return;
    }
    if (!provisional_Save_c_routine_at_0x8f6b0(p_30e4f8,0)) {
        g_igiDialogConfirmCallback=0;
        String_CopyBounded(g_igiDialogPrimaryText,p_343cd4 ? p_343cd4 : s_1f8b5c,255);
        String_CopyBounded(g_igiDialogSecondaryText,s_1f8b60,255);
        if (!provisional_Igizone_066b80(14)) {
            CheckPopup(14);
            if (provisional_Igizone_066b80(14))
                IgiZone_SetStatus(14,0);
            else if (!g_igiMapDragMode && !g_igiListDragMode) {
                SetPopupValue(14,0);
                IgiZone_SetStatus(14,1);
            } else
                IgiPopup_SetPending(14,1);
            provisional_Igizone_066b80(14);
        }
    } else
        Gamemsg_Play(g_igiQuickSaveConfirmSound);
    TogglePopup(12);
}
