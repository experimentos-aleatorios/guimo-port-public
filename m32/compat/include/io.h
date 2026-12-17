#ifndef _M32_COMPAT_IO_H
#define _M32_COMPAT_IO_H

#include <unistd.h>
#include <fcntl.h>

#ifndef O_BINARY
#define O_BINARY 0
#endif
#ifndef O_TEXT
#define O_TEXT 0
#endif

#ifdef __cplusplus
extern "C" {
#endif

extern int setmode(int _handle, int _mode);
extern int __setmode(int _handle, int _mode);
extern long filelength(int _handle);
extern long tell(int _handle);

#ifdef __cplusplus
}
#endif

#endif /* _M32_COMPAT_IO_H */
