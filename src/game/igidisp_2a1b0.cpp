#include <string.h>

// On-screen HUD message queue in Igidisp.c (RVA 0x346a40, bound as _igi_346a40).
struct IgiMessageEntry {
    char text[256];
    unsigned long expireTime;
};

struct IgiMessageQueue {
    int count;
    IgiMessageEntry entries[5];
};

extern "C" {
unsigned long __fastcall Timer_ReadMilliseconds(); // RVA 0x71b40
extern IgiMessageQueue igi_346a40;                 // RVA 0x346a40
}

static inline void IgiDisp_PopOldestMessage() {
    for (int i = 1; i < igi_346a40.count; ++i) {
        strcpy(igi_346a40.entries[i - 1].text, igi_346a40.entries[i].text);
        igi_346a40.entries[i - 1].expireTime = igi_346a40.entries[i].expireTime;
    }
    if (igi_346a40.count > 0) {
        igi_346a40.count--;
    }
}

// Target: GOG 2.1.0.46 DKREIGN.EXE [0x2a1b0, 0x2a2c5) (277 bytes), Igidisp.c.
// Queue symbol: provisional_sub_2a1b0.
extern "C" void __fastcall IgiDisp_AddMessage(const char *text) {
    if (igi_346a40.count > 0 &&
        strcmp(text, igi_346a40.entries[igi_346a40.count - 1].text) == 0) {
        return;
    }

    if (igi_346a40.count >= 5) {
        IgiDisp_PopOldestMessage();
    }

    strncpy(igi_346a40.entries[igi_346a40.count].text, text, 254);
    igi_346a40.entries[igi_346a40.count].expireTime = Timer_ReadMilliseconds() + 15000;
    igi_346a40.count++;
}
