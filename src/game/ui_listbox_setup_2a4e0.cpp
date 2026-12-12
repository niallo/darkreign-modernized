// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x2a4e0, 0x2a687) (423 bytes).
// Igidisp.c text-file list box setup routine (provisional_sub_2a4e0).
// If zoneId is currently active, tears down zone 3's existing list box and clears
// zone 3 and the captured zone. Then creates a scrolling list box inside
// zones[zoneId], populates it with lines from filename (stripping trailing '\n'
// and tracking max measured width + 5), or inserts fallbackText with width 140
// if fopen fails. Finally configures single-column scroll width, stores the list
// box on zones[zoneId], activates zoneId, and captures input to zoneId.

#include <stdio.h>
#include <string.h>
#include "retail_strings.h"

struct Slist;

struct ZoneRect {
    unsigned short x0;
    unsigned short y0;
    unsigned short x1;
    unsigned short y1;
};

struct IgiZoneRecord {
    int id;
    int secondId;
    int type;
    ZoneRect rect;
#ifdef DR_PORT_LP64
    unsigned char unknown14[28];
    union {
        Slist *listBox;
        unsigned char raw[88];
    } u;
#else
    unsigned char unknown14[16];
    union {
        Slist *listBox;
        unsigned char raw[80];
    } u;
#endif
};

extern "C" {
extern IgiZoneRecord zones[98]; // RVA 0x343dac (_zones), stride 116 bytes
extern int g_igiCapturedZone;   // RVA 0x343cf8 (_g_igiCapturedZone)

// Claimed/bound external routines:
unsigned char __fastcall provisional_Igizone_066b80(int zoneId); // RVA 0x66b80
void __fastcall IgiZone_SetStatus(int zoneId, int status); // RVA 0x66ad0
int __fastcall Font_GetHeight(int fontIndex); // RVA 0x5abf0
int __fastcall Font_MeasureText(const char *text, int fontIndex); // RVA 0x5a6b0
void __fastcall Igidisp_DrawTextListItem(int, int, int, int, void *, int, int, int); // RVA 0x2a3c0
Slist * __fastcall ListBox_Create(int left, int top, int right, int bottom,
                                  int style, int itemHeight,
                                  void *drawCallback, void *cleanupCallback); // RVA 0x34c00
void __fastcall ListBox_SetColumns(Slist *listBox, int columns, int minColumnWidth); // RVA 0x34ce0
void __fastcall Slist_AddItem(Slist *listBox, int key, const char *text,
                               const char *secondary, int flags, int width); // RVA 0x34d30
void __fastcall Slist_Clear(Slist *listBox); // RVA 0x34f60

// Unbound external symbols (listed in proposed_bindings):
void __fastcall Slist_Destroy(Slist *listBox); // RVA 0x34cb0
extern const char g_igidispTextReadMode[];     // RVA 0x1d0be8 ("rt")

void __fastcall Igidisp_OpenTextFileListBox(int zoneId,
                                            const char *filename,
                                            const char *fallbackText)
{
    char lineBuf[256];
    Slist *listBox;
    FILE *fp;
    int width;
    int maxWidth = 0;

    if (provisional_Igizone_066b80(zoneId)) {
        Slist_Destroy(zones[3].u.listBox);
        zones[3].u.listBox = 0;
        IgiZone_SetStatus(3, 0);
        g_igiCapturedZone = 0;
    }

    listBox = ListBox_Create(
        zones[zoneId].rect.x0 + 20,
        zones[zoneId].rect.y0 + 28,
        zones[zoneId].rect.x1 - 20,
        zones[zoneId].rect.y1 - 26,
        0,
        Font_GetHeight(0),
        (void *)Igidisp_DrawTextListItem,
        0);

    Slist_Clear(listBox);

    fp = fopen(filename, DR_STR(g_igidispTextReadMode, "rt"));
    if (!fp) {
        Slist_AddItem(listBox, -4, fallbackText, 0, 0, 140);
    } else {
        while (fgets(lineBuf, sizeof(lineBuf), fp)) {
            int len = strlen(lineBuf);
            if (lineBuf[len - 1] == '\n') {
                lineBuf[len - 1] = '\0';
            }
            width = Font_MeasureText(lineBuf, 0) + 5;
            if (width > maxWidth) {
                maxWidth = width;
            }
            Slist_AddItem(listBox, -4, lineBuf, 0, 0, width);
        }
        fclose(fp);
    }

    ListBox_SetColumns(listBox, 1, maxWidth);
    zones[zoneId].u.listBox = listBox;
    IgiZone_SetStatus(zoneId, 1);
    g_igiCapturedZone = zoneId;
}
}
