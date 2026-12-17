#ifndef _M32_COMPAT_DOS_H
#define _M32_COMPAT_DOS_H

#include <pc.h>

#ifdef __cplusplus
extern "C" {
#endif

struct DWORDREGS {
    unsigned long edi;
    unsigned long esi;
    unsigned long ebp;
    unsigned long cflag;
    unsigned long ebx;
    unsigned long edx;
    unsigned long ecx;
    unsigned long eax;
    unsigned long eflags;
};

struct WORDREGS {
    unsigned short di, _upper_di;
    unsigned short si, _upper_si;
    unsigned short bp, _upper_bp;
    unsigned short cflag, _upper_cflag;
    unsigned short bx, _upper_bx;
    unsigned short dx, _upper_dx;
    unsigned short cx, _upper_cx;
    unsigned short ax, _upper_ax;
    unsigned short flags;
};

struct BYTEREGS {
    unsigned long edi, esi, ebp, cflag;
    unsigned char bl, bh, _b1, _b2;
    unsigned char dl, dh, _d1, _d2;
    unsigned char cl, ch, _c1, _c2;
    unsigned char al, ah, _a1, _a2;
};

union REGS {
    struct DWORDREGS d;
    struct WORDREGS  w;
    struct WORDREGS  x;
    struct BYTEREGS  h;
};

struct SREGS {
    unsigned short es;
    unsigned short ds;
    unsigned short fs;
    unsigned short gs;
    unsigned short cs;
    unsigned short ss;
};

struct dosdate_t {
    unsigned char day;
    unsigned char month;
    unsigned short year;
    unsigned char dayofweek;
};

struct dostime_t {
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    unsigned char hsecond;
};

struct ffblk {
    char ff_reserved[21];
    char ff_attrib;
    unsigned short ff_ftime;
    unsigned short ff_fdate;
    long ff_fsize;
    char ff_name[260];
};

struct diskfree_t {
    unsigned total_clusters;
    unsigned avail_clusters;
    unsigned sectors_per_cluster;
    unsigned bytes_per_sector;
};

#define _diskfree_t diskfree_t

extern int int86(int _ivec, union REGS *_in, union REGS *_out);
extern int int86x(int _ivec, union REGS *_in, union REGS *_out, struct SREGS *_seg);
extern void delay(unsigned _msec);
extern void sound(unsigned _freq);
extern void nosound(void);
extern long biostime(int _cmd, long _newtime);
extern void disable(void);
extern void enable(void);
extern int findfirst(const char *_pathname, struct ffblk *_ffblk, int _attrib);
extern int findnext(struct ffblk *_ffblk);
extern unsigned _dos_getfileattr(const char *_filename, unsigned *_p_attr);
extern unsigned _dos_setfileattr(const char *_filename, unsigned _attr);
extern unsigned _dos_getdiskfree(unsigned _drive, struct diskfree_t *_diskspace);
extern void _dos_getdate(struct dosdate_t *_date);
extern void _dos_gettime(struct dostime_t *_time);

#ifdef __cplusplus
}
#endif

#endif /* _M32_COMPAT_DOS_H */
