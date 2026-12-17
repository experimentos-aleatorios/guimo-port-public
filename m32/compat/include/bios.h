#ifndef _M32_COMPAT_BIOS_H
#define _M32_COMPAT_BIOS_H

#ifdef __cplusplus
extern "C" {
#endif

extern int bioskey(int _cmd);
extern long biostime(int _cmd, long _newtime);

#ifdef __cplusplus
}
#endif

#endif /* _M32_COMPAT_BIOS_H */
