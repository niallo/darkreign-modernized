#ifndef DR_ME_PLASMA_PREVIEW_H
#define DR_ME_PLASMA_PREVIEW_H

/*
 * Canonical shared layout and dependency header for the `meplasmapreview`
 * owner cluster.
 * Target: GOG 2.1.0.46 DKREIGN.EXE
 * Decoded image SHA-256:
 *   c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
 *
 * Evidence summary (pass 1796586139804095000-396f524e):
 * - Reconciles the 0x54-byte MePlasmaPreview layout (`_g_mePlasmaPreview`,
 *   RVA 0x30ece0) across admitted anchors:
 *     * 0xe49a0 ?RandomizeSeed@MePlasmaPreview@@QAEXXZ (src/me_plasma_preview_randomize_seed.cpp)
 *     * 0xe4ab0 ?UpdateSeedFromEdit@MePlasmaPreview@@QAEXXZ (src/me_plasma_preview_update_seed.cpp)
 *     * 0xe4c90 ??1MePlasmaPreview@@QAE@XZ (src/recovery_e4c90.cpp)
 *     * 0xe4cb0 ?Redraw@MePlasmaPreview@@QAEXXZ (src/ui_e4cb0.cpp)
 *     * 0xe4dc0 ?Draw@MePlasmaPreview@@QAEXXZ (src/ui_draw_bitmap_frame.cpp)
 *     * 0xe5130 ?RunPlasmaDialog@MeTerrain@@QAEXXZ (src/me_plasma_dialog_build.cpp)
 *   and held units:
 *     * 0xe4bc0 ?Init@MePlasmaPreview@@QAEXXZ
 *     * 0xe4eb0 @MeTerrain_PlasmaRandomiseCallback@12
 *
 * - Control vtable reconciliation (0xe4eb0 / 0xe4fd0 / 0xe5130):
 *     * Retail TiControl base primary vtable at RVA 0x1b3610 places
 *       ?Draw@TiControl@@QAEXH@Z (0x19ffb0, behavioral) at slot +0x20.
 *     * Retail TIEdit primary vtable `_editPrimaryTable` at RVA 0x1b3938
 *       places ?Draw@TIEdit@@QAEXH@Z (0x1ae860, behavioral) at slot +0x20.
 *     * Do not conflate 0x1b3610 with 0x1b3938: callers invoking virtual
 *       Draw(int) through `seedEdit` (+0x4c) dispatch via the constructed
 *       control's primary vtable slot +0x20.
 *
 * - SLIB_DAT palette sample operands in ?Init@MePlasmaPreview@@QAEXXZ (0xe4bc0):
 *     * All three operands are interior addresses of the existing 0x8000-byte
 *       RGB555-to-8-bit lookup table `_g_paletteRgb555` (RVA 0x390100):
 *         - 0x390114 = &_g_paletteRgb555[0x0014] (RGB555 (0, 0, 20): water blue)
 *         - 0x391184 = &_g_paletteRgb555[0x1084] (RGB555 (4, 4, 4): land grey 1)
 *         - 0x395bd6 = &_g_paletteRgb555[0x5ad6] (RGB555 (22, 22, 22): land grey 10)
 *       with stride 0x0842 = (2 << 10) | (2 << 5) | 2 across 10 grey levels.
 *
 * - Direct allocation callee in ?Init@MePlasmaPreview@@QAEXXZ (0xe4bc0):
 *     * RVA 0xdcc90 is already claimed as `_provisional_Me_cpp_routine_at_0xdcc90`
 *       (src/editor_allocate_record.cpp, __cdecl void *(unsigned size)); reuse
 *       that existing claim rather than creating a duplicate-RVA alias.
 *
 * - Atomic callback ABI migration:
 *     * RVA 0xe4eb0 migrated from `_MeTerrain_PlasmaRandomiseCallback` to its
 *       proven __fastcall ABI `@MeTerrain_PlasmaRandomiseCallback@12`.
 */

#include <stddef.h>
#include "tiedit_layout.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Existing 0x8000-byte SLIB_DAT RGB555 lookup table (RVA 0x390100) */
extern unsigned char g_paletteRgb555[0x8000];

/* Existing Me.cpp allocation helper (RVA 0xdcc90, src/editor_allocate_record.cpp) */
void *__cdecl provisional_Me_cpp_routine_at_0xdcc90(unsigned int size);

/* Migrated __fastcall callback (RVA 0xe4eb0, @MeTerrain_PlasmaRandomiseCallback@12) */
int __fastcall MeTerrain_PlasmaRandomiseCallback(void *control, int event, void *param);

#ifdef __cplusplus
}
#endif

/* RGB555 interior offsets into g_paletteRgb555 (0x390100) used by 0xe4bc0 */
#define ME_PLASMA_PALETTE_WATER_OFF      0x0014u /* 0x390114: RGB555(0, 0, 20) */
#define ME_PLASMA_PALETTE_LAND_START_OFF 0x1084u /* 0x391184: RGB555(4, 4, 4) */
#define ME_PLASMA_PALETTE_LAND_END_OFF   0x5ad6u /* 0x395bd6: RGB555(22, 22, 22) */
#define ME_PLASMA_PALETTE_LAND_STRIDE    0x0842u /* RGB555(+2, +2, +2) */

/*
 * Canonical 0x54-byte MePlasmaPreview layout alias matching
 * TIEditMePlasmaPreviewLayout in include/tiedit_layout.h.
 */
typedef TIEditMePlasmaPreviewLayout MePlasmaPreviewLayout;

#endif /* DR_ME_PLASMA_PREVIEW_H */
