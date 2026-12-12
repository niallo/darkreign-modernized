// GOG 2.1.0.46 DKREIGN.EXE. Names describe observed operations;
// they do not establish original source identifiers.
#include "tfparse.h"
#include "overlay_type.h"
#include "game_report.h"
#include "retail_strings.h"
#include <stdarg.h>
#include <stdio.h>

struct AnimType;
// Layout reused from gamemsg_create_definition.cpp; only initialized fields
// are named here. Uninitialized string tails and alignment bytes stay intact.
struct MessageSound;
struct MessageBlip;
struct MessageDefinition {
    char name[64];
    int timingMode;
    MessageSound *sounds;
    unsigned char queueSound;
    int soundType;
    unsigned char useMultilingualString;
    MessageBlip *blip;
    char text[256];
    int delay;
    unsigned lastPlayedTime;
    MessageDefinition *next;
};
extern "C" {
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
AnimType *__fastcall AnimType_Find(const char *);
void *__fastcall Game_Allocate(unsigned);
extern MessageDefinition *g_gamemsgDefinitions;
extern char text_1df688[], retail_source_path_001df68c[], text_1df6b4[];
extern char g_overlayMorphKeyword[], g_overlayMorphExpected[];
extern char g_overlayTerraformKeyword[], g_overlayTerraformExpected[];
extern char retail_source_path_001e18fc[], retail_source_path_001e1920[], retail_source_path_001e1944[];
extern char retail_report_wrapper_formatting_interval_002352b8[];

// RVA 0x5c010, queue provisional_sub_5c010; Tfweapon.c line 281.
AnimType *__fastcall Tfweapon_ReadAnimation(TextReader *reader, char *token, int capacity) {
    if (!Tfparse_ReadStringToken(reader, token, capacity)) {
        Tfparse_ReportExpected(reader, DR_STR(text_1df688, ""), token);
        return 0;
    }
    AnimType *animation = AnimType_Find(token);
    if (!animation) {
        g_reportFile = DR_STR(retail_source_path_001df68c, "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c");
        g_reportLine = 281;
        Game_Report(1, DR_STR(text_1df6b4, "Animation type \"%s\" not previously defined"), token);
        return 0;
    }
    return animation;
}
// RVA 0x60920, queue provisional_sub_60920. OverlayType flags bit 0.
unsigned __fastcall Tfovl_ParseCanBeMorphedInto(OverlayType *type, TextReader *reader, int keywordRead) {
    char token[64];
    if (!keywordRead && !Tfparse_ExpectToken(reader, DR_STR(g_overlayMorphKeyword, "CanBeMorphedInto"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_overlayMorphExpected, "CanBeMorphedInto"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    type->flags |= 1;
    return Tfparse_ExpectCloseParen(reader) != 0;
}
// RVA 0x609a0, queue provisional_sub_609a0. Mutation precedes close-paren check.
unsigned __fastcall Tfovl_ParseTerraformDestroys(OverlayType *type, TextReader *reader, int keywordRead) {
    char token[64];
    if (!keywordRead && !Tfparse_ExpectToken(reader, DR_STR(g_overlayTerraformKeyword, "TerraformDestroys"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_overlayTerraformExpected, "TerraformDestroys"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    type->flags |= 2;
    return Tfparse_ExpectCloseParen(reader) != 0;
}
// RVA 0x61ba0, queue provisional_sub_61ba0; Tlog.c line 45.
unsigned char __cdecl Tlog_ReportCategory256(const char *format, ...) {
    va_list args; va_start(args, format);
    vsprintf(retail_report_wrapper_formatting_interval_002352b8, format, args);
    va_end(args);
    g_reportFile = DR_STR(retail_source_path_001e18fc, "D:\\Dev\\Projects\\DarkReign\\Tlog.c");
    g_reportLine = 45;
    return Game_Report(256, retail_report_wrapper_formatting_interval_002352b8);
}
// RVA 0x61bf0, queue provisional_sub_61bf0; Tlog.c line 53.
unsigned char __cdecl Tlog_ReportCategory512(const char *format, ...) {
    va_list args; va_start(args, format);
    vsprintf(retail_report_wrapper_formatting_interval_002352b8, format, args);
    va_end(args);
    g_reportFile = DR_STR(retail_source_path_001e1920, "D:\\Dev\\Projects\\DarkReign\\Tlog.c");
    g_reportLine = 53;
    return Game_Report(512, retail_report_wrapper_formatting_interval_002352b8);
}
// RVA 0x61c40, queue provisional_sub_61c40; Tlog.c line 61.
unsigned char __cdecl Tlog_ReportCategory1024(const char *format, ...) {
    va_list args; va_start(args, format);
    vsprintf(retail_report_wrapper_formatting_interval_002352b8, format, args);
    va_end(args);
    g_reportFile = DR_STR(retail_source_path_001e1944, "D:\\Dev\\Projects\\DarkReign\\Tlog.c");
    g_reportLine = 61;
    return Game_Report(1024, retail_report_wrapper_formatting_interval_002352b8);
}
// RVA 0x62890, queue provisional_sub_62890; allocation/link initialization.
MessageDefinition *__fastcall Gamemsg_AllocateDefinition() {
    MessageDefinition *message = (MessageDefinition *)Game_Allocate(sizeof(MessageDefinition));
    if (!message) return 0;
    message->name[0] = 0;
    message->timingMode = 0;
    message->sounds = 0;
    message->queueSound = 0;
    message->soundType = 0;
    message->useMultilingualString = 0;
    message->blip = 0;
    message->text[0] = 0;
    message->delay = 0;
    message->lastPlayedTime = 0;
    message->next = g_gamemsgDefinitions;
    g_gamemsgDefinitions = message;
    return message;
}
}
