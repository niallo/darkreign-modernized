#include "retail_strings.h"

extern "C" {
__declspec(dllimport) int __cdecl sprintf(char *buffer, const char *format, ...);

// RVA 0xd6c90 (existing binding: _provisional_sub_d6c90): writes text to monochrome video memory at (col, row).
void __cdecl Monochrome_WriteAt(int col, int row, const char *text);

// RVA 0x1d183c (bound as _g_monochromeActive)
extern int g_monochromeActive;

// RVA 0x1d1840 (.data format string with CP437 glyphs: sum, mean, approx, down, up, spike)
extern char g_profileLineFormat[];

// Profiler statistics arrays (100 entries each, initialized at RVA 0x32e20)
extern unsigned int g_profileSampleCount[];   // RVA 0x2180e8
extern unsigned int g_profileMaxValue[];      // RVA 0x218278
extern unsigned int g_profileMinValue[];      // RVA 0x218408
extern unsigned int g_profileTotalValue[];    // RVA 0x218598
extern unsigned int g_profileSpikeValue[];    // RVA 0x218728
extern unsigned int g_profileSmoothedValue[]; // RVA 0x2188b8

// RVA 0x32e70, size 232 bytes (queue symbol: _provisional_sub_32e70)
void __cdecl Monochrome_ReportProfile(int row, const char *label, unsigned int sample) {
    char line[100];

    if (!g_monochromeActive) {
        return;
    }

    g_profileTotalValue[row] += sample;
    g_profileSampleCount[row]++;

    g_profileMinValue[row] = (g_profileMinValue[row] < sample) ? g_profileMinValue[row] : sample;
    g_profileMaxValue[row] = (g_profileMaxValue[row] > sample) ? g_profileMaxValue[row] : sample;

    unsigned int average = g_profileTotalValue[row] / g_profileSampleCount[row];

    g_profileSmoothedValue[row] = (g_profileSmoothedValue[row] * 244 + sample * 12) >> 8;

    if (sample > average * 2 + 1) {
        g_profileSpikeValue[row] = sample;
    }

    sprintf(
        line,
        DR_STR(g_profileLineFormat, "%-12s %7d %10d\xe4 %7d\xe6 %7d\xf7 %7d\x19 %7d\x18 %7d\x1e"),
        label,
        sample,
        g_profileTotalValue[row],
        average,
        g_profileSmoothedValue[row],
        g_profileMinValue[row],
        g_profileMaxValue[row],
        g_profileSpikeValue[row]
    );

    Monochrome_WriteAt(0, row, line);
}
}
