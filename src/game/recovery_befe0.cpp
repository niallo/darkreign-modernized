// GOG 2.1.0.46 DKREIGN.EXE RVA [0xbefe0, 0xbf122).
// Queue provenance: provisional_sub_befe0. Semantic name; original name unknown.
// Nine ordered special-action registrations; no arguments, plain return.
#include "retail_strings.h"

extern "C" {
extern const char g_igiLabelSpecialMorph[];
extern const char g_igiLabelSpecialRevert[];
extern const char g_igiLabelSpecialPhase[];
extern const char g_igiLabelSpecialUnphase[];
extern const char g_igiLabelSpecialSelfDestruct[];
extern const char g_igiLabelSpecialForm[];
extern const char g_igiLabelSpecialWater[];
extern const char g_igiLabelSpecialPack[];
extern const char g_igiLabelSpecialExit[];
void __fastcall IgiEvnt_InitMenuButton(int, void *, const char *, int,
    unsigned short, unsigned short, unsigned short);
void __fastcall IgiEvnt_OnSpecialMorphButton(int);
void __fastcall IgiEvnt_OnSpecialRevertButton(int);
void __fastcall IgiEvnt_OnSpecialPhaseButton(int);
void __fastcall IgiEvnt_OnSpecialUnphaseButton(int);
void __fastcall IgiEvnt_OnSpecialSelfDestructButton(int);
void __fastcall IgiEvnt_OnSpecialFormButton(int);
void __fastcall IgiEvnt_OnSpecialWaterButton(int);
void __fastcall IgiEvnt_OnSpecialPackButton(int);
void __fastcall IgiEvnt_OnSpecialExitButton(int);
}

extern "C" void __fastcall IgiEvnt_InitSpecialZones(void)
{
    IgiEvnt_InitMenuButton(0x59, (void *)IgiEvnt_OnSpecialMorphButton,
                           DR_STR(g_igiLabelSpecialMorph, "IGI_SPMORP"), 0, 0x1e2, 0x64, 0x100);
    IgiEvnt_InitMenuButton(0x5a, (void *)IgiEvnt_OnSpecialRevertButton,
                           DR_STR(g_igiLabelSpecialRevert, "IGI_SPREVE"), 0, 0x22f, 0x64, 0x100);
    IgiEvnt_InitMenuButton(0x5c, (void *)IgiEvnt_OnSpecialPhaseButton,
                           DR_STR(g_igiLabelSpecialPhase, "IGI_SPPHAS"), 0, 0x1e2, 0x7d, 0x100);
    IgiEvnt_InitMenuButton(0x5d, (void *)IgiEvnt_OnSpecialUnphaseButton,
                           DR_STR(g_igiLabelSpecialUnphase, "IGI_SPUNPH"), 0, 0x22f, 0x7d, 0x100);
    IgiEvnt_InitMenuButton(0x5b, (void *)IgiEvnt_OnSpecialSelfDestructButton,
                           DR_STR(g_igiLabelSpecialSelfDestruct, "IGI_SPSELF"), 1, 0x1f8, 0x96, 0x100);
    IgiEvnt_InitMenuButton(0x5e, (void *)IgiEvnt_OnSpecialFormButton,
                           DR_STR(g_igiLabelSpecialForm, "IGI_SPFORM"), 1, 0x1f8, 0xaf, 0x100);
    IgiEvnt_InitMenuButton(0x5f, (void *)IgiEvnt_OnSpecialWaterButton,
                           DR_STR(g_igiLabelSpecialWater, "IGI_SPWATE"), 1, 0x1f8, 0xfa, 0x100);
    IgiEvnt_InitMenuButton(0x60, (void *)IgiEvnt_OnSpecialPackButton,
                           DR_STR(g_igiLabelSpecialPack, "IGI_SPPACK"), 1, 0x1f8, 0x113, 0x100);
    IgiEvnt_InitMenuButton(0x61, (void *)IgiEvnt_OnSpecialExitButton,
                           DR_STR(g_igiLabelSpecialExit, "IGI_SPEXIT"), 1, 0x1f8, 0x12c, 0x100);

}
