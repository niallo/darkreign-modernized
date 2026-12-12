#pragma once
extern "C" {
// Shared palette pointer storage, GOG 2.1.0.46 DKREIGN.EXE RVA 0x212d38.
extern unsigned char *g_tacticsPalette;
void __fastcall Ui_DrawBeveledRect(int left, int top, int right, int bottom,
                                 int style, int fillInterior);
void __fastcall Ui_DrawLayeredFrame(int left, int top, int right, int bottom,
                                  int fillInterior, int outerOutline);
}
