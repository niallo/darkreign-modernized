#pragma once

// Ai.c save records: TEAM_MAPGRIDSORTLISTHEADER (0x72, 12 bytes),
// TEAM_MAPGRIDSORTENTRY (0x73, 16 bytes).  Layout is corroborated by
// Save_RegisterTeamMapGridSortList at RVA 0x8b850 in GOG 2.1.0.46.
struct TeamMapGridSortEntry {
    unsigned char raw[0x10];
};

struct TeamMapGridSortListHeader {
    TeamMapGridSortEntry **list;
    int count;
    int capacity;
};

extern "C" void __fastcall Save_RegisterTeamMapGridSortListArray(
    TeamMapGridSortListHeader *list);
