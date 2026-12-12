#include "retail_strings.h"

extern "C" {

extern char g_zlibVersionString[]; /* RVA 0x211ee8 */

/*
 * Retail RVA 0x198b80 (21 bytes), queue symbol provisional_sub_198b80.
 * Returns the embedded zlib version string ("1.0.4").
 */
const char * __cdecl Zlib_GetVersion(void) {
    return DR_STR(g_zlibVersionString, "1.0.4");
}

} /* extern "C" */
