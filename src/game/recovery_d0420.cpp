#include <stdio.h>
// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0xd0420, 0xd0489) (105 bytes).
// Queue symbol: provisional_sub_d0420.
// Writes a timed list block (current simulation tick, 16-bit record count,
// and each record via File_WriteListRecord) to a C FILE stream, then flushes.

struct FileListNode {
    FileListNode *next; // +0x00
};

struct FileListHeader {
    FileListNode *head;  // +0x00
    FileListNode *tail;  // +0x04
    int count;           // +0x08
};

extern "C" {
#ifndef DR_PORT_NATIVE
__declspec(dllimport) unsigned int __cdecl fwrite(const void *ptr, unsigned int size, unsigned int count, FILE *stream);
#endif
#ifndef DR_PORT_NATIVE
__declspec(dllimport) int __cdecl fflush(FILE *stream);
#endif

int __fastcall provisional_Shared_simulation_tick_getter_071b80(void); // RVA 0x71b80
void __fastcall File_WriteListRecord(FILE *stream, FileListNode *node); // RVA 0xd01c0

void __fastcall File_WriteTimedList(FILE *stream, FileListHeader *list) {
    unsigned short count = (unsigned short)list->count;
    if (count != 0) {
        int tick = provisional_Shared_simulation_tick_getter_071b80();
        fwrite(&tick, 1, 4, stream);
        fwrite(&count, 1, 2, stream);

        FileListNode *node = list->head;
        while (node != 0) {
            File_WriteListRecord(stream, node);
            node = node->next;
        }
    }
    fflush(stream);
}
}
