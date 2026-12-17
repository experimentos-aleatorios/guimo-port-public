#ifndef _M32_COMPAT_DPMI_H
#define _M32_COMPAT_DPMI_H

#include <go32.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef union {
    struct {
        unsigned long edi;
        unsigned long esi;
        unsigned long ebp;
        unsigned long res;
        unsigned long ebx;
        unsigned long edx;
        unsigned long ecx;
        unsigned long eax;
    } d;
    struct {
        unsigned short di, di_hi;
        unsigned short si, si_hi;
        unsigned short bp, bp_hi;
        unsigned short res, res_hi;
        unsigned short bx, bx_hi;
        unsigned short dx, dx_hi;
        unsigned short cx, cx_hi;
        unsigned short ax, ax_hi;
        unsigned short flags;
        unsigned short es;
        unsigned short ds;
        unsigned short fs;
        unsigned short gs;
        unsigned short ip;
        unsigned short cs;
        unsigned short sp;
        unsigned short ss;
    } x;
    struct {
        unsigned char edi[4];
        unsigned char esi[4];
        unsigned char ebp[4];
        unsigned char res[4];
        unsigned char bl, bh, ebx_b2, ebx_b3;
        unsigned char dl, dh, edx_b2, edx_b3;
        unsigned char cl, ch, ecx_b2, ecx_b3;
        unsigned char al, ah, eax_b2, eax_b3;
    } h;
} __dpmi_regs;

typedef struct {
    unsigned long offset32;
    unsigned short selector;
} __dpmi_paddr;

typedef struct {
    unsigned short offset16;
    unsigned short segment;
} __dpmi_raddr;

typedef struct {
    unsigned long handle;
    unsigned long size;
    unsigned long address;
} __dpmi_meminfo;

typedef struct {
    unsigned char major;
    unsigned char minor;
    unsigned short flags;
    unsigned char cpu;
    unsigned char master_pic;
    unsigned char slave_pic;
} __dpmi_version_ret;

typedef struct {
    unsigned long largest_available_free_block_in_bytes;
    unsigned long maximum_unlocked_page_allocation_in_pages;
    unsigned long maximum_locked_page_allocation_in_pages;
    unsigned long linear_address_space_size_in_pages;
    unsigned long total_number_of_unlocked_pages;
    unsigned long total_number_of_free_pages;
    unsigned long total_number_of_physical_pages;
    unsigned long free_linear_address_space_in_pages;
    unsigned long size_of_paging_file_partition_in_pages;
    unsigned long reserved[3];
} __dpmi_free_mem_info;

extern int __dpmi_int(int _vector, __dpmi_regs *_regs);
extern int __dpmi_simulate_real_mode_interrupt(int _vector, __dpmi_regs *_regs);
extern int __dpmi_simulate_real_mode_procedure_retf(__dpmi_regs *_regs);
extern int __dpmi_lock_linear_region(__dpmi_meminfo *_info);
extern int __dpmi_unlock_linear_region(__dpmi_meminfo *_info);
extern int __dpmi_get_protected_mode_interrupt_vector(int _vector, __dpmi_paddr *_addr);
extern int __dpmi_set_protected_mode_interrupt_vector(int _vector, __dpmi_paddr *_addr);
extern int __dpmi_allocate_dos_memory(int _paragraphs, int *_ret_selector_or_max);
extern int __dpmi_free_dos_memory(int _selector);
extern int __dpmi_physical_address_mapping(__dpmi_meminfo *_info);
extern int __dpmi_free_physical_address_mapping(__dpmi_meminfo *_info);
extern void __dpmi_yield(void);
extern int __dpmi_get_version(__dpmi_version_ret *_ret);
extern int __dpmi_get_free_memory_information(__dpmi_free_mem_info *_info);
extern int __dpmi_get_segment_base_address(int _selector, unsigned long *_addr);
extern int __dpmi_set_segment_base_address(int _selector, unsigned long _address);
extern int __dpmi_set_segment_limit(int _selector, unsigned long _limit);

#ifdef __cplusplus
}
#endif

#endif /* _M32_COMPAT_DPMI_H */
