// GOG 2.1.0.46 DKREIGN.EXE RVA [0x639e0, 0x63a34) (84 bytes).
// Existing binding: _Effect_PlayFormattedAt.
// Formats `message->text` with variadic arguments into a 2048-byte stack buffer
// using vsprintf and dispatches the formatted message at (x, y) via Gamemsg_Dispatch.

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

extern int __fastcall Gamemsg_Dispatch(MessageDefinition *message, const char *text, int x, int y); // RVA 0x63730

int __cdecl Effect_PlayFormattedAt(MessageDefinition *message, int x, int y, ...)
{
    char buffer[2048];
    va_list args;

    if (!message || !message->text[0]) {
        return 0;
    }
    va_start(args, y);
    vsprintf(buffer, message->text, args);
    va_end(args);
    return Gamemsg_Dispatch(message, buffer, x, y);
}

} // extern "C"
