// GOG 2.1.0.46 DKREIGN.EXE clean-room reconstruction (drain-c59fd055-batch3).
// Profile: vc42-squad
// Units:
//   - 0x102b00 (114 B): Me_ScreenToCell (queue: @provisional_sub_102b00@8)
//   - 0x102b80 (107 B): Me_WorldToScreen (queue: @Me_WorldToScreen@8)
//   - 0x18d190 (87 B):  Net_StartThread (queue: @provisional_sub_18d190@0, bound: @Net_StartThread@0)
//   - 0x18fe00 (109 B): Net_EmptyPacketQueue (queue: @Net_EmptyPacketQueue@0)

#include "retail_strings.h"

struct EditorPoint {
    const void **vtable; // +0x00 (_editMemberTable at 0x1b26a8)
    int x;               // +0x04
    int y;               // +0x08
};

struct NetQueuedPacket {
    NetQueuedPacket *next; // +0x00
};

extern "C" {
extern const void *pointDispatch[];        // RVA 0x1b26a8
extern int g_mapViewX;                         // RVA 0x1d3df0 (map editor viewport scroll X)
extern int g_mapViewY;                         // RVA 0x1d3df4 (map editor viewport scroll Y)
extern int g_mapViewTileX;                         // RVA 0x1d3df8 (map editor zoomed origin cell X)
extern int g_mapViewTileY;                         // RVA 0x1d3dfc (map editor zoomed origin cell Y)
extern int g_meMapZoom;                 // RVA 0x30ebc4 (map editor zoom divisor)

extern const char *g_reportFile;                 // RVA 0x327608 (Game_Report file)
extern int g_reportLine;                         // RVA 0x32772c (Game_Report line)
extern const char g_netPortAssertFile[];     // RVA 0x20fc48 ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c")
extern const char g_netStartThreadMsg[];     // RVA 0x20ff3c ("Release the hounds...")
extern const char g_netEmptyQueueMsg[];      // RVA 0x2109c8 ("Emptying packet queue...")

extern unsigned long g_netThreadActive;      // RVA 0x20fb10 (thread ID / active flag)
extern void *g_netThreadStopEvent;           // RVA 0x312fa8
extern void *g_netThreadHandle;              // RVA 0x313578 (proposed binding)

extern NetQueuedPacket *g_netOutgoingQueueHead; // RVA 0x20fb1c
extern NetQueuedPacket *g_netOutgoingQueueTail; // RVA 0x20fb20

__declspec(dllimport) void *__stdcall CreateEventA(
    void *lpEventAttributes, int bManualReset, int bInitialState, const char *lpName); // IAT 0x3685f8
__declspec(dllimport) void *__stdcall CreateThread(
    void *lpThreadAttributes, unsigned long dwStackSize,
    unsigned long (__stdcall *lpStartAddress)(void *),
    void *lpParameter, unsigned long dwCreationFlags,
    unsigned long *lpThreadId); // IAT 0x368594

unsigned long __stdcall Net_ThreadProc(void *param); // RVA 0x18f8c0 (proposed binding)
unsigned char __cdecl Game_Report(int category, const char *format, ...); // RVA 0x61c90
void __fastcall Game_FreeSlot(void **slot); // RVA 0x262e0
}

extern "C" EditorPoint *__fastcall Me_ScreenToCell(EditorPoint *out, const EditorPoint *in)
{
    int worldX;
    int worldY;

    if (g_meMapZoom > 1) {
        worldX = in->x * g_meMapZoom + g_mapViewTileX * 24;
        worldY = (in->y - 32) * g_meMapZoom + g_mapViewTileY * 24;
    } else {
        worldX = in->x + g_mapViewX;
        worldY = in->y + g_mapViewY - 32;
    }

    out->vtable = pointDispatch;
    out->x = worldX / 12;
    out->y = worldY / 12;
    return out;
}

extern "C" EditorPoint *__fastcall Me_WorldToScreen(EditorPoint *out, const EditorPoint *in)
{
    int screenX;
    int screenY;

    if (g_meMapZoom > 1) {
        screenX = (in->x - g_mapViewTileX * 24) / g_meMapZoom;
        screenY = (in->y - g_mapViewTileY * 24) / g_meMapZoom;
    } else {
        screenX = in->x - g_mapViewX;
        screenY = in->y - g_mapViewY;
    }

    out->vtable = pointDispatch;
    out->x = screenX;
    out->y = screenY + 32;
    return out;
}

extern "C" void __fastcall Net_StartThread(void)
{
    g_reportFile = DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c");
    g_reportLine = 0x2f4;
    Game_Report(0x1000, DR_STR(g_netStartThreadMsg, "Release the hounds..."));
    g_netThreadStopEvent = CreateEventA(0, 0, 0, 0);
    g_netThreadHandle = CreateThread(0, 0, Net_ThreadProc, 0, 0, &g_netThreadActive);
}

extern "C" void __fastcall Net_EmptyPacketQueue(void)
{
    g_reportFile = DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c");
    g_reportLine = 0x9b4;
    Game_Report(0x8000, DR_STR(g_netEmptyQueueMsg, "Emptying packet queue..."));
    while (g_netOutgoingQueueHead != 0) {
        NetQueuedPacket *node = g_netOutgoingQueueHead;
        g_netOutgoingQueueHead = node->next;
        Game_FreeSlot((void **)&node);
        if (g_netOutgoingQueueHead == 0) {
            g_netOutgoingQueueTail = 0;
        }
    }
}
