#include "anim.h"
#include "game_report.h"
#include "retail_strings.h"
#include "text_reader.h"
#include "tfparse.h"

extern "C" {
extern char text_1e0b40[];
extern char text_1e0b4c[];
extern char text_1e0b58[];
extern char retail_source_path_001e0b5c[];
extern char text_1e0b84[];

unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
Sprite * __fastcall Textfile_LoadSprite(const char *);
int __fastcall AnimType_SetSprite(AnimType *, Sprite *);
}

// Retail RVA 0x5f2e0 (219 B, [0x5f2e0, 0x5f3bb)), queue symbol provisional_sub_5f2e0.
// Source file clue: D:\Dev\Projects\DarkReign\Tfweapon.c, line 0x73b (1851).
extern "C" int __fastcall Tfweapon_ReadSetSprite(TextReader *reader, int consumed, AnimType *anim) {
    char name[64];
    char token[64];

    if (!consumed) {
        if (!Tfparse_ExpectToken(reader, DR_STR(text_1e0b40, "SetSprite"), token)) {
            Tfparse_ReportExpected(reader, DR_STR(text_1e0b4c, "SetSprite"), token);
            return 0;
        }
    }
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, DR_STR(text_1e0b58, ""), name);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }
    if (!AnimType_SetSprite(anim, Textfile_LoadSprite(name))) {
        g_reportFile = DR_STR(retail_source_path_001e0b5c, "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c");
        g_reportLine = 0x73b;
        Game_Report(1, DR_STR(text_1e0b84, "Couldn't add sprite to animation type"));
        return 0;
    }
    return 1;
}
