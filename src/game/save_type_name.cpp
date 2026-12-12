#include "save_type_descriptor.h"
extern "C" const char g_saveUnknownType[];
#include "save_type_lookup.h"

// GOG RVA 0x8d190; original return constness remains unknown.
extern "C" const char *__fastcall Save_TypeName(int tag) {
    return saveTypeName(tag);
}
