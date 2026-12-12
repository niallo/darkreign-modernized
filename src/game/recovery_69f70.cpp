/*
 * Recovery for GOG 2.1.0.46 DKREIGN.EXE RVA 0x69f70 (37 bytes).
 * Queue symbol: provisional_sub_69f70.
 * Returns 1 if mode is neither 1 nor 3, or if currentValue equals targetValue.
 */

struct TaskProgress {
    unsigned char pad0[0x08];  /* 0x00..0x07 */
    int mode;                  /* 0x08 */
    int targetValue;           /* 0x0c */
    unsigned char pad1[0x70];  /* 0x10..0x7f */
    int currentValue;          /* 0x80 */
};

extern "C" int __fastcall Task_IsTargetReached(const TaskProgress* task) {
    int mode = task->mode;
    if (mode != 1 && mode != 3) {
        return 1;
    }
    return task->currentValue == task->targetValue;
}
