// GOG 2.1.0.46 DKREIGN.EXE RVA 0x307d0, formerly provisional_sub_307d0.
// Proposed semantic bindings and exact operand provenance are in result.json.
// Pinned VC4.2 /Gr: ECX=left, EDX=right; stack=top,bottom; ret 8.
// No strings/assertions or aggregate-field accesses occur in this body.
extern "C" {
extern int g_mapViewX, g_mapViewY;
extern int g_igiMouseX, g_igiMouseY;       // RVA 0x346f58, 0x346f5c
extern int g_igiCapturedZone;              // RVA 0x343cf8
extern unsigned short g_igiScrollSpeed;   // RVA 0x347068
extern unsigned char g_igiScrolledThisTick; // RVA 0x346fa4
void __fastcall MapView_MovePosition(int dx, int dy);
int __fastcall Input_IsScanCodeDown(int scanCode); // RVA 0x25240
void __fastcall IgiZone_RefreshSlider(int zoneId);  // RVA 0xb2790

void __fastcall IgiEvnt_ScrollMap(int left, int right, int top, int bottom)
{
    if (g_igiScrolledThisTick)
        return;
    int previousX = g_mapViewX;
    int previousY = g_mapViewY;
    if (left >= g_igiMouseX)
        MapView_MovePosition(-(int)g_igiScrollSpeed, 0);
    else if (right <= g_igiMouseX)
        MapView_MovePosition(g_igiScrollSpeed, 0);
    if (top >= g_igiMouseY)
        MapView_MovePosition(0, -(int)g_igiScrollSpeed);
    else if (bottom <= g_igiMouseY)
        MapView_MovePosition(0, g_igiScrollSpeed);
    if (!g_igiCapturedZone) {
        if (Input_IsScanCodeDown(0xcb))
            MapView_MovePosition(-(int)g_igiScrollSpeed, 0);
        else if (Input_IsScanCodeDown(0xcd))
            MapView_MovePosition(g_igiScrollSpeed, 0);
        if (Input_IsScanCodeDown(0xc8))
            MapView_MovePosition(0, -(int)g_igiScrollSpeed);
        else if (Input_IsScanCodeDown(0xd0))
            MapView_MovePosition(0, g_igiScrollSpeed);
    }
    if (previousX == g_mapViewX && previousY == g_mapViewY) {
        IgiZone_RefreshSlider(0x53);
        return;
    }
    if (g_igiScrollSpeed > 5) {
        int increasedSpeed = g_igiScrollSpeed + 1;
        g_igiScrollSpeed = (unsigned short)(increasedSpeed < 50 ? increasedSpeed : 50);
    }
    g_igiScrolledThisTick = 1;
}
}
