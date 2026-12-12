#include "game_tables.h"
#include <cstddef>

// Each path ends at its own cell in a 20x20 quadrant. Encode only the
// steps from the first occluder to the destination. E advances a column,
// S a row and D both. The two sweeps break ties on opposite sides.
namespace {

template <int N>
struct Shadows {
    SpanGrid spans{};
    std::array<unsigned short, N> cells{};

    constexpr Shadows(const char *const (&paths)[400]) {
        int next = 0;
        for (int cell = 0; cell < 400; ++cell) {
            const char *path = paths[cell];
            int start = next;
            while (*path) {
                ++next;
                ++path;
            }
            int position = cell;
            for (int i = next; i > start; --i) {
                cells[i] = position;
                char step = *--path;
                position -= step == 'D' ? 21 : step == 'S' ? 20 : 1;
            }
            cells[start] = position;
            spans[cell / 20][cell % 20] = {start, ++next - start};
        }
    }
};

constexpr const char *pathsA[400] = {
    "", "E", "E", "E", "E", "E", "E", "E", "E", "E",
    "E", "E", "E", "E", "E", "E", "E", "E", "E", "E",
    "S", "D", "E", "E", "E", "DEEE", "E", "DEEEE", "E", "DEEEEE",
    "E", "DEEEEEE", "E", "DEEEEEEE", "E", "DEEEEEEEE", "E", "DEEEEEEEEE", "E", "DEEEEEEEEEE",
    "S", "S", "D", "E", "E", "DEE", "DEE", "DEE", "E", "DEEE",
    "DEEE", "EDEEE", "E", "DEEEE", "EDEEEE", "EEDEEEE", "E", "EDEEEEE", "EEDEEEEE", "EEEDEEEEE",
    "S", "S", "S", "D", "E", "DE", "E", "DEDEE", "DEE", "DEE",
    "EDEE", "DEE", "E", "DEEE", "EDEEE", "EDEEE", "EEDEEE", "EDEEE", "E", "EDEEEE",
    "S", "S", "S", "S", "D", "E", "DE", "DE", "E", "DEDEDEE",
    "DEDEE", "DEDEEDEE", "DEE", "DEE", "DEEEDEE", "DEE", "E", "DEEE", "DEEE", "DEEEEDEEE",
    "S", "DSSS", "DSS", "DS", "S", "D", "E", "DE", "DE", "DE",
    "E", "DEDEDEDEE", "DEDEE", "DEDEE", "DEE", "DEE", "EDEEDEE", "DEEDEEEDEE", "EDEE", "DEE",
    "S", "S", "DSS", "S", "DS", "S", "D", "E", "DE", "DDEDE",
    "DDEDEDE", "DE", "E", "DEDEDEDEDEE", "DEDEDEE", "DEDEE", "DEE", "DEDEEDEEDEE", "DEE", "DEE",
    "S", "DSSSS", "DSS", "DSDSS", "DS", "DS", "S", "D", "E", "DDE",
    "DDEDE", "DDEDE", "DE", "DE", "E", "DEDEDEDEDEDEE", "DEDEDEE", "DEDEDEEDEDEE", "DEEDEDEE", "DEDEEDEE",
    "S", "S", "S", "DSS", "S", "DS", "DS", "S", "D", "E",
    "DDE", "DDDEDE", "DDEDDEDE", "DDEDDEDEDE", "DDEDEDEDE", "DE", "E", "DEDEDEDEDEDEDEE", "DEDEDEDEE", "DEDEDEE",
    "S", "DSSSSS", "DSSS", "DSS", "DSDSDSS", "DS", "DDSDS", "DDS", "S", "D",
    "E", "DDE", "DDDEDE", "DDDEDDEDE", "DDEDE", "DDEDEDDEDEDE", "DE", "DE", "E", "DEDEDEDEDEDEDEDEE",
    "S", "S", "DSSS", "SDSS", "DSDSS", "S", "DDSDSDS", "DDSDS", "DDS", "S",
    "D", "E", "DDE", "DDDEDDE", "DDEDDDEDE", "DDEDDEDDEDE", "DDEDDEDEDE", "DDEDEDE", "DDEDEDEDEDE", "DE",
    "S", "DSSSSSS", "SDSSS", "DSS", "DSDSSDSS", "DSDSDSDSS", "DS", "DDSDS", "DDDSDS", "DDS",
    "S", "D", "E", "DDDE", "DDDEDDE", "DDDEDDDEDE", "DDDEDDEDDEDE", "DDEDDEDE", "DDEDDEDEDDEDEDE", "DDEDEDDEDEDEDE",
    "S", "S", "S", "S", "DSS", "DSDSS", "S", "DS", "DDSDDSDS", "DDDSDS",
    "DDS", "S", "D", "E", "DDDE", "DDDDEDDE", "DDDEDDDEDE", "DDEDDEDDDEDE", "DDEDDEDDEDDEDE", "DDEDDEDEDDEDE",
    "S", "DSSSSSSS", "DSSSS", "DSSS", "DSS", "DSDSS", "DSDSDSDSDSS", "DS", "DDSDDSDSDS", "DDDSDDSDS",
    "DDDSDDS", "DDDS", "S", "D", "E", "DDDE", "DDDDEDDE", "DDDEDDDEDDE", "DDDEDDEDDDEDE", "DDEDDDEDDEDDEDE",
    "S", "S", "SDSSSS", "SDSSS", "DSSSDSS", "DSS", "DSDSDSS", "S", "DDSDSDSDS", "DDSDS",
    "DDSDDDSDS", "DDDSDDS", "DDDS", "S", "D", "E", "DDDE", "DDDDDEDDE", "DDDDEDDDEDDE", "DDDEDDDEDDDEDE",
    "S", "DSSSSSSSS", "SSDSSSS", "SDSSS", "DSS", "DSS", "DSDSS", "DSDSDSDSDSDSS", "DS", "DDSDSDDSDSDS",
    "DDSDDSDDSDS", "DDDSDDDSDS", "DDDDSDDS", "DDDS", "S", "D", "E", "DDDDE", "DDDDDEDDE", "DDDEDDDDEDDE",
    "S", "S", "S", "SSDSSS", "S", "SDSSDSS", "DSS", "DSDSDSS", "S", "DS",
    "DDSDDSDSDS", "DDDSDDSDDSDS", "DDDSDDDSDS", "DDDDSDDS", "DDDS", "S", "D", "E", "DDDDE", "DDDDDEDDDE",
    "S", "DSSSSSSSSS", "SDSSSSS", "SDSSS", "DSSS", "DSSDSSSDSS", "DSDSSDSSDSS", "DSDSDSSDSDSS", "DSDSDSDSDSDSDSS", "DS",
    "DDSDSDS", "DDSDDSDS", "DDSDDSDDDSDS", "DDDSDDDSDDS", "DDDDDSDDS", "DDDDS", "S", "D", "E", "DDDDE",
    "S", "S", "SSDSSSSS", "S", "DSSS", "SDSS", "DSS", "DSSDSDSS", "DSDSDSDSS", "S",
    "DDSDSDSDSDS", "DDSDDSDSDDSDSDS", "DDSDDSDDSDDSDS", "DDDSDDSDDDSDS", "DDDDSDDDSDDS", "DDDDDSDDS", "DDDDS", "S", "D", "E",
    "S", "DSSSSSSSSSS", "SSSDSSSSS", "SDSSSS", "DSSSSDSSS", "DSS", "DSS", "DSDSSDSS", "DSDSDSS", "DSDSDSDSDSDSDSDSS",
    "DS", "DDSDSDDSDSDSDS", "DDSDDSDSDDSDS", "DDSDDDSDDSDDSDS", "DDDSDDDSDDDSDS", "DDDSDDDDSDDS", "DDDDDSDDDS", "DDDDS", "S", "D"
};
constexpr Shadows<2268> sweepA(pathsA);

constexpr const char *pathsB[400] = {
    "", "E", "E", "E", "E", "E", "E", "E", "E", "E",
    "E", "E", "E", "E", "E", "E", "E", "E", "E", "E",
    "S", "D", "D", "D", "D", "E", "DE", "E", "DEE", "E",
    "DEEE", "E", "DEEEE", "E", "DEEEEE", "E", "DEEEEEE", "E", "DEEEEEEE", "E",
    "S", "D", "D", "D", "D", "ED", "EED", "EEED", "EED", "E",
    "EEEDE", "EEEEDE", "EEEDE", "E", "EEEEDEE", "EEEEEDEE", "EEEEDEE", "E", "EEEEEDEEE", "EEEEEEDEEE",
    "S", "D", "D", "D", "D", "EDD", "D", "ED", "ED", "EED",
    "EED", "EEED", "EED", "E", "EEDE", "EEEDE", "EEEDE", "EEEEDE", "EEEDE", "E",
    "S", "D", "D", "D", "D", "D", "D", "EDEDD", "D", "ED",
    "EEDED", "EED", "EED", "EEEDEED", "EEED", "EEED", "EED", "E", "EEEDEEEDE", "EEEDE",
    "S", "S", "SD", "SDD", "D", "D", "D", "D", "D", "EDEDEDD",
    "D", "ED", "ED", "EEDEEDED", "EDEED", "EED", "EED", "EEDEEED", "EEDEEED", "EEED",
    "S", "DS", "SSD", "D", "D", "D", "D", "D", "D", "EDDD",
    "EDD", "EDEDEDEDD", "D", "ED", "EEDEDED", "EEDED", "EEDED", "EED", "EED", "EEEDEEDEED",
    "S", "S", "SSSD", "SD", "SDSDD", "D", "D", "D", "D", "EDDDDD",
    "D", "EDEDDD", "EDD", "EDEDEDEDEDD", "D", "ED", "ED", "EEDED", "EEDED", "EED",
    "S", "DSS", "SSD", "SD", "D", "D", "D", "D", "D", "D",
    "D", "EDDDD", "EDDEDDD", "EDD", "EDEDD", "EDEDEDEDEDEDD", "D", "ED", "EEDEDEDED", "EEDEDEEDEDED",
    "S", "S", "S", "SSD", "SD", "SDSDSDD", "SDDD", "SDDDDD", "D", "D",
    "D", "D", "D", "EDDD", "EDEDDEDDD", "EDEDDEDD", "EDEDD", "EDEDEDEDEDEDEDD", "D", "ED",
    "S", "DSSS", "SSSDS", "SSD", "SSDSD", "D", "SDD", "D", "D", "D",
    "D", "D", "D", "EDDDEDDDDD", "EDDEDDDD", "EDDEDDEDDD", "EDEDDD", "EDEDEDDEDD", "EDEDEDD", "EDEDEDEDEDEDEDEDD",
    "S", "S", "SSSSDS", "SSSD", "SSD", "SD", "SDSDSDSDD", "SDSDDD", "SDDDD", "D",
    "D", "D", "D", "EDDDDDDDD", "D", "EDDDEDDDD", "EDDD", "EDDEDEDDEDDD", "EDD", "EDEDD",
    "S", "DSSSS", "SSSDS", "SSD", "SSD", "SD", "D", "SDD", "SDDSDDD", "D",
    "D", "D", "D", "D", "D", "EDDDDEDDDDDD", "D", "EDDEDDEDDDD", "EDDEDDEDDEDDD", "EDEDDEDDEDEDDD",
    "S", "S", "S", "S", "SSSDSSD", "SSDSSDSD", "SD", "SDSDSDSDSDD", "SDD", "SDDD",
    "SDDDSDDDDD", "SDDDDDDDD", "D", "D", "D", "D", "D", "EDDDEDDDEDDDDD", "EDDEDDDEDDDD", "EDDEDDD",
    "S", "DSSSSS", "SSSSDSS", "SSDS", "SSSD", "SDSSD", "SSDSDSD", "D", "SDSDD", "SDSDDSDDD",
    "SDDSDDDD", "D", "D", "D", "D", "D", "D", "EDDDDDDD", "EDDDEDDDDEDDDDD", "EDDDEDDDEDDDD",
    "S", "S", "SSSSSDSS", "SSSDS", "SSSD", "SSD", "SSDSD", "SD", "SDSDSDSDSDSDD", "SDSDDSDD",
    "SDDSDDSDDD", "SDDDSDDDD", "SDDDDSDDDDDD", "D", "D", "D", "D", "EDDDDDDDDDDD", "D", "EDDDDEDDDEDDDDDD",
    "S", "DSSSSSS", "SSSSDSS", "SSSDS", "SSD", "SSD", "SSDSD", "SD", "D", "SDSDD",
    "SDSDDD", "SDDD", "D", "D", "D", "D", "D", "D", "D", "EDDDDDEDDDDDDDD",
    "S", "S", "S", "SSSSDS", "S", "SSDSSSD", "SSD", "SSDSD", "SD", "SDSDSDSDSDSDSDD",
    "SDSDSDDSDD", "SDDSDSDDSDDD", "SDDSDDSDDDD", "SDDDSDDDSDDDDD", "SDDDDDDD", "SDDDDDDDDDDD", "D", "D", "D", "D",
    "S", "DSSSSSSS", "SSSSSDSSS", "SSSDS", "SSSDSSSDS", "SSDSSSD", "SSD", "SSDSD", "SSDSDSDSD", "D",
    "SDSDSDD", "SDD", "SDDSDDSDDSDDD", "SDDSDDDSDDDD", "SDDDSDDDDSDDDDD", "D", "D", "D", "D", "D",
    "S", "S", "SSSSSSDSSS", "S", "SSSDS", "SSSD", "SSSDSSDSSD", "SSD", "SSDSDSSDSDSD", "SD",
    "SDSDSDSDSDSDSDSDD", "SDSDD", "SDSDDSDDSDSDDD", "SDDSDDD", "SDDDSDDDSDDDD", "SDDDDSDDDSDDDDDD", "SDDDDDSDDDDDDDD", "D", "D", "D"
};
constexpr Shadows<2002> sweepB(pathsB);
} // namespace

extern "C" {
extern const SpanGrid g_fogShadowIndexTableA = sweepA.spans;
extern const std::array<unsigned short, 2268> g_fogShadowCellIndicesA = sweepA.cells;
extern const SpanGrid g_fogShadowIndexTableB = sweepB.spans;
extern const std::array<unsigned short, 2002> g_fogShadowCellIndicesB = sweepB.cells;
}
