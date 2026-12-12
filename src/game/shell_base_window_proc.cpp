#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x179540, 0x1796d3).
// Shell base window control procedure (legacy queue symbol: @provisional_sub_179540@24).
#include "header_settings.h"

struct ShellSoundRecord {
    unsigned char raw[0x10];
};

struct ShellBaseWindow {
#ifdef DR_PORT_LP64
    unsigned char unknownPrefix[0x30]; // +0x00 .. +0x2f
    void *backgroundImage;             // +0x30 (RedwinControlBase::fontHandle)
    unsigned char unknownMiddle[0x30]; // +0x38 .. +0x67
    int drawX;                         // +0x68
    int drawY;                         // +0x6c
    int drawWidth;                     // +0x70
    int drawHeight;                    // +0x74
    unsigned char unknownTail[0x10];   // +0x78 .. +0x87
    int exitCode;                      // +0x88 (RedwinControlBase::notifyCallback)
    int exitCodePad;                   // +0x8c
    unsigned long initParam;           // +0x90 (RedwinControlBase::handler)
#else
    unsigned char unknownPrefix[0x20];
    void *backgroundImage;             // +0x20
    unsigned char unknownMiddle[0x1c]; // +0x24 .. +0x3f
    int drawX;                         // +0x40
    int drawY;                         // +0x44
    int drawWidth;                     // +0x48
    int drawHeight;                    // +0x4c
    unsigned char unknownTail[0x10];   // +0x50 .. +0x5f
    int exitCode;                      // +0x60
    unsigned long initParam;           // +0x64
#endif
};

extern "C" {
extern void *g_shellBaseResource;              // RVA 0x20c6dc
extern int data_20bfd4;              // RVA 0x20bfd4 (legacy _data_20bfd4)
extern SaveHeaderSettings headerSettings;      // RVA 0x20c220
ShellSoundRecord g_shellMenuSounds[14] = {}; // RVA 0x310600
extern int g_shellAmbientSoundTimer;           // RVA 0x312b30

void *__fastcall Redwin_LoadResource(const char *path, unsigned long tag, void *existing);
void *__fastcall Redwin_FindChunk(void *resource, unsigned long chunkTag);
void __fastcall Video_PresentScreenFrame(void *paletteData, int startIndex, int count);
void __fastcall Video_SetActivePalette(void *paletteData);
int __fastcall Redwin_SendMessage(void *control, unsigned long message,
    unsigned long param1, unsigned long param2, unsigned long param3, unsigned long param4);
int __fastcall Random_NextClockSeeded(int range);
int __fastcall Sound_PlayRecord(ShellSoundRecord *record, int flags);
void __fastcall Redwin_BlitImage(void *image, int x, int y, int width, int height,
    int srcX, int srcY);
int __fastcall Redwin_DefaultControlProc(void *control, unsigned long message,
    unsigned long param1, unsigned long param2,
    unsigned long param3, unsigned long param4);

int __fastcall Shell_BaseWindowProc(void *controlInstance,
    unsigned long message, unsigned long param1, unsigned long param2,
    unsigned long param3, unsigned long param4)
{
    ShellBaseWindow *window = (ShellBaseWindow *)controlInstance;
    unsigned char *paletteChunk;

    switch (message & 0xffff) {
    case 1:
        g_shellBaseResource = Redwin_LoadResource((const char *)param1, 0x2e464c54, g_shellBaseResource);
        if (!g_shellBaseResource) {
            return -1;
        }
        paletteChunk = (unsigned char *)Redwin_FindChunk(g_shellBaseResource, 0x52474233);
        if (paletteChunk) {
            Video_PresentScreenFrame(paletteChunk + 8, 0, 256);
            Video_SetActivePalette(paletteChunk + 8);
        }
        window->backgroundImage = Redwin_FindChunk(g_shellBaseResource, 0x5049584c);
        window->initParam = param2;
        g_shellAmbientSoundTimer = -1;
        return Redwin_SendMessage(controlInstance, message, param1, param2, param3, param4);

    case 3:
        if (g_shellAmbientSoundTimer == 0 &&
            headerSettings.currentScreen >= 0x19 &&
            headerSettings.currentScreen <= 0x21) {
            Sound_PlayRecord(&g_shellMenuSounds[Random_NextClockSeeded(14)], -1);
        } else if (g_shellAmbientSoundTimer < 0) {
            g_shellAmbientSoundTimer = Random_NextClockSeeded(300) + 600;
        }
        g_shellAmbientSoundTimer--;
        break;

    case 0x10:
        if (window->backgroundImage) {
            Redwin_BlitImage(window->backgroundImage,
                             window->drawX, window->drawY,
                             window->drawWidth, window->drawHeight,
                             0, 0);
        }
        break;

    case 0x2c:
        if ((unsigned char)param1 == 0x1b && !data_20bfd4) {
            if (headerSettings.currentScreen < 0x18) {
                window->exitCode = 3;
            } else {
                window->exitCode = 0x22;
            }
        }
        break;

    case 0x30:
        window->exitCode = (int)param1;
        break;
    }

    return Redwin_DefaultControlProc(controlInstance, message,
        param1, param2, param3, param4);
}
}
