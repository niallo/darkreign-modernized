/*
 * Retail routine: 0x0002ad30..0x0002aec0 (400 bytes) in GOG 2.1.0.46 DKREIGN.EXE
 * Provisional symbol: provisional_sub_2ad30 (@provisional_sub_2ad30@0)
 * Semantic symbol: Igidisp_DrawNetworkInfo (@Igidisp_DrawNetworkInfo@0)
 *
 * Draws the in-game network debug overlay when bit 0x40 of
 * igidisp_debugFlags_347914 is set. Called from provisional_sub_2aec0.
 */

#include "retail_strings.h"

extern "C" {
__declspec(dllimport) int __cdecl sprintf(char *buffer, const char *format, ...);

void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
                                      int arg5, const unsigned char *paletteRemaps,
                                      const void *clip, void *bitmap);
int __fastcall Font_GetHeight(int font);

int __fastcall NetSession_IsActive();                       /* 0x0018d400 */
int __fastcall NetSlot_IsPlayer(int slot); /* 0x0018ff00 */

/* Unbound retail callees pending binding review: */
int __fastcall NetSlot_GetPlayerLatency(int slot);      /* 0x00190680 (Net_slot.c:478) */
int __fastcall NetRound_GetCurrentRound();              /* 0x00193d20 (Net_round.c) */
int __fastcall NetRound_GetSlotPrimaryStat(int slot);   /* 0x00193d30 (Net_round.c:345) */
int __fastcall NetRound_GetSlotSecondaryStat(int slot); /* 0x00193d60 (Net_round.c:356) */

/* Unbound retail .data string literals pending binding review: */
extern const char g_igidispNetRoundFmt[];               /* 0x001d0cb8 "%06d" */
extern const char g_igidispNetSlotTopRowFmt[];          /* 0x001d0cc0 "%d[%01d:%01d:%01d:%04d]" */
extern const char g_igidispNetSlotBottomRowFmt[];       /* 0x001d0cd8 "%d[%01d:%01d:%01d:%04d]" */
extern const char g_igidispNetInfoUnavailableText[];    /* 0x001d0cf0 "Network Info not available" */

extern unsigned char igidisp_debugFlags_347914;         /* 0x00347914 */
extern unsigned char g_paletteRemaps[];                 /* 0x0036a000 */
}

static inline void DrawDebugTextLine(int x, int y, const char *text) {
    if (text) {
        provisional_sub_5a900(x, y, reinterpret_cast<const unsigned char *>(text),
                              0, 0, g_paletteRemaps, 0, 0);
    }
    Font_GetHeight(0);
}

extern "C" void __fastcall Igidisp_DrawNetworkInfo() {
    char buffer[256];

    if (!(igidisp_debugFlags_347914 & 0x40)) {
        return;
    }

    if (NetSession_IsActive()) {
        sprintf(buffer, DR_STR(g_igidispNetRoundFmt, "%06d"), NetRound_GetCurrentRound());
        DrawDebugTextLine(10, 467, buffer);

        int slot;
        for (slot = 0; slot < 4; ++slot) {
            sprintf(buffer,
                    DR_STR(g_igidispNetSlotTopRowFmt, "%d[%01d:%01d:%01d:%04d]"),
                    slot,
                    NetSlot_IsPlayer(slot),
                    NetRound_GetSlotPrimaryStat(slot),
                    NetRound_GetSlotSecondaryStat(slot),
                    NetSlot_GetPlayerLatency(slot));
            DrawDebugTextLine(100 + slot * 80, 452, buffer);
        }

        for (; slot < 8; ++slot) {
            sprintf(buffer,
                    DR_STR(g_igidispNetSlotBottomRowFmt, "%d[%01d:%01d:%01d:%04d]"),
                    slot,
                    NetSlot_IsPlayer(slot),
                    NetRound_GetSlotPrimaryStat(slot),
                    NetRound_GetSlotSecondaryStat(slot),
                    NetSlot_GetPlayerLatency(slot));
            DrawDebugTextLine(100 + (slot - 4) * 80, 467, buffer);
        }
    } else {
        DrawDebugTextLine(10, 467,
                          DR_STR(g_igidispNetInfoUnavailableText, "Network Info not available"));
    }
}
