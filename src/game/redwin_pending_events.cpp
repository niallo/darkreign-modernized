// LP64 override for src/redwin_pending_events.cpp (Redwin_HasPendingInputEvent).
// Uses int32_t x, y matching DrPendingEvent in port/sdl_input.cpp (sizeof == 40),
// and interrupts Smacker playback immediately when dr_platform_should_quit() is set.
#include "dr_types.h"
#include "game_report.h"
#include <stdint.h>
#include <string.h>

struct PendingEvent {
    unsigned flags;
    int32_t x, y;
    unsigned mouseWord;
    unsigned char ascii;
    int scanCode;
    unsigned modifiers;
    unsigned mouseButtonEvent;
    PendingEvent *next;
};

extern "C" {
void __fastcall provisional_sub_64230(PendingEvent **tail, PendingEvent **head);
int __fastcall Event_Dequeue(PendingEvent **tail, PendingEvent **head,
                             PendingEvent *event);
int dr_platform_should_quit(void);
extern const char retail_source_path_0020f138[];
extern const char retail_source_path_0020f178[];
extern const char retail_source_path_0020f1b8[];
extern const char g_redwinLeftRelease[], g_redwinLeftPress[], g_redwinKeyPress[];

int __fastcall provisional_sub_18b3d0()
{
    if (dr_platform_should_quit()) {
        return 1;
    }
    PendingEvent *tail = 0;
    PendingEvent *head = 0;
    PendingEvent event;
    int handled = 0;
    memset(&event, 0, sizeof(event));
    provisional_sub_64230(&tail, &head);
    while (Event_Dequeue(&tail, &head, &event)) {
        switch (event.flags) {
        case 0x200:
            handled = 1;
            g_reportFile = retail_source_path_0020f138;
            g_reportLine = 1330;
            Game_Report(512, g_redwinLeftRelease);
            break;
        case 0x40:
            handled = 1;
            g_reportFile = retail_source_path_0020f178;
            g_reportLine = 1336;
            Game_Report(512, g_redwinLeftPress);
            break;
        case 1:
            handled = 1;
            g_reportFile = retail_source_path_0020f1b8;
            g_reportLine = 1342;
            Game_Report(512, g_redwinKeyPress);
            break;
        }
    }
    return handled;
}
}
