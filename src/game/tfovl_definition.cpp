#include "dr_types.h"
#include <string.h>
#include "game_error.h"
#include "game_report.h"
#include "tfparse.h"
#include "graph.h"

#include "text_reader.h"

#include "overlay_type.h"

struct AnimType;
extern "C" {
char retail_source_path_001e1308[] = "D:\\Dev\\Projects\\DarkReign\\Tfovl.c";
char retail_source_path_001e13dc[] = "D:\\Dev\\Projects\\DarkReign\\Tfovl.c";
char retail_source_path_001e1424[] = "D:\\Dev\\Projects\\DarkReign\\Tfovl.c";
char retail_source_path_001e14b4[] = "D:\\Dev\\Projects\\DarkReign\\Tfovl.c";
char retail_source_path_001e154c[] = "D:\\Dev\\Projects\\DarkReign\\Tfovl.c";
char g_tfovlShadowExpected[] = "";
char g_tfovlLevelExpected[] = "";
char g_tfovlDefinitionToken[] = "DefineThingType";
char g_tfovlExpectedDefinition[] = "DefineThingType";
char g_tfovlUnknownContext[] = "DefineThingType";
extern OverlayType g_overlayTypes[];
OverlayType *g_overlayCraterBySize[150];
int __fastcall OverlayType_FindIndex(const char *);
OverlayType *__fastcall OverlayType_Allocate();
void __fastcall OverlayType_FreeBitmap(OverlayType *);
void __fastcall OverlayType_Reset(OverlayType *, int);
AnimType *__fastcall AnimType_Find(const char *);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *, char *, int *);
unsigned __fastcall Tfparse_ReadInteger(TextReader *, int *);
unsigned __fastcall Tfparse_ReadToken(TextReader *, char *, int);
unsigned __fastcall Tfparse_ExpectOpenBrace(TextReader *);
int __fastcall provisional_sub_606c0(OverlayType *, TextReader *, int);
int __fastcall provisional_sub_60440(OverlayType *, TextReader *, int);
int __fastcall Textfile_ParseImageSortHeight(TextReader *, int, int *);
int __fastcall Textfile_ParseHitpoints(TextReader *, int, unsigned *, int *);
void __fastcall OverlayType_BuildPreviewBitmap(OverlayType *);
}

static inline int readShadow(OverlayType *type, TextReader *reader) {
    char name[64];
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, g_tfovlShadowExpected, name);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    AnimType *anim = AnimType_Find(name);
    if (!anim) {
        g_reportFile = retail_source_path_001e1308;
        g_reportLine = 264;
        Game_Report(1, "Animation type \"%s\" not previously defined\n", name);
        return 0;
    }
    type->unknown154[1] = (dr_uptr)anim;
    return 1;
}

static inline int readLevel(OverlayType *type, TextReader *reader) {
    char token[64];
    int level;
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &level)) {
        Tfparse_ReportExpected(reader, g_tfovlLevelExpected, token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    type->unknown168[2] = level;
    return 1;
}

static inline int readFlag(OverlayType *type, TextReader *reader, unsigned mask) {
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    type->flags |= mask;
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    return 1;
}

extern "C" int __fastcall Tfovl_ReadOverlayDefinition(TextReader *reader, int haveToken) {
    char token[64], name[64];
    if (!haveToken && !Tfparse_ExpectToken(reader, g_tfovlDefinitionToken, token)) {
        if (!reader->atEnd) Tfparse_ReportExpected(reader, g_tfovlExpectedDefinition, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, "-Overlay Symbol-", name);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    if (!Tfparse_ExpectOpenBrace(reader)) return 0;

    int index = OverlayType_FindIndex(name);
    OverlayType *type;
    if (index == -1) {
        type = OverlayType_Allocate();
        if (!type) {
            g_errorFile = retail_source_path_001e13dc;
            g_errorLine = 410;
            Game_Error(4, "Unable to allocate new overlay type");
        }
    } else {
        g_reportFile = retail_source_path_001e1424;
        g_reportLine = 415;
        Game_Report(4, "Redefining overlay [%s]", name);
        type = &g_overlayTypes[index];
        OverlayType_FreeBitmap(type);
        OverlayType_Reset(type, index);
    }
    strcpy(type->name, name);
    if (!provisional_sub_606c0(type, reader, 0)) return 0;
    while (Tfparse_ReadToken(reader, token, sizeof(token))) {
        if (!_stricmp(token, "SetThingShadowImage")) {
            if (!readShadow(type, reader)) return 0;
        } else if (!_stricmp(token, "SetLevel")) {
            if (!readLevel(type, reader)) return 0;
        } else if (!_stricmp(token, "CanBeMorphedInto")) {
            if (!readFlag(type, reader, 1)) return 0;
        } else if (!_stricmp(token, "TerraformDestroys")) {
            if (!readFlag(type, reader, 2)) return 0;
        } else if (!_stricmp(token, "IsCrater")) {
            int size;
            if (!Tfparse_ReadInteger(reader, &size)) return 0;
            if (size < 0 || size >= 150) {
                g_reportFile = retail_source_path_001e14b4;
                g_reportLine = 482;
                Game_Report(1, "Bad size for crater (Must be 0..%d)", 149);
                return 0;
            }
            g_overlayCraterBySize[size] = type;
        } else if (!memcmp(token, "SetImageSortHeight", sizeof("SetImageSortHeight"))) {
            int height;
            if (!Textfile_ParseImageSortHeight(reader, 1, &height)) return 0;
        } else if (!_stricmp(token, "SetHitpoints")) {
            int other;
            if (!Textfile_ParseHitpoints(reader, 1, &type->passability, &other)) return 0;
        } else if (!memcmp(token, "SetHealthExplosion", sizeof("SetHealthExplosion"))) {
            if (!provisional_sub_60440(type, reader, 1)) return 0;
        } else if (!memcmp(token, "MakesCrater", sizeof("MakesCrater"))) {
            int crater;
            if (!Tfparse_ReadInteger(reader, &crater)) return 0;
            type->flags ^= (type->flags ^ ((unsigned)crater << 3)) & 0x7f8;
        } else if (!memcmp(token, "NoEdit", sizeof("NoEdit"))) {
            if (!Tfparse_ExpectOpenParen(reader)) return 0;
            if (!Tfparse_ExpectCloseParen(reader)) return 0;
            type->flags |= 4;
        } else if (!memcmp(token, "}", sizeof("}"))) {
            OverlayType_BuildPreviewBitmap(type);
            return 1;
        } else {
            g_reportFile = retail_source_path_001e154c;
            g_reportLine = 548;
            Game_Report(1, "Unknown string [%s] while parsing %s function", token, g_tfovlUnknownContext);
            return 0;
        }
    }
    return 0;
}

// Provisional reconstruction of the DefineOvlEffect parser.
extern "C" {
unsigned __fastcall Tfparse_ExpectCloseBrace(TextReader *);
void __cdecl Tfparse_ReportError(TextReader *, const char *, ...);
extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;
void *__fastcall Game_Allocate(unsigned);
void __fastcall Game_FreeSlot(void *);

struct OverlayEffect;
OverlayEffect *__fastcall provisional_sub_163b0(const char *name, int width,
                                               int height, unsigned char *pairs);

// The parser references distinct copies, including for the empty expected labels.
extern const char g_tfovlEffectToken[] = "DefineOvlEffect";
extern const char g_tfovlEffectExpectedToken[] = "DefineOvlEffect";
extern const char g_tfovlEffectExpectedName[] = "";
extern const char g_tfovlEffectExpectedWidth[] = "";
extern const char g_tfovlEffectExpectedHeight[] = "";
extern const char g_tfovlEffectExpectedFirst[] = "";
extern const char g_tfovlEffectExpectedSecond[] = "";
extern const char retail_source_path_001e17ac[] = "D:\\Dev\\Projects\\DarkReign\\Tfovl.c";
extern const char g_tfovlEffectAddError[] = "Unable to add ovl effect";
}

extern "C" int __fastcall provisional_sub_61730(TextReader *reader, int haveToken) {
    int width, height;
    unsigned char *pairs;
    int row, first, second;
    char token[64], name[64];

    if (!haveToken && !Tfparse_ExpectToken(reader, g_tfovlEffectToken, token)) {
        Tfparse_ReportExpected(reader, g_tfovlEffectExpectedToken, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, g_tfovlEffectExpectedName, name);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &width)) {
        Tfparse_ReportExpected(reader, g_tfovlEffectExpectedWidth, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &height)) {
        Tfparse_ReportExpected(reader, g_tfovlEffectExpectedHeight, token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    if (!Tfparse_ExpectOpenBrace(reader)) return 0;

    // The pinned VC4.2 profile passes the low 32 bits of this signed product
    // to the allocator, including when the parsed dimensions overflow it.
    pairs = static_cast<unsigned char *>(Game_Allocate(width * height * 2));
    unsigned char *out = pairs;
    for (row = 0; row < height; ++row) {
        for (int column = 0; column < width; ++column) {
            if (!Tfparse_ReadIntegerToken(reader, token, &first)) {
                Tfparse_ReportExpected(reader, g_tfovlEffectExpectedFirst, token);
                Game_FreeSlot(&pairs);
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, token, &second)) {
                Tfparse_ReportExpected(reader, g_tfovlEffectExpectedSecond, token);
                Game_FreeSlot(&pairs);
                return 0;
            }
            if (first == -1) first = 31;
            *out++ = static_cast<unsigned char>(first);
            *out++ = static_cast<unsigned char>(second);
        }
    }
    if (!Tfparse_ExpectCloseBrace(reader)) return 0;

    if (!provisional_sub_163b0(name, width, height, pairs)) {
        g_tfparseErrorFile = retail_source_path_001e17ac;
        g_tfparseErrorLine = 887;
        Tfparse_ReportError(reader, g_tfovlEffectAddError);
    }
    return 1;
}

// Replayed after the complete tfovl_definition.cpp owner.
struct EffectType;
extern "C" {
EffectType *__fastcall Effects_DefineType(const char *, int, int);
int __fastcall provisional_sub_614e0(TextReader *, int, EffectType *);
int __fastcall provisional_sub_61610(TextReader *, EffectType *);

extern const char g_effectTypeToken[] = "DefineEffectType";
extern const char g_effectTypeExpected[] = "DefineEffectType";
extern const char g_effectTypeExpectedName[] = "";
extern const char g_effectTypeExpectedFirst[] = "";
extern const char g_effectTypeExpectedSecond[] = "";
extern const char g_effectTypeSet[] = "SetEffect";
extern const char g_effectTypeSetOverlay[] = "SetOvlEffect";
extern const char g_effectTypeEnd[] = "}";
extern const char retail_source_path_001e16b8[] = "D:\\Dev\\Projects\\DarkReign\\Tfovl.c";
extern const char g_effectTypeUnexpected[] = "Unexpected function [%s]";
}

extern "C" int __fastcall Tfovl_ParseEffectType(TextReader *reader, int haveToken) {
    EffectType *effect;
    int first, second;
    char token[64], name[64];

    if (!haveToken && !Tfparse_ExpectToken(reader, g_effectTypeToken, token)) {
        Tfparse_ReportExpected(reader, g_effectTypeExpected, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, g_effectTypeExpectedName, name);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &first)) {
        Tfparse_ReportExpected(reader, g_effectTypeExpectedFirst, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &second)) {
        Tfparse_ReportExpected(reader, g_effectTypeExpectedSecond, token);
        return 0;
    }
    effect = Effects_DefineType(name, first, second);
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    if (!Tfparse_ExpectOpenBrace(reader)) return 0;

    while (Tfparse_ReadToken(reader, token, sizeof(token))) {
        if (!memcmp(token, g_effectTypeSet, sizeof(g_effectTypeSet))) {
            if (!provisional_sub_614e0(reader, 1, effect)) return 0;
        } else if (!memcmp(token, g_effectTypeSetOverlay, sizeof(g_effectTypeSetOverlay))) {
            if (!provisional_sub_61610(reader, effect)) return 0;
        } else if (!memcmp(token, g_effectTypeEnd, sizeof(g_effectTypeEnd))) {
            return 1;
        } else {
            g_tfparseErrorFile = retail_source_path_001e16b8;
            g_tfparseErrorLine = 707;
            Tfparse_ReportError(reader, g_effectTypeUnexpected, token);
        }
    }
    return 0;
}

#include <stdlib.h>
#include "sprite.h"

// Layout from src/anim.cpp.
struct AnimSpan;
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
extern const char g_tfovlImageToken[] = "SetThingImage";
extern const char g_tfovlImageExpected[] = "SetThingImage";
extern const char g_tfovlImageExpectedName[] = "";
extern const char retail_source_path_001e128c[] = "D:\\Dev\\Projects\\DarkReign\\Tfovl.c";
extern const char g_tfovlImageUndefined[] = "Animation type \"%s\" not previously defined\n";
int __fastcall Sprite_GetWidth(const Sprite *);
int __fastcall Sprite_GetHeight(const Sprite *);
char *__fastcall String_CopyBounded(char *, const char *, unsigned);
}

extern "C" int __fastcall provisional_sub_606c0(OverlayType *type, TextReader *reader, int haveToken) {
    char extension[_MAX_EXT], stem[_MAX_FNAME], path[_MAX_PATH];
    char token[64], name[64];
    if (!haveToken && !Tfparse_ExpectToken(reader, g_tfovlImageToken, token)) {
        Tfparse_ReportExpected(reader, g_tfovlImageExpected, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, g_tfovlImageExpectedName, name);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    AnimType *anim = AnimType_Find(name);
    if (!anim) {
        g_reportFile = retail_source_path_001e128c;
        g_reportLine = 208;
        Game_Report(1, g_tfovlImageUndefined, name);
        return 0;
    }
    type->unknown154[0] = (dr_uptr)anim;
    type->unknown154[2] = (dr_uptr)anim->sprite;
    type->unknown168[0] = Sprite_GetWidth((Sprite *)(dr_uptr)type->unknown154[2]);
    type->unknown168[1] = Sprite_GetHeight((Sprite *)(dr_uptr)type->unknown154[2]);
    _splitpath(Sprite_GetFilename(anim->sprite), 0, 0, stem, extension);
    _makepath(path, 0, 0, stem, extension);
    String_CopyBounded((char *)type->unknown00, path, sizeof(type->unknown00));
    return 1;
}


struct ExplosionType;
extern "C" {
ExplosionType *__fastcall ExplosionType_Find(const char *);
int __fastcall HealthExplosion_Insert(HealthExplosion **, int, int, ExplosionType *);
char healthKeyword[] = "SetHealthExplosion";
char healthExpectedKeyword[] = "SetHealthExplosion";
char healthExpectedThreshold[] = "";
char healthExpectedType[] = "";
char retail_source_path_001e11dc[] = "D:\\Dev\\Projects\\DarkReign\\Tfovl.c";
char healthMissingType[] = "Explosion type %s not defined\n";
}

extern "C" int __fastcall provisional_sub_60440(OverlayType *type, TextReader *reader, int haveToken) {
    char token[64], name[64];
    int threshold;
    if (!haveToken && !Tfparse_ExpectToken(reader, healthKeyword, token)) {
        if (!reader->atEnd) Tfparse_ReportExpected(reader, healthExpectedKeyword, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &threshold)) {
        Tfparse_ReportExpected(reader, healthExpectedThreshold, token);
        return 0;
    }
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, healthExpectedType, name);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    ExplosionType *explosion = ExplosionType_Find(name);
    if (!explosion) {
        g_reportFile = retail_source_path_001e11dc;
        g_reportLine = 95;
        Game_Report(1, healthMissingType, name);
        return 0;
    }
    return HealthExplosion_Insert(&type->explosions, threshold, 0, explosion) != 0;
}


extern "C" {
extern const char g_setOvlExpectedIndex[] = "";
extern const char g_setOvlExpectedFirst[] = "";
extern const char g_setOvlExpectedSecond[] = "";
extern const char retail_source_path_001e172c[] = "D:\\Dev\\Projects\\DarkReign\\Tfovl.c";
extern const char g_setOvlLimitError[] = "Limit of %d special effects exceeded";
void __fastcall MoveTable_SetEntry(EffectType *, int, int, int, int);
}

extern "C" int __fastcall provisional_sub_61610(TextReader *reader, EffectType *effect) {
    int index, first, second;
    char token[64];

    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &index)) {
        Tfparse_ReportExpected(reader, g_setOvlExpectedIndex, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &first)) {
        Tfparse_ReportExpected(reader, g_setOvlExpectedFirst, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &second)) {
        Tfparse_ReportExpected(reader, g_setOvlExpectedSecond, token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    if (index > 16) {
        g_tfparseErrorFile = retail_source_path_001e172c;
        g_tfparseErrorLine = 802;
        Tfparse_ReportError(reader, g_setOvlLimitError, 16);
    }
    int group = 16 + index / 8;
    int slot = index % 8;
    MoveTable_SetEntry(effect, group, slot, first, second);
    return 1;
}

// Provisional file callback at decoded GOG 2.1.0.46 RVA 0x61960.
// The second fastcall argument is forwarded unchanged to the reader opener.
extern "C" {
TextReader *__fastcall Tfparse_OpenReader(const char *, int);
void __fastcall Tfparse_DestroyReader(TextReader *);
extern const char g_tfovlFileEffectToken[] = "DefineOvlEffect";
extern const char retail_source_path_001e17fc[] = "D:\\Dev\\Projects\\DarkReign\\Tfovl.c";
extern const char g_tfovlFileUnexpected[] = "Unknown string [%s]";
}

extern "C" int __fastcall provisional_sub_61960(const char *path, int fromPack) {
    TextReader *reader;
    char token[64];
    reader = Tfparse_OpenReader(path, fromPack);
    if (!reader) return 0;
    int done = 0;
    while (!done) {
        if (!Tfparse_ReadToken(reader, token, sizeof(token))) break;
        if (!memcmp(token, g_tfovlFileEffectToken, sizeof(g_tfovlFileEffectToken))) {
            if (!provisional_sub_61730(reader, 1)) done = 1;
        } else {
            g_tfparseErrorFile = retail_source_path_001e17fc;
            g_tfparseErrorLine = 917;
            Tfparse_ReportError(reader, g_tfovlFileUnexpected, token, path);
            done = 1;
        }
    }
    Tfparse_DestroyReader(reader);
    return 1;
}

// Independently recovered from decoded GOG DKREIGN.EXE RVA 0x61a10.
// Original name unknown. The callback forwards path/fromPack to OpenReader.
extern "C" {
TextReader *__fastcall Tfparse_OpenReader(const char *, int);
void __fastcall Tfparse_DestroyReader(TextReader *);
extern const char g_61a10MaxToken[] = "SetMaxThingLevels";
extern const char g_61a10MaxExpected[] = "SetMaxThingLevels";
extern const char g_61a10IntegerExpected[] = "";
extern const char g_61a10DefinitionToken[] = "DefineThingType";
extern const char retail_source_path_001e1844[] = "D:\\Dev\\Projects\\DarkReign\\Tfovl.c";
extern const char g_61a10ParseError[] = "Unable to parse DefineThingType";
}

extern "C" int __fastcall provisional_sub_61a10(const char *path, int fromPack) {
    int maximum;
    char token[64], definition[64];
    TextReader *reader;
    int done = 0;
    if (!(reader = Tfparse_OpenReader(path, fromPack))) return 0;
    if (!Tfparse_ExpectToken(reader, g_61a10MaxToken, token)) {
        Tfparse_ReportExpected(reader, g_61a10MaxExpected, token);
    } else if (Tfparse_ExpectOpenParen(reader)) {
        if (!Tfparse_ReadIntegerToken(reader, token, &maximum))
            Tfparse_ReportExpected(reader, g_61a10IntegerExpected, token);
        else
            Tfparse_ExpectCloseParen(reader);
    }
    do {
        if (!Tfparse_ExpectToken(reader, g_61a10DefinitionToken, definition)) {
            done = 1;
        } else if (!Tfovl_ReadOverlayDefinition(reader, 1)) {
            g_tfparseErrorFile = retail_source_path_001e1844;
            g_tfparseErrorLine = 954;
            Tfparse_ReportError(reader, g_61a10ParseError);
        }
    } while (!done);
    Tfparse_DestroyReader(reader);
    return 1;
}

// Provisional entry at decoded GOG 2.1.0.46 RVA 0x60830.
// Original function name is unknown. Keep the source-backed OverlayType layout.
extern "C" {
extern const char g_shadowKeyword[] = "SetThingShadowImage";
extern const char g_shadowExpectedKeyword[] = "SetThingShadowImage";
}
extern "C" int __fastcall provisional_sub_60830(OverlayType *type, TextReader *reader, int haveToken) {
    char token[64], name[64];
    if (!haveToken && !Tfparse_ExpectToken(reader, g_shadowKeyword, token)) {
        Tfparse_ReportExpected(reader, g_shadowExpectedKeyword, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, g_tfovlShadowExpected, name);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    AnimType *anim = AnimType_Find(name);
    if (!anim) {
        g_reportFile = retail_source_path_001e1308;
        g_reportLine = 264;
        Game_Report(1, "Animation type \"%s\" not previously defined\n", name);
        return 0;
    }
    type->unknown154[1] = (dr_uptr)anim;
    return 1;
}
