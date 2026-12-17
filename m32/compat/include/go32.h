#ifndef _M32_COMPAT_GO32_H
#define _M32_COMPAT_GO32_H

#include <stddef.h>
#include <sys/segments.h>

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

typedef struct {
    unsigned long size_of_this_structure_in_bytes;
    unsigned long linear_address_of_primary_screen;
    unsigned long linear_address_of_secondary_screen;
    unsigned long linear_address_of_transfer_buffer;
    unsigned long size_of_transfer_buffer;
    unsigned long pid;
    unsigned char master_interrupt_controller_base;
    unsigned char slave_interrupt_controller_base;
    unsigned short selector_for_linear_memory;
    unsigned long linear_address_of_stub_info_structure;
    unsigned long linear_address_of_original_psp;
    unsigned short run_mode;
    unsigned short run_mode_info;
} _Go32_Info_Block;

extern _Go32_Info_Block _go32_info_block;
extern unsigned short _dos_ds;

#define __djgpp_conventional_base 0UL
#define _go32_conventional_mem_selector() (_dos_ds)

static inline unsigned short _go32_my_cs(void)
{
    return (unsigned short)_my_cs();
}

static inline unsigned short _go32_my_ds(void)
{
    return (unsigned short)_my_ds();
}

static inline unsigned short _go32_my_ss(void)
{
    return (unsigned short)_my_ss();
}

extern void dosmemget(unsigned long _offset, int _length, void *_buffer);
extern void dosmemput(const void *_buffer, int _length, unsigned long _offset);
extern void movedata(unsigned _source_selector, unsigned _source_offset,
                     unsigned _dest_selector, unsigned _dest_offset,
                     size_t _length);

extern int _go32_dpmi_lock_data(void *_lockaddr, unsigned long _locksize);
extern int _go32_dpmi_lock_code(void *_lockaddr, unsigned long _locksize);
extern int _go32_dpmi_allocate_iret_wrapper(_go32_dpmi_seginfo *_info);
extern int _go32_dpmi_free_iret_wrapper(_go32_dpmi_seginfo *_info);
extern int _go32_dpmi_get_protected_mode_interrupt_vector(int _vector, _go32_dpmi_seginfo *_info);
extern int _go32_dpmi_set_protected_mode_interrupt_vector(int _vector, _go32_dpmi_seginfo *_info);
extern int _go32_dpmi_chain_protected_mode_interrupt_vector(int _vector, _go32_dpmi_seginfo *_info);
extern int _go32_dpmi_allocate_dos_memory(_go32_dpmi_seginfo *_info);
extern int _go32_dpmi_free_dos_memory(_go32_dpmi_seginfo *_info);
extern int _go32_want_ctrl_break(int _yes);

#ifdef __cplusplus
}
#endif

#endif /* _M32_COMPAT_GO32_H */
