// LP64 override for src/gamemsg_post_formatted.cpp (RVA 0x63960, GameMsg_PostFormatted).
// Uses the real LP64 MessageDefinition layout from src/gamemsg_definition.cpp
// so `text` is read at LP64 offset +0x68 rather than 32-bit offset +0x58.
#include <stdarg.h>
#include <stdio.h>

namespace {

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
    unsigned field15c;
    MessageDefinition *next;
};

} // namespace

extern "C" {
int __fastcall Gamemsg_Dispatch(MessageDefinition *message, const char *text, int x, int y);

int __cdecl GameMsg_PostFormatted(MessageDefinition *message, ...) {
    char buffer[2048];
    va_list args;

    if (!message || message->text[0] == '\0') {
        return 0;
    }

    va_start(args, message);
    vsprintf(buffer, message->text, args);
    va_end(args);

    return Gamemsg_Dispatch(message, buffer, -1, -1);
}
}
