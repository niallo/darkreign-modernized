// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xbf3c0, 0xbf5ec) (556 bytes).
// Igievnt.c scrollable list-box initialization routine (provisional_sub_bf3c0).
// Creates the four build-panel list boxes (zone 0x2c), trail list box (zone 0x42),
// save-game list box (zone 0x9), secondary list box (zone 0x12), and—when
// single-byte text mode is disabled—the messages.txt text list box (zone 0x4).
#include "retail_strings.h"
#include "graph_draw.h"

struct ZoneRect {
    unsigned short x1;
    unsigned short y1;
    unsigned short x2;
    unsigned short y2;
};

struct ZoneView {
    int id;
    int secondId;
    int type;
    ZoneRect rect;
#ifdef DR_PORT_LP64
    unsigned char unknown14[28];
    union {
        void *listBox;
        int listValue;
        unsigned char raw[88];
    } u;
#else
    unsigned char unknown14[16];
    union {
        void *listBox;
        int listValue;
        unsigned char raw[80];
    } u;
#endif
};

extern "C" {
extern ZoneView zones[98];
extern void *g_igiBuildListBoxes[4];
extern void *g_igiTrailListBox;
extern void *g_igiSaveListBox;
extern void *g_igiCommListBox;
extern int g_singleByteText;
extern char g_tacticsWorkingDirectory[];

extern const char g_igiMessagesExtension[];
extern const char g_igiMessagesBaseName[];
extern const char g_igiMessagesFirstPart[];
extern const char g_igiMessagesSecondPart[];
extern const char g_igiMessagesFallbackTitle[];

void *__fastcall ListBox_Create(int left, int top, int right, int bottom,
                                int flags, int itemHeight, void *drawFn, void *userData);
void __fastcall ListBox_SetColumns(void *listBox, int columns, int minColumnWidth);
void __fastcall Path_JoinParts(char *destination, const char *root, const char *first,
                               const char *second, const char *name, const char *extension);
void *__fastcall Igievnt_CreateTextFileList(int zoneId, const char *path,
                                                   const char *fallbackTitle);

void __fastcall IgiDisp_DrawListTextItem(int, int, int, char *, void *, int, int, const GraphClipRect *);
void __fastcall IgiDisp_DrawBuildIcon(int, int, int, int, void *, int, int, int);
void __fastcall IgiDisp_DrawBuildButton(int, int, int, int, void *, int, int, int);
}

extern "C" void __fastcall IgiEvnt_InitListBoxes(void)
{
    char messagesPath[260];

    g_igiBuildListBoxes[0] = ListBox_Create(
        zones[0x2c].rect.x1, zones[0x2c].rect.y1,
        zones[0x2c].rect.x2, zones[0x2c].rect.y2 + 1,
        0, 50, (void *)IgiDisp_DrawBuildIcon, 0);
    ListBox_SetColumns(g_igiBuildListBoxes[0], 3, 64);

    g_igiBuildListBoxes[1] = ListBox_Create(
        zones[0x2c].rect.x1, zones[0x2c].rect.y1,
        zones[0x2c].rect.x2, zones[0x2c].rect.y2 + 1,
        0, 50, (void *)IgiDisp_DrawBuildButton, 0);
    ListBox_SetColumns(g_igiBuildListBoxes[1], 3, 64);

    g_igiBuildListBoxes[2] = ListBox_Create(
        zones[0x2c].rect.x1, zones[0x2c].rect.y1,
        zones[0x2c].rect.x2, zones[0x2c].rect.y2 + 1,
        0, 50, (void *)IgiDisp_DrawBuildIcon, 0);
    ListBox_SetColumns(g_igiBuildListBoxes[2], 3, 64);

    g_igiBuildListBoxes[3] = ListBox_Create(
        zones[0x2c].rect.x1, zones[0x2c].rect.y1,
        zones[0x2c].rect.x2, zones[0x2c].rect.y2 + 1,
        0, 50, (void *)IgiDisp_DrawBuildButton, 0);
    ListBox_SetColumns(g_igiBuildListBoxes[3], 3, 64);

    g_igiTrailListBox = ListBox_Create(
        zones[0x42].rect.x1 + 1, zones[0x42].rect.y1 + 1,
        zones[0x42].rect.x2 - 1, zones[0x42].rect.y2 - 1,
        0, 12, (void *)IgiDisp_DrawListTextItem, 0);

    g_igiSaveListBox = ListBox_Create(
        zones[9].rect.x1 + 1, zones[9].rect.y1 + 1,
        zones[9].rect.x2 - 1, zones[9].rect.y2 - 1,
        0, 12, (void *)IgiDisp_DrawListTextItem, 0);

    g_igiCommListBox = ListBox_Create(
        zones[0x12].rect.x1 + 1, zones[0x12].rect.y1 + 1,
        zones[0x12].rect.x2 - 1, zones[0x12].rect.y2 - 1,
        0, 12, (void *)IgiDisp_DrawListTextItem, 0);

    if (!g_singleByteText) {
        Path_JoinParts(messagesPath, g_tacticsWorkingDirectory,
                       DR_STR(g_igiMessagesFirstPart, ""),
                       DR_STR(g_igiMessagesSecondPart, ""),
                       DR_STR(g_igiMessagesBaseName, "messages"),
                       DR_STR(g_igiMessagesExtension, ".txt"));
        zones[4].u.listBox = Igievnt_CreateTextFileList(
            4, messagesPath, DR_STR(g_igiMessagesFallbackTitle, "messages.txt"));
    }
}
