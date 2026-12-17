#ifndef _M32_COMPAT_SYS_SEGMENTS_H
#define _M32_COMPAT_SYS_SEGMENTS_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __M32_GO32_SEGINFO_DEFINED
#define __M32_GO32_SEGINFO_DEFINED
typedef struct {
    unsigned long size;
    unsigned long pm_offset;
    unsigned short pm_selector;
    unsigned short rm_offset;
    unsigned short rm_segment;
} _go32_dpmi_seginfo;
#endif

static inline int _my_cs(void)
{
    return 0;
}

static inline int _my_ds(void)
{
    return 0;
}

static inline int _my_ss(void)
{
    return 0;
}

static inline int _my_fs(void)
{
    return 0;
}

static inline int _my_gs(void)
{
    return 0;
}

#ifdef __cplusplus
}
#endif

#endif /* _M32_COMPAT_SYS_SEGMENTS_H */
