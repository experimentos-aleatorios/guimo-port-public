#ifndef _M32_COMPAT_FCNTL_H
#define _M32_COMPAT_FCNTL_H

#include_next <fcntl.h>

#ifndef O_BINARY
#define O_BINARY 0
#endif

#ifndef O_TEXT
#define O_TEXT 0
#endif

#endif /* _M32_COMPAT_FCNTL_H */
