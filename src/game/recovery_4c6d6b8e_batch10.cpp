#include "retail_strings.h"
#include "game_report.h"

extern "C" {
void __fastcall Optical_InitDriveFlags(void);
unsigned char __fastcall Optical_GetSelectedDrive(void);
int __fastcall Optical_ProbeVolumeLabel(const char *label);
extern const char g_shellStrDkreign[];
extern const char g_shellStrSourcePath[];
extern const char g_shellStrNoCdFound[];
// Existing binding retail_source_path_0020ee74 needs C COFF underscore
// canonicalization by the parent; retain its identity rather than name an alias.
extern const char retail_source_path_0020ee74[];
extern const char g_shellStrCdOnDrive[];
}

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1870d0, 107 bytes.
// Queue provenance: provisional_sub_1870d0. shell.c lines 6083/6089.
extern "C" void __cdecl Shell_ReportInitialCdProbe(void)
{
    Optical_InitDriveFlags();
    if (!Optical_ProbeVolumeLabel(DR_STR(g_shellStrDkreign, "Dkreign"))) {
        g_reportFile = DR_STR(g_shellStrSourcePath, "D:\\Dev\\Projects\\DarkReign\\Shell\\shell.c");
        g_reportLine = 0x17c3;
        Game_Report(0x200, DR_STR(g_shellStrNoCdFound, "Couldn't find the Dark Reign CD on first look!"));
    } else {
        g_reportFile = DR_STR(retail_source_path_0020ee74, "D:\\Dev\\Projects\\DarkReign\\Shell\\shell.c");
        g_reportLine = 0x17c9;
        Game_Report(0x200, DR_STR(g_shellStrCdOnDrive, "Dark Reign CD on drive %c!"), (unsigned int)Optical_GetSelectedDrive());
    }
}

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x18c180, 138 bytes.
// Queue provenance: provisional_sub_18c180. Fastcall ECX=input, EDX=size,
// stack=output; ret 4. Flags are consumed least-significant bit first.
// Backreferences use a signed 12-bit displacement and length 3..18.
// Copy forwards byte-by-byte to preserve overlapping backreferences.
extern "C" unsigned int __fastcall LzStream_Decode(const unsigned char *input, unsigned int size, unsigned char *output)
{
    const unsigned char *end = input + size;
    unsigned char *start = output;
    unsigned int flags = 1;
    while (input != end) {
        if (flags == 1)
            flags = *input++ | 0x100;
        if (flags & 1) {
            *output++ = *input++;
        } else {
            int displacement = *input++ | 0xfffff000;
            int lengthCode = *input++;
            unsigned char *copy = output + (displacement | (lengthCode << 8));
            unsigned char *copyEnd = copy + (lengthCode >> 4) + 3;
            do {
                *output++ = *copy++;
            } while (copy != copyEnd);
        }
        flags >>= 1;
    }
    return output - start;
}
