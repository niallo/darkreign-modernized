// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xaf4b0, 0xaf617) (359 bytes).
// Provisional Igievnt.c scrolling text-file list builder (provisional_sub_af4b0).
// Creates a scrolling list sized inside zones[zoneId], populates it with lines
// read from filename (stripping trailing '\n' and tracking max measured width),
// or inserts fallbackText with default width 140 if fopen fails.
// Original function name, Slist helper names, and draw callback name remain provisional.

#include <stdio.h>
#include <string.h>
#include "retail_strings.h"

struct Slist;

struct IgiZoneRect {
    int id;
    int secondId;
    int type;
    unsigned short x0;
    unsigned short y0;
    unsigned short x1;
    unsigned short y1;
#ifdef DR_PORT_LP64
    unsigned char raw[116];
#else
    unsigned char raw[96];
#endif
};

extern "C" {
extern IgiZoneRect zones[98]; // RVA 0x343dac (_zones), stride 116 bytes

// Bound/claimed external routines:
int __fastcall Font_GetHeight(int fontIndex); // RVA 0x5abf0 (@Font_GetHeight@4)
int __fastcall Font_MeasureText(const char *text, int fontIndex); // RVA 0x5a6b0 (@Font_MeasureText@8)
void __fastcall Slist_AddItem(Slist *list, int key, const char *text,
                               const char *secondary, int flags, int width); // RVA 0x34d30 (@list_add_34d30@24)

// Unbound external symbols (recorded in missing_bindings):
extern const char g_igiTextReadMode[]; // RVA 0x1f9030: "rt"
void __fastcall Igidisp_DrawTextListItem(int a0, int a1, int a2, int a3,
                                         int a4, int a5, int a6, int a7); // RVA 0x2a3c0
Slist * __fastcall ListBox_Create(int x0, int y0, int x1, int y1,
                                int style, int itemHeight,
                                void *drawCallback, void *cleanupCallback); // RVA 0x34c00
void __fastcall Slist_Clear(Slist *list); // RVA 0x34f60
void __fastcall ListBox_SetColumns(Slist *list, int step, int maxWidth); // RVA 0x34ce0

Slist * __fastcall Igievnt_CreateTextFileList(int zoneId,
                                              const char *filename,
                                              const char *fallbackText) {
    char lineBuf[256];
    Slist *list;
    FILE *fp;
    int maxWidth = 0;

    list = ListBox_Create(
        zones[zoneId].x0 + 20,
        zones[zoneId].y0 + 28,
        zones[zoneId].x1 - 20,
        zones[zoneId].y1 - 26,
        0,
        Font_GetHeight(1),
        (void *)Igidisp_DrawTextListItem,
        0);
    if (!list) {
        return 0;
    }

    Slist_Clear(list);

    fp = fopen(filename, DR_STR(g_igiTextReadMode, "rt"));
    if (!fp) {
        Slist_AddItem(list, -4, fallbackText, 0, 0, 140);
    } else {
        while (fgets(lineBuf, sizeof(lineBuf), fp)) {
            int len = strlen(lineBuf);
            if (lineBuf[len - 1] == '\n') {
                lineBuf[len - 1] = '\0';
            }
            int width = Font_MeasureText(lineBuf, 0) + 5;
            if (maxWidth < width) {
                maxWidth = width;
            }
            Slist_AddItem(list, -4, lineBuf, 0, 0, width);
        }
        fclose(fp);
    }

    ListBox_SetColumns(list, 1, maxWidth);
    return list;
}
}
