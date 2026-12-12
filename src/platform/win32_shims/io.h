#ifndef DR_PORT_WIN32_SHIM_IO_H
#define DR_PORT_WIN32_SHIM_IO_H

#include "port_compat.h"
#include <fcntl.h>
#include <unistd.h>

#ifndef _O_RDONLY
#define _O_RDONLY O_RDONLY
#define _O_WRONLY O_WRONLY
#define _O_RDWR   O_RDWR
#define _O_CREAT  O_CREAT
#define _O_TRUNC  O_TRUNC
#define _O_APPEND O_APPEND
#define _O_BINARY 0
#define _O_TEXT   0
#define _S_IREAD  0400
#define _S_IWRITE 0200
#endif

#ifndef _open
#define _open open
#endif

#endif /* DR_PORT_WIN32_SHIM_IO_H */
