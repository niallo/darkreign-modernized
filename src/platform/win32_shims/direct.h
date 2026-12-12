#ifndef DR_PORT_WIN32_SHIM_DIRECT_H
#define DR_PORT_WIN32_SHIM_DIRECT_H

#include "port_compat.h"
#include <unistd.h>

#ifndef _getcwd
#define _getcwd getcwd
#endif
#ifndef _chdir
#define _chdir chdir
#endif

#endif /* DR_PORT_WIN32_SHIM_DIRECT_H */
