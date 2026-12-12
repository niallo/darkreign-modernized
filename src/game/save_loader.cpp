#include "dr_types.h"
#include "save_block.h"
#include "save_type_descriptor.h"
#include "game_error.h"
#include "game_report.h"

extern "C" {
extern unsigned g_saveFlags;
extern const char g_saveUnknownType[], g_saveStrangePointerFile[], g_saveStrangePointerFormat[];
extern const char g_saveNullPointerFile[], g_saveNullPointerFormat[];
void __fastcall SavePtr_Append(void *const *);
void __fastcall Game_Assert(int, const char *, const char *);
SaveBlock *__fastcall SaveBlock_Allocate();
SaveBlock *__fastcall FirstGlobal();
SaveBlock *__fastcall NextBlock();
int __fastcall GlobalCount();
unsigned __fastcall BlockChecksum(void *, unsigned);
}

static inline const char *saveTypeName(int tag) {
    return tag >= 0 && tag < 0x9a ? g_saveTypeDescriptors[tag].name : g_saveUnknownType;
}

static inline void countType(int type) {
    if (type >= 0 && type < 154)
        ++g_saveTypeDescriptors[type].counts[1];
}

extern "C" {
extern const char readGlobalFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern const char readGlobalMessage[] = "- reading blocks (global)";
extern const char countMismatchFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern const char countMismatchMessage[] = "Global block count error. File=%d List=%d";
extern const char globalSyncFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern const char globalSyncMessage[] = "Save out of sync";
extern const char tagMismatchFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern const char tagMismatchMessage[] = "Global block type error. File=%d(%s) List=%d(%s)";
extern const char checksumFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern const char checksumMessage[] = "CRC fails for %d(%s)";
extern const char wrongListFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern const char wrongListMessage[] = "Local block?";
extern const char readLocalFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern const char readLocalMessage[] = "- reading blocks (local)";
extern const char localSyncFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern const char localSyncMessage[] = "Save out of sync";
extern const char allocationCondition[] = "n->data";
extern const char allocationFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";

unsigned ReadWord(void *in);
int ReadData(void *in, void *data, int size);
void *Game_Allocate(unsigned size);
void provisional_Saveblk_c_routine_at_0x65f40(SaveBlock *block);
void Save_RegisterRecord(int tag, void *address);
}

static inline unsigned recordSize(int tag) {
    return tag >= 0 && tag < 154 ? g_saveTypeDescriptors[tag].size : 0;
}

static inline void registerPointerSlot(void **slot) {
    void *value = *slot;
    const unsigned flags = g_saveFlags;
    if (flags & 4)
        return;
    unsigned word = reinterpret_cast<dr_uptr>(value);
    if ((flags & 2) && (word & 0xf0000000) && word != 0xffffffff) {
        g_errorFile = g_saveStrangePointerFile;
        g_errorLine = 1058;
        Game_Error(4, g_saveStrangePointerFormat, word, 1, saveTypeName(1));
    }
    if (!slot) {
        g_errorFile = g_saveNullPointerFile;
        g_errorLine = 1064;
        Game_Error(4, g_saveNullPointerFormat);
    }
    void *queuedSlot = slot;
    SavePtr_Append(&queuedSlot);
}

static inline void registerBlockRecords(SaveBlock *block) {
    unsigned offset = 0;
    do {
        if (block->tag == 1) {
            char *address = static_cast<char *>(block->data) + offset;
            registerPointerSlot(reinterpret_cast<void **>(address));
            offset += sizeof(void *);
        } else if (recordSize(block->tag)) {
            Save_RegisterRecord(block->tag, static_cast<char *>(block->data) + offset);
            offset += recordSize(block->tag);
        } else {
            offset = block->size;
        }
    } while (offset != block->size);
}

static inline void readFields(void *in, SaveBlock *block) {
    // Save_WriteBlocks reads the same packed word at offset 8 under VC4.2.
    block->metaWord = ReadWord(in);
    countType(block->tag);
}

extern "C" void provisional_sub_8d820(void *in) {
    g_reportFile = readGlobalFile;
    g_reportLine = 738;
    Game_Report(128, readGlobalMessage);
    int count = ReadWord(in);
    if (count != GlobalCount()) {
        g_reportFile = countMismatchFile;
        g_reportLine = 744;
        Game_Report(1, countMismatchMessage, count, GlobalCount());
    }
    for (SaveBlock *block = FirstGlobal(); block; block = NextBlock()) {
        if (block->mode & 1) {
            if (ReadWord(in) != 0x5a5a5a5a) {
                g_errorFile = globalSyncFile;
                g_errorLine = 755;
                Game_Error(4, globalSyncMessage);
            }
            int oldTag = block->tag;
            readFields(in, block);
            if (block->tag != oldTag) {
                g_reportFile = tagMismatchFile;
                g_reportLine = 764;
                Game_Report(1, tagMismatchMessage, block->tag, saveTypeName(block->tag),
                            oldTag, saveTypeName(oldTag));
            }
            *reinterpret_cast<unsigned *>(block->unknown04) = ReadWord(in);
            unsigned checksum = ReadWord(in);
            if (!(block->mode & 2)) {
                ReadData(in, block->data, block->size);
                if (BlockChecksum(block->data, block->size) != checksum) {
                    g_reportFile = checksumFile;
                    g_reportLine = 776;
                    Game_Report(1, checksumMessage, block->tag, saveTypeName(block->tag));
                }
            }
            registerBlockRecords(block);
        } else {
            g_reportFile = wrongListFile;
            g_reportLine = 810;
            Game_Report(1, wrongListMessage);
        }
    }
    count = ReadWord(in);
    g_reportFile = readLocalFile;
    g_reportLine = 816;
    Game_Report(128, readLocalMessage);
    while (count) {
        if (ReadWord(in) != 0x5a5a5a5a) {
            g_errorFile = localSyncFile;
            g_errorLine = 824;
            Game_Error(4, localSyncMessage);
        }
        SaveBlock *local = SaveBlock_Allocate();
        readFields(in, local);
        *reinterpret_cast<unsigned *>(local->unknown04) = ReadWord(in);
        ReadWord(in);
        local->data = Game_Allocate(local->size);
        if (!local->data)
            Game_Assert(837, allocationFile, allocationCondition);
        local->mode = 0;
        ReadData(in, local->data, local->size);
        provisional_Saveblk_c_routine_at_0x65f40(local);
        registerBlockRecords(local);
        --count;
    }
}
