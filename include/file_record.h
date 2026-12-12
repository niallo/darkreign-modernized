#pragma once

// LP64 override for include/file_record.h.
// On i386, UnitList is 12 bytes (head 4B + tail 4B + count 4B) and fits inside
// payload[12]. On LP64, UnitList is 24 bytes (head 8B + tail 8B + count 4B +
// 4B pad), so payload must hold 24 bytes and be 8-byte aligned to avoid
// overflowing FileRecord and truncating unit-selection order packets.
struct FileRecord {
    FileRecord *next;
    unsigned char kind;
    unsigned char payloadSize;
    unsigned char flags;
    unsigned char reserved;
#ifdef DR_PORT_LP64
    unsigned int lp64Pad;
    unsigned char payload[24];
#else
    unsigned char payload[12];
#endif
};

struct FileRecordList {
    FileRecord *head;
    FileRecord *tail;
    unsigned count;
};
