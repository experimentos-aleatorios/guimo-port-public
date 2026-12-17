/* m32 override for src/g64/g64_4630.cpp
 * Preserves exact 32-bit ILP32 offsets from ../guimo-decomp-5th/src/g64/g64_4630.cpp;
 * adds guimo_hal_present_fade() at end of t_4630 for parity_gate.py jacklogo/fade checks.
 */
#include <pc.h>

extern "C" {

extern void g_65508(int ms);
extern void guimo_hal_present_fade(void);
extern bool guimo_hal_hires_is_active(void);
extern void guimo_hal_hires_set_fade(float brightness);

struct RGB {
    unsigned char r, g, b;
};

struct G64 {
    void *fh;                       /* +0x000 file handle */
    char pad004[8];                 /* +0x004 */
    RGB pal[256];                   /* +0x00c 768-byte VGA palette */
};

void t_4630(G64 *p, int ms)
{
    RGB cur[256];
    int i, j;
    bool hires = guimo_hal_hires_is_active();

    for (i = 0; i <= 255; i++)
        cur[i].r = cur[i].g = cur[i].b = 0;

    for (j = 0; j <= 255; j++) {
        outportb(0x3c8, 0);
        if (hires) {
            for (i = 0; i <= 255; i++) {
                unsigned char r = (unsigned char)(((unsigned int)p->pal[i].r * (unsigned int)j) / 255u);
                unsigned char g = (unsigned char)(((unsigned int)p->pal[i].g * (unsigned int)j) / 255u);
                unsigned char b = (unsigned char)(((unsigned int)p->pal[i].b * (unsigned int)j) / 255u);
                outportb(0x3c9, r >> 2);
                outportb(0x3c9, g >> 2);
                outportb(0x3c9, b >> 2);
            }
        } else {
            for (i = 0; i <= 255; i++) {
                if (p->pal[i].r > cur[i].r)
                    cur[i].r++;
                if (p->pal[i].g > cur[i].g)
                    cur[i].g++;
                if (p->pal[i].b > cur[i].b)
                    cur[i].b++;
                outportb(0x3c9, cur[i].r >> 2);
                outportb(0x3c9, cur[i].g >> 2);
                outportb(0x3c9, cur[i].b >> 2);
            }
        }
        guimo_hal_hires_set_fade((float)j / 255.0f);
        g_65508(ms);
    }
    guimo_hal_hires_set_fade(1.0f);
    guimo_hal_present_fade();
}

}
