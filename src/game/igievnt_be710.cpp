// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xbe710, 0xbec12) (1282 bytes).
// Provisional Igievnt.c menu/options zone initialization routine.
// Original function name, slider helper name, and unclassified zone fields remain provisional.
#include "retail_strings.h"

struct ZoneButtonData {
    int state;
    int selector;
    char name[32];
    int active;
};

struct ZoneSliderData {
    unsigned char f00;
    unsigned char f01;
    unsigned char pad02[2];
    unsigned short maxVal;
    unsigned short curVal;
    unsigned char pad08[4];
    unsigned short pos;
    unsigned short width;
    void (__fastcall *callback)(unsigned short);
};

struct ZoneView {
    int id;
    int secondId;
    int type;
    unsigned char unknown0c[24];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_0[12];
    union {
        int popupValue;
        ZoneButtonData btn;
        ZoneSliderData slider;
        unsigned char raw[88];
    } u;
#else
    union {
        int popupValue;
        ZoneButtonData btn;
        ZoneSliderData slider;
        unsigned char raw[80];
    } u;
#endif
};

extern "C" {
extern ZoneView zones[98];
extern char g_igiSaveFilenameBuf[];
extern int g_tacticsDigitalVolume;
extern int g_gameSpeed;
extern short g_tacticsScrollSpeed;

extern char g_igiStdBtnTypeCond[];
extern char g_igiEvntAssertFile[];
extern char g_igiSaveExtension[];
extern char g_igiLabelLoad[];
extern char g_igiLabelSave[];
extern char g_igiLabelDelete[];
extern char g_igiLabelPopup[];
extern char g_igiLabelObjectives[];
extern char g_igiLabelRestart[];
extern char g_igiLabelRelinquish[];
extern char g_igiLabelSurrender[];
extern char g_igiLabelExit[];

void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall IgiZone_Invalidate(int);
unsigned short __fastcall Sound_GetCdVolume(void);
unsigned char __fastcall Sound_HasDigital(void);
unsigned char __fastcall Sound_HasRedbook(void);
void __fastcall IgiZone_Init(int, int, unsigned short, unsigned short,
                             unsigned short, unsigned short, unsigned short, void *);
void __fastcall IgiZone_SetVisible(int, int);
void __fastcall IgiZone_AttachToPopup(int, int);
void __fastcall IgiZone_SetSliderValue(int, unsigned short, unsigned char);
void __fastcall IgiEvnt_InitMenuButton(int, void *, const char *, int,
                                      unsigned short, unsigned short, unsigned short);
void __fastcall IgiEvnt_InitEditBox(int, void *, unsigned short, unsigned short,
                        unsigned short, unsigned short, unsigned short, unsigned short,
                        char *, int, const char *, unsigned short, int, unsigned short);
void __fastcall IgiEvnt_InitSlider(int, void *, void *, unsigned char,
                        unsigned short, unsigned short, unsigned short, unsigned short,
                        unsigned short, unsigned short, unsigned char, unsigned short);
int __fastcall NetSession_IsActive(void);

void __fastcall IgiEvnt_ApplyDigitalVol(unsigned short);
void __fastcall IgiEvnt_ApplyCdVol(unsigned short);
void __fastcall IgiEvnt_ApplyGameSpeed(unsigned short);
void __fastcall IgiEvnt_ApplyScrollSpeed(unsigned short);

void __fastcall IgiEvnt_OnSavePopupZone(int);
void __fastcall IgiEvnt_OnLoadButton(int);
void __fastcall IgiEvnt_OnSaveButton(int);
void __fastcall IgiEvnt_OnDeleteButton(int);
void __fastcall IgiEvnt_OnSaveFilenameEdit(int);
void __fastcall IgiEvnt_OnSaveListZone(int);
void __fastcall IgiEvnt_OnSaveScrollUp(int);
void __fastcall IgiEvnt_OnSaveScrollDown(int);
void __fastcall IgiEvnt_OnPopupMenuButton(int);
void __fastcall IgiEvnt_OnDigitalVolZone(int);
void __fastcall IgiEvnt_OnCdVolZone(int);
void __fastcall IgiEvnt_OnGameSpeedZone(int);
void __fastcall IgiEvnt_OnScrollSpeedZone(int);
void __fastcall IgiEvnt_OnObjectivesButton(int);
void __fastcall IgiEvnt_OnRestartButton(int);
void __fastcall IgiEvnt_OnRelinquishButton(int);
void __fastcall IgiEvnt_OnSurrenderButton(int);
void __fastcall IgiEvnt_OnExitButton(int);
}

static inline void InitSliderInline(int zd, void (__fastcall *eventCb)(int),
                                    void (__fastcall *sliderCb)(unsigned short),
                                    unsigned char flag01, unsigned short x, unsigned short y,
                                    unsigned short w, unsigned short h,
                                    unsigned short maxVal, unsigned short initVal,
                                    unsigned char notify, unsigned short value)
{
    IgiZone_Init(zd, 2, x, y, (unsigned short)(x + w - 1), (unsigned short)(y + h - 1),
                 value, (void *)eventCb);
    zones[zd].u.slider.f00 = 0;
    zones[zd].u.slider.f01 = flag01;
    zones[zd].u.slider.callback = sliderCb;
    zones[zd].u.slider.maxVal = maxVal;
    zones[zd].u.slider.curVal = 0;
    zones[zd].u.slider.pos = 0;
    zones[zd].u.slider.width = w;
    IgiZone_SetSliderValue(zd, initVal, notify);
}

static inline void SetStdBtnActive(int zd, int active)
{
    if (zones[zd].type != 0)
        DR_ASSERT_AT(1447, g_igiEvntAssertFile, g_igiStdBtnTypeCond, "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    if (zones[zd].u.btn.active != active) {
        zones[zd].u.btn.active = active;
        IgiZone_Invalidate(zd);
    }
}

extern "C" void __fastcall IgiEvnt_InitMenuZones(void)
{
    // Save/load popup panel (zone 12) and its child controls (zones 5..11)
    IgiZone_Init(12, 3, 0x140, 0x40, 0x1bc, 0x157, 0x1fe, (void *)IgiEvnt_OnSavePopupZone);
    zones[12].u.popupValue = 0;
    IgiZone_SetVisible(12, 0);

    IgiEvnt_InitEditBox(8, (void *)IgiEvnt_OnSaveFilenameEdit, 0x14a, 0x4a, 0x6b, 0x12, 2, 2,
            g_igiSaveFilenameBuf, 0xff, DR_STR(g_igiSaveExtension, "dark"), 11, 1, 0x1fe);

    IgiZone_Init(9, 5, 0x14a, 0x62, 0x1b4, 0xe4, 0x1fe, (void *)IgiEvnt_OnSaveListZone);
    zones[9].u.popupValue = 0;

    IgiZone_Init(10, 0, 0x168, 0xea, 0x17d, 0xff, 0x1fe, (void *)IgiEvnt_OnSaveScrollUp);
    zones[10].u.btn.state = 0;
    zones[10].u.btn.selector = 3;
    zones[10].u.btn.active = 1;

    IgiZone_Init(11, 0, 0x17e, 0xea, 0x193, 0xff, 0x1fe, (void *)IgiEvnt_OnSaveScrollDown);
    zones[11].u.btn.state = 0;
    zones[11].u.btn.selector = 3;
    zones[11].u.btn.active = 1;

    IgiEvnt_InitMenuButton(5, (void *)IgiEvnt_OnLoadButton, DR_STR(g_igiLabelLoad, "IGI_MELOAD"), 1, 0x14a, 0x103, 0x1fe);
    IgiEvnt_InitMenuButton(6, (void *)IgiEvnt_OnSaveButton, DR_STR(g_igiLabelSave, "IGI_MESAVE"), 1, 0x14a, 0x11c, 0x1fe);
    IgiEvnt_InitMenuButton(7, (void *)IgiEvnt_OnDeleteButton, DR_STR(g_igiLabelDelete, "IGI_MEDELE"), 1, 0x14a, 0x135, 0x1fe);

    IgiZone_AttachToPopup(5, 12);
    IgiZone_AttachToPopup(6, 12);
    IgiZone_AttachToPopup(7, 12);
    IgiZone_AttachToPopup(8, 12);
    IgiZone_AttachToPopup(9, 12);
    IgiZone_AttachToPopup(10, 12);
    IgiZone_AttachToPopup(11, 12);

    // Main in-game menu buttons (zones 0x4f, 0x54..0x58)
    IgiEvnt_InitMenuButton(0x4f, (void *)IgiEvnt_OnPopupMenuButton, DR_STR(g_igiLabelPopup, "IGI_MEPOPU"), 2, 0x1df, 0xcd, 0x80);
    IgiEvnt_InitMenuButton(0x54, (void *)IgiEvnt_OnObjectivesButton, DR_STR(g_igiLabelObjectives, "IGI_MEOBJE"), 2, 0x1df, 0xe7, 0x80);
    IgiEvnt_InitMenuButton(0x55, (void *)IgiEvnt_OnRestartButton, DR_STR(g_igiLabelRestart, "IGI_MESTAR"), 2, 0x1df, 0x101, 0x80);
    IgiEvnt_InitMenuButton(0x56, (void *)IgiEvnt_OnRelinquishButton, DR_STR(g_igiLabelRelinquish, "IGI_MERELI"), 2, 0x1df, 0x101, 0x80);
    IgiEvnt_InitMenuButton(0x57, (void *)IgiEvnt_OnSurrenderButton, DR_STR(g_igiLabelSurrender, "IGI_MESURR"), 2, 0x1df, 0x11b, 0x80);
    IgiEvnt_InitMenuButton(0x58, (void *)IgiEvnt_OnExitButton, DR_STR(g_igiLabelExit, "IGI_MEEXIT"), 2, 0x1df, 0x135, 0x80);

    // Network-dependent button availability
    SetStdBtnActive(0x4f, !NetSession_IsActive());
    IgiZone_SetVisible(0x55, !NetSession_IsActive());
    IgiZone_SetVisible(0x56, NetSession_IsActive());

    // Options sliders (zones 0x50..0x53)
    InitSliderInline(0x50, IgiEvnt_OnDigitalVolZone, IgiEvnt_ApplyDigitalVol, 1, 0x210, 0x69, 0x67, 0x0f,
                     0x7f, (unsigned short)g_tacticsDigitalVolume, 1, 0x80);
    IgiZone_SetVisible(0x50, Sound_HasDigital());

    InitSliderInline(0x51, IgiEvnt_OnCdVolZone, IgiEvnt_ApplyCdVol, 1, 0x210, 0x81, 0x67, 0x0f,
                     0x7f, Sound_GetCdVolume(), 0, 0x80);
    IgiZone_SetVisible(0x51, Sound_HasRedbook());

    InitSliderInline(0x52, IgiEvnt_OnGameSpeedZone, IgiEvnt_ApplyGameSpeed, 0, 0x210, 0x97, 0x67, 0x0f,
                     0x3c, (unsigned short)g_gameSpeed, 0, 0x80);

    IgiEvnt_InitSlider(0x53, (void *)IgiEvnt_OnScrollSpeedZone, (void *)IgiEvnt_ApplyScrollSpeed, 1, 0x210, 0xb1, 0x67, 0x0f,
            0x32, (unsigned short)g_tacticsScrollSpeed, 1, 0x80);
}
