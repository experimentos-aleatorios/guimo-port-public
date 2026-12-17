#ifndef _M32_COMPAT_PC_H
#define _M32_COMPAT_PC_H

#ifdef __cplusplus
extern "C" {
#endif

extern unsigned char guimo_inportb(unsigned short _port);
extern void guimo_outportb(unsigned short _port, unsigned char _data);
extern unsigned short guimo_inportw(unsigned short _port);
extern void guimo_outportw(unsigned short _port, unsigned short _data);
extern unsigned long guimo_inportl(unsigned short _port);
extern void guimo_outportl(unsigned short _port, unsigned long _data);

static inline unsigned char inportb(unsigned short _port)
{
    return guimo_inportb(_port);
}

static inline void outportb(unsigned short _port, unsigned char _data)
{
    guimo_outportb(_port, _data);
}

static inline unsigned short inportw(unsigned short _port)
{
    return guimo_inportw(_port);
}

static inline void outportw(unsigned short _port, unsigned short _data)
{
    guimo_outportw(_port, _data);
}

static inline unsigned long inportl(unsigned short _port)
{
    return guimo_inportl(_port);
}

static inline void outportl(unsigned short _port, unsigned long _data)
{
    guimo_outportl(_port, _data);
}

static inline unsigned char inb(unsigned short _port)
{
    return guimo_inportb(_port);
}

static inline void outb(unsigned short _port, unsigned char _data)
{
    guimo_outportb(_port, _data);
}

#ifdef __cplusplus
}
#endif

#endif /* _M32_COMPAT_PC_H */
