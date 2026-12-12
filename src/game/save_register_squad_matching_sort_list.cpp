// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x8b8e0, 0x8b9b0) (208 bytes), queue symbol @Save_RegisterSquadMatchingSortList@4.
// Source unit clues: Ai.c (Game_Assert at line 2843 with g_aiSquadMatchingSortListSourceFile
// "D:\Dev\Projects\DarkReign\Ai.c" and condition "the_sortlist->list[i]";
// called from Save_RegisterTeamGoalState at RVA 0x8bd30).
// Registers a squad-matching sort list for save-game serialization:
//   - SQUAD_MATCHINGSORTLISTHEADER (tag 0x74, 12 bytes) and its pointer array (tag 0x01)
//   - Each SQUAD_MATCHINGSORTLISTELEMENT (tag 0x75, 16 bytes) and its pointer slot
//   - Any squad_matching record (tag 0x86, 36 bytes) not yet flagged as registered (+0x20)

#include "retail_strings.h"
#include "save.h"

struct AiSquadMatching {
    void *primaryTarget;        // +0x00 (registered by Save_RegisterSquadMatching with tag 0x29)
    void *secondaryTarget;      // +0x04 (registered by Save_RegisterSquadMatching with tag 0x29)
    void *squad;                // +0x08 (registered by Save_RegisterSquadMatching with tag 0x76)
    unsigned char details[0x14];// +0x0c..+0x1f
    int alreadyRegistered;      // +0x20 (non-zero when already registered via goodMatchesList)
};

struct SquadMatchingSortListElement {
    AiSquadMatching *match;     // +0x00 (registered by Save_RegisterSquadMatchingSortListElement with tag 0x86)
    unsigned char sortData[0x0c];// +0x04..+0x0f
};

struct SquadMatchingSortListHeader {
    SquadMatchingSortListElement **list; // +0x00 (registered by Save_RegisterSquadMatchingSortListHeader with tag 0x01)
    int count;                           // +0x04
    int capacity;                        // +0x08
};

extern "C" {
// Claimed callees:
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);   // RVA 0x8e250

// Existing bound callees and strings:
void __fastcall Save_RegisterSquadMatching(AiSquadMatching *match);             // RVA 0x80e40
extern const char g_aiSquadMatchingSortListSourceFile[];                                // RVA 0x1ed6b8 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")

// Semantic aliases for Save.c dispatch-table pointer-registration handlers (previously provisional_80d70 / provisional_80d80):
void __fastcall Save_RegisterSquadMatchingSortListHeader(SquadMatchingSortListHeader *sortList);    // RVA 0x80d70 (tag 0x74)
void __fastcall Save_RegisterSquadMatchingSortListElement(SquadMatchingSortListElement *element);   // RVA 0x80d80 (tag 0x75)

// Unbound .data assertion condition string:
extern const char g_aiSquadMatchingSortListElementAssert[];                     // RVA 0x1ed6a0 ("the_sortlist->list[i]")
}

extern "C" void __fastcall Save_RegisterSquadMatchingSortList(SquadMatchingSortListHeader *sortList) {
    if (sortList != 0) {
        Save_RegisterSquadMatchingSortListHeader(sortList);
        Save_RegisterBlock(0, sortList, 0x74, sizeof(SquadMatchingSortListHeader));
        Save_RegisterBlock(0, sortList->list, 0x01, sortList->capacity * sizeof(SquadMatchingSortListElement *));
        for (int i = 0; i < sortList->count; ++i) {
            if (!sortList->list[i]) {
                DR_ASSERT_AT(2843, g_aiSquadMatchingSortListSourceFile, g_aiSquadMatchingSortListElementAssert, "the_sortlist->list[i]");
            }
            Save_RegisterPointer(&sortList->list[i], sortList->list[i], 0x75);
            Save_RegisterSquadMatchingSortListElement(sortList->list[i]);
            Save_RegisterBlock(0, sortList->list[i], 0x75, sizeof(SquadMatchingSortListElement));
            AiSquadMatching *match = sortList->list[i]->match;
            if (match != 0 && !match->alreadyRegistered) {
                Save_RegisterSquadMatching(match);
                Save_RegisterBlock(0, match, 0x86, sizeof(AiSquadMatching));
            }
        }
    }
}
