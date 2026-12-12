/*
 * Reconstructed from DKREIGN.EXE (GOG 2.1.0.46)
 * RVA: 0x000552a0, Size: 138 bytes (0x8a)
 * Source file clue: D:\Dev\Projects\DarkReign\Mp_teams.c
 * Provisional queue symbol: provisional_sub_552a0
 */

struct MpStartUnitEntry {
    int unitType;
    int count;
};

struct MpStartList {
    void *head;
    void *tail;
    int count;
};

extern "C" {
extern int startListIndex[];
extern MpStartList *startLists[];

MpStartUnitEntry * __fastcall List_At(MpStartList *list, int index);
void __fastcall Unit_SpawnAtRandomTile(int teamIndex, int unitType);
}

extern "C" int __fastcall MpTeams_SpawnStartingUnits(int teamIndex)
{
    int i;
    int j;
    MpStartUnitEntry *entry;

    if (startLists[startListIndex[teamIndex]] == 0)
    {
        return -1;
    }

    for (i = 0; i < startLists[startListIndex[teamIndex]]->count; i++)
    {
        entry = List_At(startLists[startListIndex[teamIndex]], i);
        for (j = 0; j < entry->count; j++)
        {
            Unit_SpawnAtRandomTile(teamIndex, entry->unitType);
        }
    }

    return 0;
}
