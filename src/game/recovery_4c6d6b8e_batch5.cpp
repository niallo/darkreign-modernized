#include "dr_types.h"
#include <stdio.h>
// GOG 2.1.0.46 DKREIGN.EXE recovery. All addresses below are decoded-image RVAs.
#include "linklist.h"
#include "genllist_types.h"
#include "save.h"
#include "retail_strings.h"
#include "game_report.h"

struct ListCell { void *data; ListCell *next; ListCell *prev; };
// Matches the independently recovered view in save_register_special_forces_body.cpp.
struct AiSpecialForces {
    int id;
    LinkList units;
    int teamId;
    int areaWidth, areaHeight, areaX, areaY;
};
extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall Save_RegisterSpecialForcesBody(AiSpecialForces *force);
void __fastcall Save_RegisterSpecialForcesCllNode(ListCell *node);
void __fastcall Save_RegisterSpecialForcesCllHeader(LinkList *list);
void __fastcall Save_RegisterDataCllNodes(ListCell *node);
void * __fastcall Unit_FindByIdAndTeam(int id, int team);
extern int g_packOpenFromArchive;
FILE *g_packArchiveStream = {};
#ifndef DR_PORT_NATIVE
__declspec(dllimport) int __cdecl _fileno(FILE *stream);
#endif
#ifndef DR_PORT_NATIVE
__declspec(dllimport) int __cdecl fclose(FILE *stream);
#endif
__declspec(dllimport) int __cdecl sprintf(char *buffer, const char *format, ...);
extern int g_aiGroupIterationTeam, g_aiGroupIterationIndex;
extern int g_aiSpecialForceIterIndex;
extern AiSpecialForces *g_aiCurrentSpecialForce;
extern LinkList g_aiSpecialForces;
extern const char retail_source_path_001ecba8[];
extern const char g_aiGroupIterationTeamExpression[];
// Existing legacy bound strings retained to avoid duplicate-RVA aliases.
extern const char provisional_str_1ecbec[], provisional_str_1ecc04[];
extern const char retail_source_path_001ed6dc[];
extern const char g_aiMatrixIntegerFormat[], g_aiMatrixRowFormat[];
}

// RVA [0x85370,0x853d6), queue provisional_sub_85370.
// Save tag 0x69 RELEASESFGLLHEADER (20 bytes), links tag 0x6a (12 bytes).
extern "C" void __fastcall Save_RegisterReleasedSpecialForcesList(GenList *list) {
    Save_RegisterPointer(&list->head, list->head, 0x6a);
    Save_RegisterPointer(&list->curr, list->curr, 0x6a);
    Save_RegisterPointer(&list->tail, list->tail, 0x6a);
    Save_RegisterBlock(0, list, 0x69, sizeof(GenList));
    for (GenListNode *node = list->head; node; node = node->next) {
        Save_RegisterPointer(&node->next, node->next, 0x6a);
        Save_RegisterPointer(&node->prev, node->prev, 0x6a);
        Save_RegisterBlock(0, node, 0x6a, sizeof(GenListNode));
    }
}

// RVA [0x87da0,0x87de7), queue provisional_sub_87da0.
// Matching descriptor closes an archive member logically without closing the archive.
extern "C" void __fastcall Pack_CloseMemberStream(FILE *stream) {
    if (g_packOpenFromArchive) {
        int archiveDescriptor = _fileno(g_packArchiveStream);
        if (archiveDescriptor == _fileno(stream)) {
            g_packOpenFromArchive = 0;
            return;
        }
    }
    fclose(stream);
}

// RVA [0x8a7b0,0x8a822), queue provisional_sub_8a7b0. Ai.c line 1909.
extern "C" AiSpecialForces * __fastcall Ai_NextSpecialForceForTeam() {
    if (g_aiGroupIterationTeam == -1)
        DR_ASSERT_AT(1909, retail_source_path_001ecba8,
                     g_aiGroupIterationTeamExpression, "group_iteration_team != -1");
    int found = 0;
    AiSpecialForces *force;
    do {
        if (g_aiGroupIterationIndex >= g_aiSpecialForces.count) {
            found = 1;
            force = 0;
        } else {
            force = (AiSpecialForces *)List_At(&g_aiSpecialForces, g_aiGroupIterationIndex);
            if (force->teamId == g_aiGroupIterationTeam) found = 1;
            ++g_aiGroupIterationIndex;
        }
    } while (!found);
    return force;
}

// RVA [0x8a860,0x8a8b8), queue provisional_sub_8a860. Ai.c line 1955.
extern "C" void * __fastcall Ai_NextSpecialForceUnit() {
    if (!g_aiCurrentSpecialForce)
        DR_ASSERT_AT(1955, provisional_str_1ecc04, provisional_str_1ecbec,
                     "unit_iteration_group");
    if (g_aiCurrentSpecialForce->units.count <= g_aiSpecialForceIterIndex) return 0;
    return Unit_FindByIdAndTeam((dr_iptr)List_At(&g_aiCurrentSpecialForce->units,
                                           g_aiSpecialForceIterIndex++), -1);
}

// RVA [0x8c490,0x8c4fe), queue provisional_sub_8c490.
extern "C" void __fastcall Save_RegisterAiSpecialForces() {
    Save_RegisterSpecialForcesCllHeader(&g_aiSpecialForces);
    Save_RegisterBlock(1, &g_aiSpecialForces, 0x82, sizeof(LinkList));
    for (ListCell *node = g_aiSpecialForces.head; node; node = node->next) {
        Save_RegisterSpecialForcesCllNode(node);
        Save_RegisterBlock(0, node, 0x83, sizeof(ListCell));
        AiSpecialForces *force = (AiSpecialForces *)node->data;
        Save_RegisterSpecialForcesBody(force);
        Save_RegisterBlock(0, force, 0x84, sizeof(AiSpecialForces));
        Save_RegisterDataCllNodes(force->units.head);
    }
}

// RVA [0x8c920,0x8c9ac), queue provisional_sub_8c920. Ai.c line 3410.
// Retail writes each %4d at four-byte strides, sharing the terminating NUL.
// Uninitialized buffer when columns <= 0 and overflow for oversized inputs are
// retail behavior; this reconstruction relies on the pinned VC4.2 profile.
extern "C" void __fastcall Ai_ReportIntegerMatrix(int **rows, int columns, int rowCount) {
    char buffer[2000];
    for (int row = 0; row < rowCount; ++row) {
        for (int column = 0; column < columns; ++column)
            sprintf(buffer + column * 4, DR_STR(g_aiMatrixIntegerFormat, "%4d"), rows[row][column]);
        g_reportFile = DR_STR(retail_source_path_001ed6dc, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 3410;
        Game_Report(128, DR_STR(g_aiMatrixRowFormat, "%s"), buffer);
    }
}
