#pragma once

// RegionLabels pool node: GOG 2.1.0.46 RVAs 0x5ac90 and 0x5af90.
struct RegionFloodCell {
    unsigned short row;
    unsigned short column;
    RegionFloodCell *next;
};
