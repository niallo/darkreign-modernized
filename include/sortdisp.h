#pragma once

struct Sprite;

struct SortDisplayElement {
    unsigned palette : 6;
    unsigned frame : 10;
    unsigned direction : 8;
    unsigned field0Bit24 : 1;
    unsigned layer : 6;
    unsigned field0Bit31 : 1;
    unsigned field4Low : 6;
    unsigned state : 4;
    unsigned field4High : 22;
    unsigned field08;
    unsigned y;
    Sprite *sprite;
    SortDisplayElement *drawNext, *drawPrevious;
    SortDisplayElement *next, *previous;
};

extern "C" {
void __fastcall SortDisplay_SetPalette(SortDisplayElement *element, unsigned palette);
void __fastcall SortDisplay_SetFrame(SortDisplayElement *element, unsigned frame);
void __fastcall SortDisplay_SetDirection(SortDisplayElement *element, unsigned direction);
void __fastcall SortDisplay_SetState(SortDisplayElement *element, unsigned state);
void __fastcall SortDisplay_SetLayer(SortDisplayElement *element, int layer);
}
