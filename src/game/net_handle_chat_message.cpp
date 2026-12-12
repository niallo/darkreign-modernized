// Target: GOG 2.1.0.46 DKREIGN.EXE [0x18f380, 0x18f494) (276 bytes)
// Symbol: @Net_HandleChatMessage@8
// Provenance: ActivLink/Net.c chat message packet handler ('CH', 0x4843),
// called from 0x18ce68 after Game_Report(0x8000, "Received Message").
// Logs the incoming chat message, resolves the sender via NetSession_FindPlayerById,
// filters ignored players via g_netIgnoreList, and dispatches either
// g_netChatMessageCallback (when (flags & 0x60) == 0) or
// g_netChatSpecialCallback (when (flags & 0x60) != 0).

#include <string.h>
#include "game_report.h"
#include "retail_strings.h"

struct ActivListIterator {
    void *list;
    void *current;
    void *next;
    void *previous;
};

struct NetSessionPlayer {
    unsigned short id;
    unsigned char pad02[6];
    char name[16];
    unsigned char ignoreKey[4];
};

struct NetChatMessage {
    unsigned int flags;
    char text[1];
};

typedef void (__fastcall *NetChatMessageCallback)(
    unsigned int flags,
    const char *playerName,
    const char *text
);

typedef void (__fastcall *NetChatSpecialCallback)(
    const char *playerName,
    int isPrimaryFlag
);

extern "C" {
// Bound symbols on origin/main:
extern const char g_netPortAssertFile[];                                     // 0x20fc48 ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c")
extern const char g_netSessionUnknownName[];                                 // 0x21077c ("Unknown")
extern char g_netIgnoreList[];                                               // 0x312f98 (_g_netIgnoreList)
void __fastcall ActivList_InitIterator(ActivListIterator *it, void *list);   // 0x195ca0 (@ActivList_InitIterator@8)
void *__fastcall ActivList_First(ActivListIterator *it);                     // 0x195cf0 (@ActivList_First@4)
void *__fastcall ActivList_Next(ActivListIterator *it);                      // 0x195d50 (@ActivList_Next@4)

// Unbound retail symbols (proposed bindings in handoff):
extern const char g_netChatMessageFormat[];                                  // 0x2107a0 ("Message from [%d] : %s")
extern const char g_netChatUnresolvedPlayerMsg[];                            // 0x210784 ("Could not resolve player ID")
NetChatMessageCallback g_netChatMessageCallback = {};                      // 0x3130b4
NetChatSpecialCallback g_netChatSpecialCallback = {};                      // 0x313e0c
NetSessionPlayer *__fastcall NetSession_FindPlayerById(unsigned short id);   // 0x191f90 (@NetSession_FindPlayerById@4)
const char *__fastcall NetSession_GetPlayerName(NetSessionPlayer *player);   // 0x191de0 (@NetSession_GetPlayerName@4)
}

extern "C" void __fastcall Net_HandleChatMessage(unsigned short playerId, const NetChatMessage *message) {
    ActivListIterator it;
    NetSessionPlayer *player;
    void *entry;

    g_reportFile = g_netPortAssertFile;
    g_reportLine = 1975;
    Game_Report(
        0x8000,
        DR_STR(g_netChatMessageFormat, "Message from [%d] : %s"),
        playerId,
        message->text
    );

    player = NetSession_FindPlayerById(playerId);
    if (player == 0) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 1980;
        Game_Report(
            2,
            DR_STR(g_netChatUnresolvedPlayerMsg, "Could not resolve player ID")
        );
        return;
    }

    ActivList_InitIterator(&it, g_netIgnoreList);
    entry = ActivList_First(&it);
    while (entry != 0) {
        if (memcmp(player->ignoreKey, entry, 4) == 0) {
            return;
        }
        entry = ActivList_Next(&it);
    }

    if ((message->flags & 0x60) == 0) {
        if (g_netChatMessageCallback != 0) {
            g_netChatMessageCallback(
                message->flags,
                player != 0
                    ? NetSession_GetPlayerName(player)
                    : DR_STR(g_netSessionUnknownName, "Unknown"),
                message->text
            );
        }
    } else {
        if (g_netChatSpecialCallback != 0) {
            g_netChatSpecialCallback(
                player != 0
                    ? NetSession_GetPlayerName(player)
                    : DR_STR(g_netSessionUnknownName, "Unknown"),
                message->flags == 0x20 ? 1 : 0
            );
        }
    }
}
