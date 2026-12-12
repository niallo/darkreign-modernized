// GOG 2.1.0.46 DKREIGN.EXE. RVAs identify the decoded target image.
// Queue names provisional_sub_<RVA> are provenance only; names below are inferred.
#include "retail_strings.h"
#include "key_event.h"
#include "igizone.h"
#include <stdlib.h>
#include <string.h>

struct ReportModule {
    ReportModule *next;
    unsigned long base;
    char *name;
};
struct IgiMessageEntry { char text[256]; unsigned long expireTime; };
struct IgiMessageQueue { int count; IgiMessageEntry entries[5]; };

extern "C" {
extern const char data_1c58f4[], data_1c58f8[], data_1c58fc[];
extern const char data_1c5900[], data_1c5904[], data_1c5908[];
extern char alternateRoot[], g_stringFile[], g_scenarioDirectory[];
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
void __fastcall sub_40610(const char *, int, int);
extern unsigned char g_playBackOrders;
extern unsigned long g_gameTick, g_orderSkip, g_tacticsDisplayCycle;
void __fastcall Tactics_NoOpHook();
void __fastcall IgiDisp_UpdateDisplay();
void __fastcall Tactics_UpdatePhaseOffline();
extern unsigned long g_crcTable[256];
unsigned char __fastcall Sound_HasDigital();
int __fastcall Sound_GetDigitalMasterVolume();
extern int g_tacticsDigitalVolume;
extern unsigned short g_igiScrollSpeed, g_tacticsScrollSpeed;
extern int g_reportModuleListEnabled;
ReportModule *g_reportModuleList = {};
extern unsigned char g_paletteRemaps[];
int __fastcall Font_MeasureText(const char *, int);
void __fastcall provisional_sub_5a900(int, int, const char *, int, int, const unsigned char *, void *, void *);
int __fastcall Font_GetHeight(int);
IgiMessageQueue igi_346a40 = {};

// RVA 0xd720: build alternate/primary AIP paths and invoke the existing path consumer.
void __fastcall Ai_LoadDirectoryPaths() {
    char path[260];
    Path_JoinParts(path, alternateRoot, DR_STR(data_1c58fc,""), DR_STR(data_1c58f8,""),
                   g_stringFile, DR_STR(data_1c58f4,""));
    sub_40610(path, 0, 0);
    sub_40610(path, 1, 0);
    Path_JoinParts(path, g_scenarioDirectory, DR_STR(data_1c5908,""), DR_STR(data_1c5904,""),
                   g_stringFile, DR_STR(data_1c5900,""));
    sub_40610(path, 0, 0);
}
// RVA 0x10ee0: playback skips display except each hundredth tick.
void __fastcall Tactics_UpdatePlaybackDisplay() {
    if (g_playBackOrders && g_gameTick < g_orderSkip && g_gameTick % 100)
        return;
    Tactics_NoOpHook();
    ++g_tacticsDisplayCycle;
    IgiDisp_UpdateDisplay();
    Tactics_UpdatePhaseOffline();
}
// RVA 0x15410: reverse traversal; table index is a BYTE OFFSET, not an element index.
// The mask clears bits 22/23 before shift, retaining the retail CRC top-byte rule.
unsigned long __fastcall Crc_CalculateReverse(const unsigned char *data, unsigned long length) {
    unsigned long crc = ~0UL;
    const unsigned char *cursor = data + length - 1;
    while (length) {
        unsigned long offset = ((unsigned long)*cursor << 2) ^ ((crc & 0xff3fffffUL) >> 22);
        crc = (crc << 8) ^ *(const unsigned long *)((const unsigned char *)g_crcTable + offset);
        --cursor;
        --length;
    }
    return ~crc;
}
// RVA 0x16d00: UI settings use one-based slider positions.
void __fastcall Tactics_CaptureSliderSettings() {
    if (Sound_HasDigital())
        g_tacticsDigitalVolume = Sound_GetDigitalMasterVolume() + 1;
    g_tacticsScrollSpeed = g_igiScrollSpeed + 1;
}
// RVA 0x24f00: same six-byte event queue as adjacent push/pop routines.
void __fastcall Key_InitializeEventQueue(KeyEventQueue *queue) {
    queue->capacity = 64;
    queue->count = 0;
    queue->tail = 0;
    queue->head = 0;
}
// RVA 0x280c0: retail deliberately leaves the list head unchanged after freeing.
void __fastcall Debug_ReleaseModuleList() {
    g_reportModuleListEnabled = 0;
    ReportModule *module = g_reportModuleList;
    while (module) {
        ReportModule *next = module->next;
        free(module->name);
        free(module);
        module = next;
    }
}
// RVA 0x28140: inclusive upper bound 0x7f is intentional.
unsigned char __fastcall Debug_PrintableCharacter(unsigned char character) {
    if (character >= 32 && character <= 127) return character;
    return '.';
}
// RVA 0x28d80: signed half-width rounds toward zero.
void __fastcall IgiDisp_DrawCenteredText(const char *text, int centerX, int y, int font, void *clip) {
    provisional_sub_5a900(centerX - Font_MeasureText(text, font) / 2, y, text, 0, font, g_paletteRemaps, clip, 0);
}
// RVAs 0x28e60 / 0x28ea0: shared Zone dirty byte at +0x16.
unsigned char __fastcall IgiZone_IsDirty(int zoneId) { return zones[zoneId].flag16; }
void __fastcall IgiZone_ClearDirty(int zoneId) { zones[zoneId].flag16 = 0; }
// RVA 0x2a140: shift strings and expiry times, retaining trailing unused bytes.
// strcpy is compiler-inlined under the pinned VC4.2 profile.
void __fastcall IgiDisp_PopOldestMessage() {
    for (int i = 1; i < igi_346a40.count; ++i) {
        strcpy(igi_346a40.entries[i-1].text, igi_346a40.entries[i].text);
        igi_346a40.entries[i-1].expireTime = igi_346a40.entries[i].expireTime;
    }
    if (igi_346a40.count > 0) --igi_346a40.count;
}
// RVA 0x2acf0: null text still advances baseline by font-zero height plus two.
void __fastcall IgiDisp_DrawTextLine(int *x, int *y, const char *text) {
    if (text) provisional_sub_5a900(*x, *y, text, 0, 0, g_paletteRemaps, 0, 0);
    *y += Font_GetHeight(0) + 2;
}
}
