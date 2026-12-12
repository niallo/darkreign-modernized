// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x983f0, 0x98456) (102 bytes).
// Separated from src/anim.cpp to preserve VC4.2 byte-exactness of all 13
// existing anchors in src/anim.cpp (adding AnimType_Link to src/anim.cpp
// perturbed AnimType_Reset, AnimTypes_Clear, and AnimIterator_Advance).
#include "anim.h"

struct AnimType {
    char name[64];
    int index;
    Sprite *sprite;
    AnimSpan *firstSpan;
    AnimSpan *lastSpan;
    AnimType *nextType;
    unsigned char looping;
    AnimType *next;
};

extern "C" {
unsigned __cdecl Game_Error(int category, const char *format, ...);
extern const char *g_errorFile;
extern int g_errorLine;
extern const char animLinkFile[] = "D:\\Dev\\Projects\\DarkReign\\Anim.c";
extern const char animLinkFormat[] = "Cannot Link an animation type twice, in %s";
}

extern "C" int __fastcall AnimType_Link(AnimType *type, AnimType *linkedType) {
    if (type->nextType) {
        g_errorFile = animLinkFile;
        g_errorLine = 177;
        Game_Error(4, animLinkFormat, type->name);
    }

    type->nextType = linkedType;
    if (linkedType == type) {
        type->looping = 1;
    }

    AnimType *cursor = linkedType;
    while (!type->looping && cursor) {
        if (cursor->looping) {
            type->looping = 1;
        }
        cursor = cursor->nextType;
    }

    return 1;
}
