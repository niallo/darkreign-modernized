#ifndef DR_TYPES_H
#define DR_TYPES_H

/*
 * Dual-target fixed-width integer and layout-check definitions.
 *
 * Under VC++ 4.20 (i386 Windows), these expand to preprocessor macros (zero
 * compiler symbol-table entries, so VC4.2 internal $T<N> numbering and emitted
 * instructions remain byte-exact) and DR_I386_SIZE_CHECK enforces retail
 * 32-bit struct sizes/offsets.
 *
 * Under LP64 native targets (DR_PORT_LP64 / macOS arm64), `dr_long32` /
 * `dr_ulong32` map to `int32_t` / `uint32_t` and `dr_iptr` / `dr_uptr` map to
 * `intptr_t` / `uintptr_t`, while i386-only layout assertions become no-ops.
 */

#if defined(_MSC_VER) && !defined(DR_PORT_LP64)
#define dr_i8      signed char
#define dr_u8      unsigned char
#define dr_i16     short
#define dr_u16     unsigned short
#define dr_i32     int
#define dr_u32     unsigned int
#define dr_long32  long
#define dr_ulong32 unsigned long
#define dr_iptr    int
#define dr_uptr    unsigned int

#define DR_I386_SIZE_CHECK(name, expr) typedef char name[(expr) ? 1 : -1]
#else
#include <stdint.h>
typedef int8_t             dr_i8;
typedef uint8_t            dr_u8;
typedef int16_t            dr_i16;
typedef uint16_t           dr_u16;
typedef int32_t            dr_i32;
typedef uint32_t           dr_u32;
typedef int32_t            dr_long32;
typedef uint32_t           dr_ulong32;
typedef intptr_t           dr_iptr;
typedef uintptr_t          dr_uptr;

#define DR_I386_SIZE_CHECK(name, expr) typedef char name[1]
#endif

#endif /* DR_TYPES_H */
