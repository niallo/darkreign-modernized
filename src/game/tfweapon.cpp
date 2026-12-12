#include <string.h>
#include "anim.h"
#include "game_report.h"
#include "tfparse.h"

#include "text_reader.h"

// Keep each keyword and diagnostic string copy at its own COFF symbol.
extern "C" {
char text_1e09c4[] = "";
char text_1e09c8[] = "";
char retail_source_path_001e09cc[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e09f4[] = "Couldn't add frame to animation type\n";
char text_1e0a98[] = "";
char retail_source_path_001e0a9c[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0ac4[] = "Animation type \"%s\" not previously defined\n";
char retail_source_path_001e0af0[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0b18[] = "Couldn't add link to animation type\n";
char text_1e0b40[] = "SetSprite";
char text_1e0b4c[] = "SetSprite";
char text_1e0b58[] = "";
char retail_source_path_001e0b5c[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0b84[] = "Couldn't add sprite to animation type";
char text_1e0bac[] = "DefineAnimationType";
char text_1e0bc0[] = "DefineAnimationType";
char text_1e0bd4[] = "";
char retail_source_path_001e0bd8[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0c00[] = "Couldn't allocate animation type for %s\n";
char retail_source_path_001e0c2c[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0c54[] = "DefineAnimationType";
char text_1e0c68[] = "Link";
char text_1e0c70[] = "Frame";
char text_1e0c78[] = "Expected %s or %s in %s(%s) but found %s\n";
char text_1e0ca4[] = "Frame";
char text_1e0cac[] = "Frames";
char text_1e0cb4[] = "Link";
char text_1e0cbc[] = "}";
char retail_source_path_001e0cc0[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0ce8[] = "DefineAnimationType";
char text_1e0cfc[] = "Link";
char text_1e0d04[] = "Frame";
char text_1e0d0c[] = "Expected %s or %s in %s(%s) but found %s\n";
unsigned __fastcall Tfparse_ReadToken(TextReader *, char *, int);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *, char *, int *);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
unsigned __fastcall Tfparse_ExpectOpenBrace(TextReader *);
unsigned __fastcall Tfparse_ExpectCloseBrace(TextReader *);
AnimType * __fastcall AnimType_Find(const char *);
AnimType * __fastcall AnimType_Create(const char *);
void __fastcall AnimType_Reset(AnimType *);
Sprite * __fastcall Textfile_LoadSprite(const char *);
int __fastcall AnimType_SetSprite(AnimType *, Sprite *);
int __fastcall AnimType_AppendFrames(AnimType *, int, int, int);
int __fastcall AnimType_Link(AnimType *, AnimType *);
int __fastcall provisional_sub_5f090(TextReader *, int, AnimType *);
}

static inline int readSprite(TextReader *reader, AnimType *anim) {
    char token[64], name[64];
    if (!Tfparse_ExpectToken(reader, text_1e0b40, token)) {
        Tfparse_ReportExpected(reader, text_1e0b4c, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, text_1e0b58, name);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    if (AnimType_SetSprite(anim, Textfile_LoadSprite(name))) return 1;
    g_reportFile = retail_source_path_001e0b5c;
    g_reportLine = 0x73b;
    Game_Report(1, text_1e0b84);
    return 0;
}

static inline int readFrame(TextReader *reader, AnimType *anim) {
    char token[64];
    int frame, duration;
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &frame)) {
        Tfparse_ReportExpected(reader, text_1e09c4, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &duration)) {
        Tfparse_ReportExpected(reader, text_1e09c8, token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    if (AnimType_AppendFrames(anim, frame, frame, duration)) return 1;
    g_reportFile = retail_source_path_001e09cc;
    g_reportLine = 0x6a0;
    Game_Report(1, text_1e09f4);
    return 0;
}

static inline int readLink(TextReader *reader, AnimType *anim) {
    char name[64];
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, text_1e0a98, name);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    AnimType *other = AnimType_Find(name);
    if (!other) {
        g_reportFile = retail_source_path_001e0a9c;
        g_reportLine = 0x707;
        Game_Report(1, text_1e0ac4, name);
        return 0;
    }
    if (AnimType_Link(anim, other)) return 1;
    g_reportFile = retail_source_path_001e0af0;
    g_reportLine = 0x70d;
    Game_Report(1, text_1e0b18);
    return 0;
}

extern "C" int __fastcall provisional_sub_5f3c0(TextReader *reader, int consumed) {
    char token[64], name[64];
    if (!consumed && !Tfparse_ExpectToken(reader, text_1e0bac, token)) {
        if (!reader->atEnd) Tfparse_ReportExpected(reader, text_1e0bc0, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, text_1e0bd4, name);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    if (!Tfparse_ExpectOpenBrace(reader)) return 0;
    AnimType *anim = AnimType_Find(name);
    if (anim) AnimType_Reset(anim);
    else if (!(anim = AnimType_Create(name))) {
        g_reportFile = retail_source_path_001e0bd8;
        g_reportLine = 0x774;
        Game_Report(1, text_1e0c00, name);
        return 0;
    }
    if (!readSprite(reader, anim)) return 0;
    for (;;) {
        if (!Tfparse_ReadToken(reader, token, sizeof(token))) {
            g_reportFile = retail_source_path_001e0c2c;
            g_reportLine = 0x782;
            Game_Report(1, text_1e0c78, text_1e0c70, text_1e0c68, text_1e0c54, name, token);
            return 0;
        }
        if (!memcmp(token, text_1e0ca4, 6)) {
            if (!readFrame(reader, anim)) return 0;
        } else if (!memcmp(token, text_1e0cac, 7)) {
            if (!provisional_sub_5f090(reader, 1, anim)) return 0;
        } else if (!memcmp(token, text_1e0cb4, 5)) {
            if (!readLink(reader, anim)) return 0;
            return Tfparse_ExpectCloseBrace(reader) != 0;
        } else if (!memcmp(token, text_1e0cbc, 2)) {
            return 1;
        } else {
            g_reportFile = retail_source_path_001e0cc0;
            g_reportLine = 0x7a0;
            Game_Report(1, text_1e0d0c, text_1e0d04, text_1e0cfc, text_1e0ce8, name, token);
            return 0;
        }
    }
}

#include "explosion.h"

extern "C" {
char text_1e0840[] = "DefineExplosionType";
char text_1e0854[] = "DefineExplosionType";
char text_1e0868[] = "";
char retail_source_path_001e086c[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0894[] = "Couldn't allocate explosion type for %s\n";
char retail_source_path_001e08c0[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e08e8[] = "DefineExplosionType";
char text_1e08fc[] = "PlayAnimation";
char text_1e090c[] = "Expected %s in %s(%s) but found %s\n";
char text_1e0930[] = "PlayAnimation";
char text_1e0940[] = "}";
char retail_source_path_001e0944[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e096c[] = "DefineExplosionType";
char text_1e0980[] = "PlayAnimation";
char text_1e0990[] = "Expected %s in %s(%s) but found %s\n";

void __fastcall provisional_Tfparse_04a2b0(TextReader *);
ExplosionType *__fastcall ExplosionType_Find(const char *);
ExplosionType *__fastcall ExplosionType_Create(const char *);
void __fastcall WeaponList_ClearSlots(ExplosionType *);
int __fastcall provisional_sub_5eb90(TextReader *, int, ExplosionType *);
}

extern "C" int __fastcall provisional_sub_5ed70(TextReader *reader, int consumed) {
    char name[64], token[64];
    if (!consumed && !Tfparse_ExpectToken(reader, text_1e0840, token)) {
        if (!reader->atEnd)
            Tfparse_ReportExpected(reader, text_1e0854, token);
        provisional_Tfparse_04a2b0(reader);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, text_1e0868, name);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    if (!Tfparse_ExpectOpenBrace(reader)) return 0;
    ExplosionType *type = ExplosionType_Find(name);
    if (type) WeaponList_ClearSlots(type);
    else if (!(type = ExplosionType_Create(name))) {
        g_reportFile = retail_source_path_001e086c;
        g_reportLine = 0x654;
        Game_Report(1, text_1e0894, name);
        return 0;
    }
    for (;;) {
        if (!Tfparse_ReadToken(reader, token, sizeof(token))) {
            g_reportFile = retail_source_path_001e08c0;
            g_reportLine = 0x65e;
            Game_Report(1, text_1e090c, text_1e08fc, text_1e08e8, name, token);
            return 0;
        }
        if (!memcmp(token, text_1e0930, sizeof(text_1e0930))) {
            if (!provisional_sub_5eb90(reader, 1, type)) return 0;
        } else if (!memcmp(token, text_1e0940, sizeof(text_1e0940))) {
            return 1;
        } else {
            g_reportFile = retail_source_path_001e0944;
            g_reportLine = 0x66f;
            Game_Report(1, text_1e0990, text_1e0980, text_1e096c, name, token);
            return 0;
        }
    }
}

#include "part_type.h"

extern "C" {
unsigned __fastcall Tfparse_ExpectKeyword(TextReader *, int, const char *);

char text_1df750[] = "SetMovement";
char text_1df75c[] = "";
char text_1df760[] = "LINEAR";
char text_1df768[] = "HOMING";
char text_1df770[] = "VORTEX";
char text_1df778[] = "WAVE";
char text_1df780[] = "SHREDDER";
char text_1df78c[] = "SELFDESTRUCT";
char retail_source_path_001df79c[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1df7c4[] = "DefineWeapon";
char text_1df7d4[] = "SELFDESTRUCT";
char text_1df7e4[] = "SHREDDER";
char text_1df7f0[] = "WAVE";
char text_1df7f8[] = "VORTEX";
char text_1df800[] = "HOMING";
char text_1df808[] = "LINEAR";
char text_1df810[] = "Expected %s, %s, %s, %s, %s or %s in %s(%s)";
}

extern "C" unsigned __fastcall tfweapon_movement_5c210(
    TextReader *reader, int keywordRead, WeaponDefinition *weapon) {
    char movement[64];
    if (!Tfparse_ExpectKeyword(reader, keywordRead, text_1df750)) return 0;
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadStringToken(reader, movement, sizeof(movement))) {
        Tfparse_ReportExpected(reader, text_1df75c, movement);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;

    if (!_stricmp(movement, text_1df760)) {
        weapon->mode = 0;
        return 1;
    }
    if (!_stricmp(movement, text_1df768)) {
        weapon->mode = 1;
        return 1;
    }
    if (!_stricmp(movement, text_1df770)) {
        weapon->mode = 2;
        return 1;
    }
    if (!_stricmp(movement, text_1df778)) {
        weapon->mode = 3;
        return 1;
    }
    if (!_stricmp(movement, text_1df780)) {
        weapon->mode = 4;
        return 1;
    }
    if (!_stricmp(movement, text_1df78c)) {
        weapon->mode = 5;
        return 1;
    }

    g_reportFile = retail_source_path_001df79c;
    g_reportLine = 383;
    Game_Report(1, text_1df810, text_1df808, text_1df800, text_1df7f8,
                text_1df7f0, text_1df7e4, text_1df7d4, text_1df7c4,
                reinterpret_cast<const char *>(weapon));
    return 0;
}

// Build in the same translation unit as the recovered dispatcher.

extern "C" {
char text_1e0a1c[] = "Frame";
char text_1e0a24[] = "Frame";
char text_1e0a2c[] = "";
char text_1e0a30[] = "";
char text_1e0a34[] = "";
char retail_source_path_001e0a38[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0a60[] = "Couldn't add frame to animation type\n";
}

extern "C" int __fastcall provisional_sub_5f090(TextReader *reader, int consumed, AnimType *anim) {
    char token[64];
    int first, last, duration;
    if (!consumed && !Tfparse_ExpectToken(reader, text_1e0a1c, token)) {
        Tfparse_ReportExpected(reader, text_1e0a24, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &first)) {
        Tfparse_ReportExpected(reader, text_1e0a2c, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &last)) {
        Tfparse_ReportExpected(reader, text_1e0a30, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &duration)) {
        Tfparse_ReportExpected(reader, text_1e0a34, token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    if (!AnimType_AppendFrames(anim, first, last, duration)) {
        g_reportFile = retail_source_path_001e0a38;
        g_reportLine = 1753;
        Game_Report(1, text_1e0a60);
        return 0;
    }
    return 1;
}

// Provisional callback; original function name unknown. See recovery-notes.json.
extern "C" {
TextReader *__fastcall Tfparse_OpenReader(const char *, int);
void __fastcall Tfparse_DestroyReader(TextReader *);
char text_1e0d38[] = "DefineAnimationType";
char text_1e0d4c[] = "DefineExplosionType";
char retail_source_path_001e0d60[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0d88[] = "DefineExplosionType";
char text_1e0d9c[] = "DefineAnimationType";
char text_1e0db0[] = "[TFWEAPON] Expected %s or %s but found %s\n";
}

extern "C" int __fastcall provisional_sub_5f910(const char *path, int fromPack) {
    char token[64];
    TextReader *reader = Tfparse_OpenReader(path, fromPack);
    if (!reader) return 0;
    while (Tfparse_ReadToken(reader, token, sizeof(token))) {
        if (!memcmp(token, text_1e0d38, 20)) {
            if (!provisional_sub_5f3c0(reader, 1)) break;
        } else if (!memcmp(token, text_1e0d4c, 20)) {
            if (!provisional_sub_5ed70(reader, 1)) break;
        } else {
            g_reportFile = retail_source_path_001e0d60;
            g_reportLine = 0x7c6;
            Game_Report(1, text_1e0db0, text_1e0d9c, text_1e0d88, token);
            break;
        }
    }
    Tfparse_DestroyReader(reader);
    return 1;
}

// GOG 2.1.0.46 decoded RVA 0x5f850; original function name unknown.
// Tfweapon.c attribution follows the diagnostic source-path operand.
extern "C" {
}
extern "C" int __fastcall provisional_sub_5f850(TextReader *reader) {
    char token[64];
    while (Tfparse_ReadToken(reader, token, sizeof(token))) {
        if (!memcmp(token, text_1e0d38, sizeof(text_1e0d38))) {
            if (!provisional_sub_5f3c0(reader, 1)) return 0;
        } else if (!memcmp(token, text_1e0d4c, sizeof(text_1e0d4c))) {
            if (!provisional_sub_5ed70(reader, 1)) return 0;
        } else {
            g_reportFile = retail_source_path_001e0d60;
            g_reportLine = 0x7c6;
            Game_Report(1, text_1e0db0, text_1e0d9c, text_1e0d88, token);
            return 0;
        }
    }
    return 1;
}

// Standalone frame parser. Original function name is not established.
extern "C" {
char text_1e09b4[] = "Frame";
char text_1e09bc[] = "Frame";
}
extern "C" int __fastcall provisional_sub_5ef80(TextReader *reader, int consumed, AnimType *anim) {
    char token[64];
    int frame, duration;
    if (!consumed && !Tfparse_ExpectToken(reader, text_1e09b4, token)) {
        Tfparse_ReportExpected(reader, text_1e09bc, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &frame)) {
        Tfparse_ReportExpected(reader, text_1e09c4, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &duration)) {
        Tfparse_ReportExpected(reader, text_1e09c8, token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    if (!AnimType_AppendFrames(anim, frame, frame, duration)) {
        g_reportFile = retail_source_path_001e09cc;
        g_reportLine = 0x6a0;
        Game_Report(1, text_1e09f4);
        return 0;
    }
    return 1;
}

// Independent entry reconstruction from the decoded GOG span. Original name unknown.
extern "C" {
char text_1e0a88[] = "Link";
char text_1e0a90[] = "Link";
}
extern "C" int __fastcall provisional_sub_5f1d0(TextReader *reader, int consumed, AnimType *anim) {
    char token[64], name[64];
    if (!consumed && !Tfparse_ExpectToken(reader, text_1e0a88, token)) {
        Tfparse_ReportExpected(reader, text_1e0a90, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, text_1e0a98, name);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    AnimType *other = AnimType_Find(name);
    if (!other) {
        g_reportFile = retail_source_path_001e0a9c;
        g_reportLine = 0x707;
        Game_Report(1, text_1e0ac4, name);
        return 0;
    }
    if (!AnimType_Link(anim, other)) {
        g_reportFile = retail_source_path_001e0af0;
        g_reportLine = 0x70d;
        Game_Report(1, text_1e0b18);
        return 0;
    }
    return 1;
}
