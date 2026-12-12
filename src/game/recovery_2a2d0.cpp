#include <string.h>

// Igidisp.c HUD queue, shared layout established by IgiDisp_AddMessage.
struct IgiMessageEntry {
    char text[256];
    unsigned long expireTime;
};
struct IgiMessageQueue {
    int count;
    IgiMessageEntry entries[5];
};
extern "C" {
// Canonical existing binding _igi_346a40; name retained for linkage.
extern IgiMessageQueue igi_346a40;
extern int g_singleByteText;
extern void *g_graphWorldClip;
extern unsigned char g_paletteRemaps[];
unsigned long __fastcall Timer_ReadMilliseconds();
int __fastcall Font_GetHeight(int font);
void __fastcall provisional_sub_5a900(int x, int y, const char *text, int limit,
                         int font, const unsigned char *remap,
                         void *clip, void *bitmap);
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x2a2d0,0x2a3bc).
// Queue provenance: provisional_sub_2a2d0. Inferred semantic name.
extern "C" void __fastcall IgiDisp_DrawMessages() {
    if (igi_346a40.count) {
        if (Timer_ReadMilliseconds() > igi_346a40.entries[0].expireTime) {
            for (int entry = 1; entry < igi_346a40.count; ++entry) {
                strcpy(igi_346a40.entries[entry - 1].text,
                       igi_346a40.entries[entry].text);
                igi_346a40.entries[entry - 1].expireTime =
                    igi_346a40.entries[entry].expireTime;
            }
            if (igi_346a40.count > 0) --igi_346a40.count;
        }
        for (int row = 0; row < igi_346a40.count; ++row) {
            int singleByteText = g_singleByteText;
            void *clip = g_graphWorldClip;
            int height = Font_GetHeight(1);
            provisional_sub_5a900(singleByteText ? 20 : 10, 50 + height * row,
                      igi_346a40.entries[row].text,
                      singleByteText ? 0 : 432, 1,
                      g_paletteRemaps, clip, 0);
        }
    }
}
