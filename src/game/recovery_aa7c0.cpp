#include <stdio.h>
#include "overlay_type.h"
#include "retail_strings.h"

/*
 * Retail RVA 0xaa7c0 (110 bytes), queue symbol provisional_sub_aa7c0.
 * Writes the scenario Thing (overlay) declarations section to a file stream.
 */

struct OverlayThingNode {
    int id;
#ifdef DR_PORT_LP64
    unsigned char pad04[116];
#else
    unsigned char pad04[0x48];
#endif
    int overlayTypeId;             // +0x4c (arm64: 120)
    int pad50;                     // +0x50 (arm64: 124)
    int posX;                      // +0x54 (arm64: 128)
    int posY;                      // +0x58 (arm64: 132)
    unsigned char pad5c[0x28];     // +0x5c..+0x83 (arm64: 136..175)
    OverlayThingNode *next;        // +0x84 (arm64: 176)
};

typedef OverlayType OverlayTypeEntry;

extern "C" {
#ifndef DR_PORT_NATIVE
__declspec(dllimport) int __cdecl fprintf(FILE *stream, const char *format, ...);
#endif

extern char g_tfscenThingSectionHeader[];
extern char g_tfscenOverlaysSubheader[];
extern char g_tfscenAddThingAtKeyword[];
extern char g_tfscenAddThingAtFormat[];
extern OverlayThingNode *statsEntryHead;
extern OverlayTypeEntry g_overlayTypes[];
}

extern "C" int __fastcall Tfscen_WriteOverlayThings(FILE *stream)
{
    OverlayThingNode *node;

    fprintf(stream, DR_STR(g_tfscenThingSectionHeader, ";\n; *** Thing (overlay) Declarations\n;\n"));
    fprintf(stream, DR_STR(g_tfscenOverlaysSubheader, ";\n; Overlays\n;\n"));

    for (node = statsEntryHead; node != 0; node = node->next) {
        if (node->overlayTypeId != -1) {
            fprintf(
                stream,
                DR_STR(g_tfscenAddThingAtFormat, "%s(%d %s %d %d)\n"),
                DR_STR(g_tfscenAddThingAtKeyword, "AddThingAt"),
                node->id,
                g_overlayTypes[node->overlayTypeId].name,
                node->posX,
                node->posY
            );
        }
    }

    return 1;
}
