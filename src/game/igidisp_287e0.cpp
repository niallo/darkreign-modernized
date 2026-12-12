// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x287e0, 0x287f5) (21 bytes).
// Proposed semantic name; queue symbol sub_287e0 (Igidisp unit).
// Marks all active IGI zones dirty, flags the mode panel and backdrop for
// redraw, and returns 1.

extern "C" {
void __fastcall IgiZone_MarkAllActiveDirty(); // RVA 0x66c60
extern unsigned char g_igiModePanelDirty;     // RVA 0x346f90
extern unsigned char g_igiBackdropDirty;      // RVA 0x346f91
}

extern "C" int __fastcall IgiDisp_MarkPanelsDirty() {
    IgiZone_MarkAllActiveDirty();
    g_igiModePanelDirty = 1;
    g_igiBackdropDirty = 1;
    return 1;
}
