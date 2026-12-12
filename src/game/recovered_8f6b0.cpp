// Save_WriteGame, RVA 0x8f6b0. Write the complete stream before replacing
// the last good save, including when the user confirms an overwrite.
#include <stdio.h>
#include "game_paths.h"
#include "game_report.h"
#include "header_settings.h"
#include "native_save_format.h"
#include "save_type_descriptor.h"
#include "vfs.h"

extern "C" {
unsigned long __stdcall timeGetTime();
extern unsigned g_gameTick;
extern SaveHeaderSettings headerSettings;
extern const char savingFile[], savingMessage[], endComment[];
extern const char timingFile[], timingMessage[], completedFile[], completedMessage[];
int __fastcall Debug_ValidateTrackedAllocations();
void *__fastcall provisional_sub_325a0();
int __fastcall CFile_OpenWrite(void *, const char *, int);
int __fastcall CFile_Close(void *);
void __fastcall provisional_sub_32610(void *);
void __cdecl WriteComment(void *, const char *, ...);
int __fastcall Save_WriteHeader(void *, int);
int __fastcall provisional_SaveBody_8ee60(void *, NativeSave::WriteResult *);
}

extern "C" int __fastcall provisional_Save_c_routine_at_0x8f6b0(const char *path, int argument) {
    if (!path || (!argument && g_gameTick > NativeSave::kMaxReplayTicks)) return 0;
    const auto destination = dr_vfs_resolve_write(path);
    if (destination.empty()) return 0;
    unsigned long start = timeGetTime();
    g_reportFile = savingFile; g_reportLine = 1696;
    Game_Report(4, savingMessage);
    Debug_ValidateTrackedAllocations();
    Save_ResetTypeCounts();
    NativeSave::WriteResult result{};
    const bool success = replaceFileAtomically(destination, [&](const std::filesystem::path &temp) {
        const auto filename = temp.string();
        void *out = provisional_sub_325a0();
        if (!out) return false;
        bool written = false;
        if (CFile_OpenWrite(out, filename.c_str(), 0)) {
            written = Save_WriteHeader(out, argument) &&
                      (headerSettings.missionFlag || provisional_SaveBody_8ee60(out, &result));
            WriteComment(out, endComment);
            written = CFile_Close(out) && written;
        }
        provisional_sub_32610(out);
        return written;
    });
    unsigned long elapsed = timeGetTime() - start;
    g_reportFile = timingFile; g_reportLine = 1729;
    Game_Report(128, timingMessage, elapsed * 0.001f);
    Debug_ValidateTrackedAllocations();
    if (!success) {
        fprintf(stderr, "[lp64-save] could not replace %s\n", path);
        return 0;
    }
    if (result.payloadSize) {
        const auto &hdr = result.header;
        fprintf(stderr,
                "[lp64-save] saved tick=%u viewTeam=%d cam=(%d,%d) units=%u buildings=%u bytes=%u crc=0x%08x\n",
                hdr.gameTick, hdr.viewTeam, hdr.mapViewX, hdr.mapViewY,
                hdr.unitCount, hdr.buildingCount, result.payloadSize, result.crc);
    }
    g_reportFile = completedFile; g_reportLine = 1731;
    Game_Report(4, completedMessage);
    return 1;
}
