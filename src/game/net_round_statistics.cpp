// Independent reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA 0x1938c0.
// Names are provisional; counters have observed 32-bit unsigned arithmetic.
#include "game_report.h"
extern "C" {
extern unsigned int enabled;
extern unsigned int rounds;
extern unsigned int round_min;
extern unsigned int round_max;
extern unsigned int round_sum;
extern unsigned int net_min;
extern unsigned int net_max;
extern unsigned int net_sum;
extern const char source_path[];
extern const char title[];
extern const char rounds_text[];
extern const char samples_text[];
extern const char round_times[];
extern const char minimum[];
extern const char maximum[];
extern const char average[];
extern const char network_times[];
extern const char insufficient[];

#define CONTEXT(line) (g_reportFile = source_path, g_reportLine = (line))
void __fastcall provisional_Net_round_c_routine_at_0x1938c0() {
    if (enabled) {
        CONTEXT(148); Game_Report(4, title);
        CONTEXT(149); Game_Report(4, rounds_text, rounds);
        if (rounds > 10) {
            CONTEXT(153); Game_Report(4, samples_text, rounds - 10);
            CONTEXT(154); Game_Report(4, round_times);
            CONTEXT(155); Game_Report(4, minimum, round_min);
            CONTEXT(156); Game_Report(4, maximum, round_max);
            CONTEXT(157); Game_Report(4, average, round_sum / (rounds - 10));
            CONTEXT(158); Game_Report(4, network_times);
            CONTEXT(159); Game_Report(4, minimum, net_min);
            CONTEXT(160); Game_Report(4, maximum, net_max);
            CONTEXT(161); Game_Report(4, average, net_sum / (rounds - 10));
        } else {
            CONTEXT(165); Game_Report(4, insufficient);
        }
        enabled = 0;
    }
}
}
