/* GOG 2.1.0.46 DKREIGN.EXE RVA 0x18b8d0..0x18b8e4 (20 bytes).
 * Queue provenance: @RedSmk_DecodePrimarySurfaceFrame@16.
 * Decodes the next Smacker frame via the imported SmackDoFrame pointer.
 */

typedef int (__stdcall *SmackDoFrameFn)(void *movie);

extern "C" extern SmackDoFrameFn g_smackerDoFrame;

extern "C" int __fastcall RedSmk_DecodePrimarySurfaceFrame(
    void *surface,
    int /*unused*/,
    int /*unusedArg*/,
    void *movie)
{
    (void)surface;
    return g_smackerDoFrame(movie);
}
