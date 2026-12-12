#include <string.h>
#include "unit_id_handle.h"

#pragma intrinsic(strlen)

struct UnitListNode {
    UnitId id;
    UnitListNode* next;
};

struct UnitList {
    int count;
    UnitListNode* head;
    UnitListNode* tail;
};

struct StartListEntry {
    void* item;
    int count;
};

struct BlipCreateRecord {
    unsigned char reserved[0x1c];
    BlipCreateRecord* next;
};

struct BlipNode {
    unsigned char reserved[0x14];
    BlipNode* next;
};

struct RegionList {
    void *field0;
    void *field4;
    void *field8;
    int currentIndex;
    int minIndex;
};

struct RegionRecord {
    int id;
};

struct GameMsgSoundState {
    int instance;
    int volume;
    int flags;
    void* resource;
};

struct GameMsgVariant {
    GameMsgSoundState sound;
    GameMsgVariant* next;
};

struct GameMsgDefinition {
    char name[64];
    int timingMode;
    GameMsgVariant* variants;
    unsigned char queueSound;
    int soundType;
    unsigned char useMultilingualString;
    void* blip;
    char text[256];
    int delay;
    unsigned lastPlayedTime;
    GameMsgDefinition* next;
};

struct SaveBlockTreeNode {
    unsigned int field0;
    unsigned int idFlags;
    unsigned int field8;
    unsigned int fieldC;
    SaveBlockTreeNode* left;
    SaveBlockTreeNode* right;
};

extern "C" {
    extern UnitListNode* g_unitListFreeList;

    void* __fastcall List_Create(void);
    void* __fastcall Game_Allocate(unsigned int size);
    void __fastcall List_Prepend(void* list, void* item);
    extern void* startLists[6];

    void __fastcall Game_FreeSlot(void** slot);
    BlipCreateRecord *blipRecordCreateHead = {};
    extern BlipNode* provisional_blip_head;

    void __fastcall provisional_sub_6ac30(RegionList* list);
    RegionRecord* __fastcall GLL_GetCurrentReference(RegionList* list);
    void __fastcall provisional_sub_6ae90(RegionList* list);
    extern RegionList* regions_330334;

    extern int g_defensiveClasses;
    extern char* g_damageDefenses[];
    __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

    void __fastcall provisional_sub_33ac0(void* queue);
    extern unsigned char g_messageSoundQueue[];
    extern GameMsgDefinition* g_gamemsgDefinitions;
}

// Retail RVA 0x53d10 (95 B), provisional @provisional_ListPop@12
extern "C" int __fastcall UnitList_PopFront(UnitList* list, void** outUnitPtr, unsigned int* outUnitId) {
    UnitListNode* node = list->head;
    if (node != 0) {
        if (outUnitId) *outUnitId = static_cast<unsigned int>(node->id.id);
        if (outUnitPtr) *outUnitPtr = node->id.unit;
        list->head = node->next;
        if (list->head == 0) {
            list->tail = 0;
        }

        node->next = 0;
        UnitId_Clear(&node->id);
        node->next = g_unitListFreeList;
        g_unitListFreeList = node;
        list->count--;
        return 1;
    }
    return 0;
}

// Retail RVA 0x55130 (89 B), provisional @provisional_sub_55130@12
extern "C" void __fastcall StartList_AddEntry(int teamIndex, void* item, int count) {
    if (item != 0 && count > 0 && teamIndex >= 0 && teamIndex < 6) {
        if (startLists[teamIndex] == 0) {
            startLists[teamIndex] = List_Create();
        }
        StartListEntry* entry = (StartListEntry*)Game_Allocate(sizeof(StartListEntry));
        entry->item = item;
        entry->count = count;
        List_Prepend(startLists[teamIndex], entry);
    }
}

// Retail RVA 0x55fa0 (88 B), provisional @provisional_sub_55fa0@0
extern "C" void __fastcall Blip_ClearLists(void) {
    BlipCreateRecord* createCur = blipRecordCreateHead;
    blipRecordCreateHead = 0;
    while (createCur != 0) {
        BlipCreateRecord* toFree = createCur;
        createCur = createCur->next;
        Game_FreeSlot((void**)&toFree);
    }

    BlipNode* blipCur = provisional_blip_head;
    provisional_blip_head = 0;
    while (blipCur != 0) {
        BlipNode* toFree = blipCur;
        blipCur = blipCur->next;
        Game_FreeSlot((void**)&toFree);
    }
}

// Retail RVA 0x56320 (90 B), @Region_FindById@4
extern "C" RegionRecord* __fastcall Region_FindById(int regionId) {
    provisional_sub_6ac30(regions_330334);
    while (regions_330334->currentIndex >= regions_330334->minIndex &&
           regions_330334->currentIndex != 0) {
        RegionRecord* rec = GLL_GetCurrentReference(regions_330334);
        if (rec->id == regionId) {
            return rec;
        }
        provisional_sub_6ae90(regions_330334);
    }
    return 0;
}

// Retail RVA 0x57aa0 (88 B), @Textfile_FindDefense@4
extern "C" int __fastcall Textfile_FindDefense(char* name) {
    if (strlen(name) > 0x3f) {
        name[0x3f] = '\0';
    }
    for (int i = 0; i < g_defensiveClasses; i++) {
        if (_stricmp(name, g_damageDefenses[i]) == 0) {
            return i;
        }
    }
    return -1;
}

// Retail RVA 0x63a50 (93 B), provisional @provisional_sub_63a50@0
extern "C" void __fastcall GameMsg_Shutdown(void) {
    provisional_sub_33ac0(g_messageSoundQueue);

    GameMsgDefinition* defCur = g_gamemsgDefinitions;
    g_gamemsgDefinitions = 0;
    while (defCur != 0) {
        GameMsgDefinition* defToFree = defCur;
        defCur = defCur->next;
        GameMsgVariant* varCur = defToFree->variants;
        while (varCur != 0) {
            GameMsgVariant* varToFree = varCur;
            varCur = varCur->next;
            Game_FreeSlot((void**)&varToFree);
        }
        Game_FreeSlot((void**)&defToFree);
    }
}

// Retail RVA 0x65a40 (103 B), @SaveBlock_RotateById@8
extern "C" SaveBlockTreeNode* __fastcall SaveBlock_RotateById(SaveBlockTreeNode* keyNode, SaveBlockTreeNode* parent) {
    SaveBlockTreeNode* child;
    SaveBlockTreeNode* rotated;

    if ((keyNode->idFlags & 0xfffffU) < (parent->idFlags & 0xfffffU)) {
        child = parent->left;
    } else {
        child = parent->right;
    }

    if ((keyNode->idFlags & 0xfffffU) < (child->idFlags & 0xfffffU)) {
        rotated = child->left;
        child->left = rotated->right;
        rotated->right = child;
    } else {
        rotated = child->right;
        child->right = rotated->left;
        rotated->left = child;
    }

    if ((keyNode->idFlags & 0xfffffU) < (parent->idFlags & 0xfffffU)) {
        parent->left = rotated;
    } else {
        parent->right = rotated;
    }

    return rotated;
}
