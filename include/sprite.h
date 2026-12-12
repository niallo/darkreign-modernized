#pragma once

struct Sprite;

extern "C" {
void __fastcall Sprite_Release(Sprite *sprite);
Sprite *__fastcall Sprite_Load(const char *name, int, int);
const char *__fastcall Sprite_GetFilename(const Sprite *sprite);
int __fastcall Sprite_Replace(Sprite *sprite, Sprite *replacement);
}
