#include "dr_types.h"
#include "explosion.h"

extern "C" {
unsigned g_saveFlags;
}
extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterExplosionId(ExplosionId *ref) {
    if ((g_saveFlags & 2) && (!ref->explosion || ref->id != ref->explosion->id)) {
        ref->id = -1;
        ref->explosion = 0;
    }
    Save_RegisterPointer(&ref->explosion, ref->explosion, 0x0c);
}

extern "C" void __fastcall Save_RegisterExplosionAnimationPointers(ExplosionAnimation *entry) {
    Save_RegisterPointer(&entry->display, entry->display, 0x0b);
    Save_RegisterPointer(&entry->iterator.type, entry->iterator.type, 0x05);
    Save_RegisterPointer(&entry->iterator.span, entry->iterator.span, 0x30);
    Save_RegisterPointer(&entry->iterator.sprite, entry->iterator.sprite, 0x2d);
    Save_RegisterPointer(&entry->next, entry->next, 0x32);
    Save_RegisterPointer(&entry->previous, entry->previous, 0x32);
}

extern "C" void __fastcall Save_RegisterAnimIteratorPointers(AnimIterator *iterator) {
    Save_RegisterPointer(&iterator->type, iterator->type, 0x05);
    Save_RegisterPointer(&iterator->span, iterator->span, 0x30);
    Save_RegisterPointer(&iterator->sprite, iterator->sprite, 0x2d);
}

extern "C" void __fastcall Save_RegisterExplosionPointers(Explosion *entry) {
    Save_RegisterPointer(&entry->type, entry->type, 0x0e);
    Save_RegisterPointer(&entry->schedule, entry->schedule, 0x31);
    Save_RegisterPointer(&entry->animations, entry->animations, 0x32);
    if ((g_saveFlags & 2) && !unitPartIdMatches(&entry->attached)) {
        entry->attached.part = 0;
        entry->attached.id = -1;
    }
    Save_RegisterPointer(&entry->attached.part, entry->attached.part, 0x14);
    Save_RegisterPointer(&entry->sprite, entry->sprite, 0x2d);
    Save_RegisterPointer(&entry->previous, entry->previous, 0x0c);
    Save_RegisterPointer(&entry->next, entry->next, 0x0c);
}
#include "sortdisp.h"

extern "C" void __fastcall Save_RegisterSortDisplayPointers(SortDisplayElement *element) {
    Save_RegisterPointer(&element->next, element->next, 0x0b);
    Save_RegisterPointer(&element->previous, element->previous, 0x0b);
    Save_RegisterPointer(&element->drawNext, element->drawNext, 0x0b);
    Save_RegisterPointer(&element->drawPrevious, element->drawPrevious, 0x0b);
    Save_RegisterPointer(&element->sprite, element->sprite, 0x2d);
}

#include "save_block.h"

extern "C" {
SaveBlock *__fastcall SaveBlock_Allocate();
void __fastcall SaveBlock_AddOwned(SaveBlock *block);
void __fastcall SaveBlock_AddStatic(SaveBlock *block);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_saveBlockPointerCondition[] = "p";
extern const char g_saveBlockPointerFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
}

extern "C" void __fastcall Save_RegisterBlock(int mode, void *data, int tag, unsigned size) {
    SaveBlock *block = SaveBlock_Allocate();
    block->data = data;
    if (!data)
        Game_Assert(1092, g_saveBlockPointerFile, g_saveBlockPointerCondition);
    block->tag = static_cast<unsigned char>(tag);
    block->mode = mode;
    block->size = size;
    if (!mode)
        SaveBlock_AddOwned(block);
    else
        SaveBlock_AddStatic(block);
}

#include "game_error.h"
#include "save_type_descriptor.h"

extern "C" {
extern const char g_saveUnknownType[] = "Unknown Type";
extern const char g_saveStrangePointerFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern const char g_saveStrangePointerFormat[] = "Strange pointer: %08X Type=%d(%s)";
extern const char g_saveNullPointerFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern const char g_saveNullPointerFormat[] = "Null Pointer";
void __fastcall SavePtr_Append(void *const *slot);
}

static inline const char *saveTypeName(int tag) {
    return tag >= 0 && tag < 0x9a ? g_saveTypeDescriptors[tag].name : g_saveUnknownType;
}

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag) {
    const unsigned flags = g_saveFlags;
    if (flags & 4)
        return;

#ifndef DR_PORT_LP64
    const unsigned pointerWord = reinterpret_cast<dr_uptr>(value);
    if ((flags & 2) && (pointerWord & 0xf0000000) && pointerWord != 0xffffffff) {
        g_errorFile = g_saveStrangePointerFile;
        g_errorLine = 1058;
        Game_Error(4, g_saveStrangePointerFormat, pointerWord, tag, saveTypeName(tag));
    }
#else
    (void)value;
    (void)tag;
#endif

    if (!slot) {
        g_errorFile = g_saveNullPointerFile;
        g_errorLine = 1064;
        Game_Error(4, g_saveNullPointerFormat);
    }
    void *queuedSlot = slot;
    SavePtr_Append(&queuedSlot);
}

#include "game_report.h"
#include <stdio.h>

extern "C" {
extern char g_saveLogPath[0x104];
void __cdecl WriteComment(void *out, const char *format, ...);
void WriteWord(void *out, unsigned value);
void WriteData(void *out, void *data, unsigned size);
unsigned BlockChecksum(void *data, unsigned size);
SaveBlock *FirstGlobal();
SaveBlock *FirstLocal();
SaveBlock *NextBlock();
int GlobalCount();
int TotalCount();
}
extern "C" char dumpOffset[] = "-> %06X : ";
extern "C" char dumpByte[] = "%02X ";
extern "C" char dumpNext[] = "\n-> %06X : ";
extern "C" char dumpEnd[] = "\n";
extern "C" char writeMode[] = "w";
extern "C" char startFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern "C" char startMessage[] = "- writing blocks";
extern "C" char bodyTitle[] = "Body:\n";
extern "C" char globalsComment[] = "Globals: %d\n";
extern "C" char globalsLog[] = "Globals: %5d\n";
extern "C" char staticGlobal[] = " (Static)";
extern "C" char emptyGlobal[] = "";
extern "C" char globalFormat[] = "-%6u Block: %4u i%08X t%02d %25s CRC: %08X%s\n";
extern "C" char unexpectedFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern "C" char unexpectedLocal[] = "Local block?";
extern "C" char globalCountFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern "C" char globalCountError[] = "Count/node error (%d)";
extern "C" char localsComment[] = "Locals: %d\n";
extern "C" char localsLog[] = "Locals: %5d\n";
extern "C" char staticLocal[] = " (Static)";
extern "C" char emptyLocal[] = "";
extern "C" char localFormat[] = "-%6u Block: %4u i%08X t%02d %25s CRC: %08X%s\n";
extern "C" char localCountFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern "C" char localCountError[] = "Count/node error (%d)";

static inline unsigned packedFields(const SaveBlock *block) {
    // The pinned VC4.2 layout places the packed 32-bit field directly
    // after unknown04. The pinned compiler reads all 32 bits through
    // the byte storage and bitfields, including the two high bits.
    return block->metaWord;
}

static inline unsigned blockNumber(const SaveBlock *block) {
    return *reinterpret_cast<const unsigned *>(block->unknown04);
}

static inline void countType(int type) {
    if (type >= 0 && type < 154)
        ++g_saveTypeDescriptors[type].counts[1];
}

static inline void dumpBytes(FILE *log, void *buffer, int size) {
    unsigned char *data = static_cast<unsigned char *>(buffer);
    fprintf(log, dumpOffset, 0);
    for (int i = 0; i < size; ++i) {
        fprintf(log, dumpByte, *data++);
        if ((i & 15) == 15)
            fprintf(log, dumpNext, i + 1);
    }
    fprintf(log, dumpEnd);
}

extern "C" void Save_WriteBlocks(void *out) {
    // VC4.2 loads a spare stack slot on the disabled branch. Uses of the
    // handle require the logging bit to stay set after fopen.
    FILE *log;
    if (g_saveFlags & 1)
        log = fopen(g_saveLogPath, writeMode);
    g_reportFile = startFile;
    g_reportLine = 909;
    Game_Report(128, startMessage);
    WriteComment(out, bodyTitle);
    int remaining = GlobalCount();
    WriteComment(out, globalsComment, remaining);
    WriteWord(out, remaining);
    if (g_saveFlags & 1)
        fprintf(log, globalsLog, remaining);

    int sequence;
    SaveBlock *block;
    block = FirstGlobal();
    for (sequence = 0; block; block = NextBlock()) {
        if (block->mode) {
            ++sequence;
            WriteWord(out, 0x5a5a5a5a);
            WriteWord(out, packedFields(block));
            countType(block->tag);
            WriteWord(out, blockNumber(block));
            unsigned crc = BlockChecksum(block->data, block->size);
            WriteWord(out, crc);
            if (g_saveFlags & 1)
                fprintf(log, globalFormat, sequence, block->size, blockNumber(block),
                        block->tag, saveTypeName(block->tag), block->mode & 2 ? 0 : crc,
                        block->mode & 2 ? staticGlobal : emptyGlobal);
            if (!(block->mode & 2))
                WriteData(out, block->data, block->size);
            --remaining;
        } else {
            g_reportFile = unexpectedFile;
            g_reportLine = 969;
            Game_Report(1, unexpectedLocal);
        }
    }
    if (remaining) {
        g_reportFile = globalCountFile;
        g_reportLine = 974;
        Game_Report(1, globalCountError, remaining);
    }

    remaining = TotalCount() - GlobalCount();
    WriteComment(out, localsComment, remaining);
    WriteWord(out, remaining);
    if (g_saveFlags & 1)
        fprintf(log, localsLog, remaining);
    block = FirstLocal();
    for (sequence = 0; block; block = NextBlock()) {
        if (!block->mode) {
            ++sequence;
            unsigned crc = BlockChecksum(block->data, block->size);
            WriteWord(out, 0x5a5a5a5a);
            WriteWord(out, packedFields(block));
            countType(block->tag);
            WriteWord(out, blockNumber(block));
            WriteWord(out, crc);
            WriteData(out, block->data, block->size);
            if (g_saveFlags & 1) {
                const char *name = saveTypeName(block->tag);
                fprintf(log, localFormat, sequence, block->size, blockNumber(block),
                        block->tag, name, crc,
                        block->mode & 2 ? staticLocal : emptyLocal);
                dumpBytes(log, block->data, block->size);
            }
            --remaining;
        }
    }
    if (g_saveFlags & 1) {
        fclose(log);
        g_saveFlags &= ~1u;
    }
    if (remaining) {
        g_reportFile = localCountFile;
        g_reportLine = 1039;
        Game_Report(1, localCountError, remaining);
    }
}

// Save.c copies the path here at RVA 0x8fd88. The next storage starts at RVA 0x318668.
extern "C" { char g_saveLogPath[0x104]; }
