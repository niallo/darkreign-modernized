#pragma once

extern "C" {
int __fastcall Engine_LockBackBuffer();
int __fastcall Engine_UnlockBackBuffer();
unsigned char *__fastcall Engine_GetBackBufferPixels();
int __fastcall Engine_GetBackBufferPitch();
int __fastcall Engine_GetBackBufferHeight();
const char *__fastcall Engine_GraphicsErrorText(int error);

void __fastcall Video_ClearPrimarySurface();
void __fastcall Video_ClearDrawingSurface();
void __fastcall Video_ClearBackSurface();
}
