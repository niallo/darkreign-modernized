// LP64 override for src/igi_script_bounds.cpp (IgiEvnt_InitMenuButton).
// Uses canonical Zone layout from igizone.h (144-byte stride on LP64).
#include "igizone.h"

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
char *__fastcall String_CopyBounded(char *, const char *, unsigned);
int __fastcall provisional_sub_40dd0(const char *, char *, int, int);
extern const char selectorCondition[];
extern const char selectorFile[];
struct SelectorView { unsigned char width, height; unsigned char unknown02[6]; };
extern SelectorView selectorTable[];

void __fastcall IgiEvnt_InitMenuButton(int index, void *forwarded, const char *name,
                                       int selector, unsigned short x, unsigned short y,
                                       unsigned short extra)
{
    if (selector < 0 || selector >= 4)
        Game_Assert(9973, selectorFile, selectorCondition);
    IgiZone_Init(index, 0, x, y,
        static_cast<unsigned short>(x + selectorTable[selector].width - 1),
        static_cast<unsigned short>(y + selectorTable[selector].height - 1),
        extra, reinterpret_cast<unsigned long>(forwarded));
    zones[index].button.state = 0;
    zones[index].button.selector = selector;
    zones[index].button.active = 1;
    if (!provisional_sub_40dd0(name, zones[index].button.name, 30, 1))
        String_CopyBounded(zones[index].button.name, name, 30);
}
}
