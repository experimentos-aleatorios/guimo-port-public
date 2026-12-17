#ifndef _M32_COMPAT_SYS_FARPTR_H
#define _M32_COMPAT_SYS_FARPTR_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

extern unsigned char g_vga_fb[65536];
extern unsigned char *guimo_farptr_resolve(unsigned short _selector, unsigned long _offset);
extern void guimo_farsetsel(unsigned short _selector);
extern unsigned short guimo_fargetsel(void);

static inline void _farsetsel(unsigned short selector)
{
    guimo_farsetsel(selector);
}

static inline unsigned short _fargetsel(void)
{
    return guimo_fargetsel();
}

static inline void _farpokeb(unsigned short selector, unsigned long offset, unsigned char value)
{
    *guimo_farptr_resolve(selector, offset) = value;
}

static inline void _farpokew(unsigned short selector, unsigned long offset, unsigned short value)
{
    unsigned char *p = guimo_farptr_resolve(selector, offset);
    p[0] = (unsigned char)(value & 0xffu);
    p[1] = (unsigned char)((value >> 8) & 0xffu);
}

static inline void _farpokel(unsigned short selector, unsigned long offset, unsigned long value)
{
    unsigned char *p = guimo_farptr_resolve(selector, offset);
    p[0] = (unsigned char)(value & 0xffu);
    p[1] = (unsigned char)((value >> 8) & 0xffu);
    p[2] = (unsigned char)((value >> 16) & 0xffu);
    p[3] = (unsigned char)((value >> 24) & 0xffu);
}

static inline unsigned char _farpeekb(unsigned short selector, unsigned long offset)
{
    return *guimo_farptr_resolve(selector, offset);
}

static inline unsigned short _farpeekw(unsigned short selector, unsigned long offset)
{
    const unsigned char *p = guimo_farptr_resolve(selector, offset);
    return (unsigned short)((unsigned short)p[0] | ((unsigned short)p[1] << 8));
}

static inline unsigned long _farpeekl(unsigned short selector, unsigned long offset)
{
    const unsigned char *p = guimo_farptr_resolve(selector, offset);
    return (unsigned long)p[0] |
           ((unsigned long)p[1] << 8) |
           ((unsigned long)p[2] << 16) |
           ((unsigned long)p[3] << 24);
}

static inline void _farnspokeb(unsigned long offset, unsigned char value)
{
    _farpokeb(guimo_fargetsel(), offset, value);
}

static inline void _farnspokew(unsigned long offset, unsigned short value)
{
    _farpokew(guimo_fargetsel(), offset, value);
}

static inline void _farnspokel(unsigned long offset, unsigned long value)
{
    _farpokel(guimo_fargetsel(), offset, value);
}

static inline unsigned char _farnspeekb(unsigned long offset)
{
    return _farpeekb(guimo_fargetsel(), offset);
}

static inline unsigned short _farnspeekw(unsigned long offset)
{
    return _farpeekw(guimo_fargetsel(), offset);
}

static inline unsigned long _farnspeekl(unsigned long offset)
{
    return _farpeekl(guimo_fargetsel(), offset);
}

#ifdef __cplusplus
}
#endif

#endif /* _M32_COMPAT_SYS_FARPTR_H */
