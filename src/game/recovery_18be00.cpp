/* GOG 2.1.0.46 DKREIGN.EXE RVA 0x18be00..0x18be2d (45 bytes).
 * Queue provenance: provisional_sub_18be00. Semantic name is reconstructed.
 * Unmaps a memory-mapped file view and closes its mapping and file handles.
 */

struct MappedFile {
    void *fileHandle;
    void *mappingHandle;
    void *viewBase;
};

extern "C" {
__declspec(dllimport) int __stdcall UnmapViewOfFile(const void *baseAddress);
__declspec(dllimport) int __stdcall CloseHandle(void *handle);
}

extern "C" void __fastcall MappedFile_Close(MappedFile *self) {
    if (self->viewBase != 0) {
        UnmapViewOfFile(self->viewBase);
        CloseHandle(self->mappingHandle);
        CloseHandle(self->fileHandle);
        self->viewBase = 0;
    }
}
